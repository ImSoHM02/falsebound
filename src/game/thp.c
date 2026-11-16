/*
 * The movie (THP) player, 0x800CAF74-0x800CCF1C. Built with -inline off,deferred
 * and the functions in descending address order (docs/matching-notes.md).
 * include/game/thp.h describes the state and what each function does.
 */
#include <dolphin/ai.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <dolphin/thp/thp.h>
#include <game/dvd_file.h>
#include <game/sys_init.h>
#include <game/thp.h>
#include <string.h>
#include <game/asset_path.h>
#include <game/gxstate.h>
#include <game/model.h>
#include <game/sound_if.h>
#include <game/text.h>

#define MOVIE() ((MoviePlayer*) (game_arena_base + MOVIE_ARENA_OFFSET))

void movie_on_frame_read(DvdRequest* req, int ok);
void movie_on_header_read(DvdRequest* req, int ok);
int movie_queue_reads(int n);
int movie_player_step(void);
void* movie_thread_main(void* arg);
void movie_ai_dma_cb(void);
void movie_fill_s16(s16* dst, s16 value, u32 count);
void movie_mix_audio(s16* dst, s16* src, u32 n);
int movie_decode_audio(u8* frame);
int movie_decode_video(void* data);
#ifdef TARGET_PC
uintptr_t port_AIGetDMAStartPtr(void); /* PC build: host pointer of the audio DMA buffer */
#endif

/* [0]: the player is up (movie_init set it, movie_shutdown clears it). The object is eight bytes: the next unit's .bss starts 8-aligned. */
s32 movie_active[2];

extern u16 movie_volume_table[128];
extern char* movie_names[1];

/* Volume curve of the mixer: index 0..127 gives the Q15 gain (0 to 0x8000). */
u16 movie_volume_table[128] = {
    0x0000, 0x0002, 0x0008, 0x0012, 0x0020, 0x0032, 0x0049, 0x0063, 0x0082, 0x00A4, 0x00CB, 0x00F5, 0x0124, 0x0157, 0x018E,
    0x01C9, 0x0208, 0x024B, 0x0292, 0x02DD, 0x032C, 0x037F, 0x03D7, 0x0432, 0x0492, 0x04F5, 0x055D, 0x05C9, 0x0638,
    0x06AC, 0x0724, 0x07A0, 0x0820, 0x08A4, 0x092C, 0x09B8, 0x0A48, 0x0ADD, 0x0B75, 0x0C12, 0x0CB2, 0x0D57, 0x0DFF,
    0x0EAC, 0x0F5D, 0x1012, 0x10CA, 0x1187, 0x1248, 0x130D, 0x13D7, 0x14A4, 0x1575, 0x164A, 0x1724, 0x1801, 0x18E3,
    0x19C8, 0x1AB2, 0x1BA0, 0x1C91, 0x1D87, 0x1E81, 0x1F7F, 0x2081, 0x2187, 0x2291, 0x239F, 0x24B2, 0x25C8, 0x26E2,
    0x2801, 0x2923, 0x2A4A, 0x2B75, 0x2CA3, 0x2DD6, 0x2F0D, 0x3048, 0x3187, 0x32CA, 0x3411, 0x355C, 0x36AB, 0x37FF,
    0x3956, 0x3AB1, 0x3C11, 0x3D74, 0x3EDC, 0x4048, 0x41B7, 0x432B, 0x44A3, 0x461F, 0x479F, 0x4923, 0x4AAB, 0x4C37,
    0x4DC7, 0x4F5C, 0x50F4, 0x5290, 0x5431, 0x55D6, 0x577E, 0x592B, 0x5ADC, 0x5C90, 0x5E49, 0x6006, 0x61C7, 0x638C,
    0x6555, 0x6722, 0x68F4, 0x6AC9, 0x6CA2, 0x6E80, 0x7061, 0x7247, 0x7430, 0x761E, 0x7810, 0x7A06, 0x7C00, 0x7DFE,
    0x8000
};
/* Movie files by index (movie_open); there is only the opening movie. */
char* movie_names[1] = { "Movie/fka_opmv.thp" };

/* Fills count halfwords with value. */
void movie_fill_s16(s16* dst, s16 value, u32 count)
{
    while (count--) {
        *dst++ = value;
    }
}

/* Brings the movie player up: THPInit, the AI DMA hook and the player thread. Mode 0 drives its own audio DMA, 1 and 2 mix with the sound driver. Returns 0 on failure. */
int movie_init(int mode)
{
    MoviePlayer* p = MOVIE();
    int intr;

    if (mode < 0 || mode >= 3) {
        return 0;
    }
    game_memset(p, 0, sizeof(MoviePlayer));
    if (!THPInit()) {
        return 0;
    }
    intr = OSDisableInterrupts();
    p->mode = mode;
    p->buf_idx = 0;
    p->prev_buf = 0;
    p->cur_src = 0;
    p->old_cb = AIRegisterDMACallback(movie_ai_dma_cb);
    if (p->old_cb == NULL && mode != 0) {
        AIRegisterDMACallback(NULL);
        OSRestoreInterrupts(intr);
        return 0;
    }
    OSRestoreInterrupts(intr);
    if (mode == 0) {
        movie_fill_s16(p->dma[0], 0, 0x140);
        DCFlushRange(p->dma[0], 0x280);
        AIInitDMA((uintptr_t) p->dma[p->buf_idx], 0x280);
        AIStartDMA();
    }
    if (!OSCreateThread(&p->thread, movie_thread_main, 0, p->stack + sizeof(p->stack), 0x2000, 9, 1)) {
        movie_shutdown();
        return 0;
    }
    LCEnable();
    movie_active[0] = 1;
    return 1;
}

/* AI DMA callback: queues the next audio buffer and mixes the movie's audio into it (in modes 1 and 2 over the sound driver's output). */
void movie_ai_dma_cb(void)
{
    MoviePlayer* p = MOVIE();
    int intr;

    if (p->mode == 0) {
        p->buf_idx ^= 1;
        AIInitDMA((uintptr_t) p->dma[p->buf_idx], 0x280);
        intr = OSEnableInterrupts();
        movie_mix_audio(p->dma[p->buf_idx], NULL, 0xA0);
        DCFlushRange(p->dma[p->buf_idx], 0x280);
        OSRestoreInterrupts(intr);
    } else {
        if (p->mode == 1) {
            if (p->prev_buf != 0) {
                p->cur_src = p->prev_buf;
            }
            if (p->old_cb != NULL) {
                p->old_cb();
            }
#ifdef TARGET_PC
            /* AIGetDMAStartAddr() is a 32-bit physical address; a host buffer pointer does not survive the round trip.
               The PC build's audio layer hands out the pointer of the buffer that was programmed last. */
            p->prev_buf = port_AIGetDMAStartPtr();
#else
            /* PC: AIGetDMAStartAddr() is a 32-bit physical address; a host buffer pointer does not survive
               the round trip (audio backend task: return the host pointer or keep the buffer address here). */
            p->prev_buf = AIGetDMAStartAddr() + 0x80000000;
#endif
        } else {
            if (p->old_cb != NULL) {
                p->old_cb();
            }
#ifdef TARGET_PC
            p->cur_src = port_AIGetDMAStartPtr();
#else
            p->cur_src = AIGetDMAStartAddr() + 0x80000000;
#endif
        }
        p->buf_idx ^= 1;
        AIInitDMA((uintptr_t) p->dma[p->buf_idx], 0x280);
        intr = OSEnableInterrupts();
        if (p->cur_src != 0) {
            DCInvalidateRange((void*) p->cur_src, 0x280);
        }
        movie_mix_audio(p->dma[p->buf_idx], (s16*) p->cur_src, 0xA0);
        DCFlushRange(p->dma[p->buf_idx], 0x280);
        OSRestoreInterrupts(intr);
    }
}

/* Mixes n stereo samples of the decoded movie audio, at the current volume, into dst over src (NULL: silence). */
void movie_mix_audio(s16* dst, s16* src, u32 n)
{
    MovieState* s = &MOVIE()->st;
    MovieAudioBuf* ab;
    s16* cur;
    int stereo;
    u32 m;
    u32 i;
    int vol;
    int l;

    if (s->stage != 0 && s->has_audio && s->audio_on && !s->paused) {
        stereo = snd_get_stereo();
        while (n != 0) {
            ab = &s->abuf[s->audio_rd];
            if (ab->remain != 0) {
                m = n < ab->remain ? n : ab->remain;
                cur = ab->cur;
                for (i = 0; i < m; i++) {
                    if (s->fade_left != 0) {
                        s->fade_left--;
                        s->vol_cur = s->vol_cur + s->vol_step;
                        s->vol_cur = ((s->vol_cur > 0.0f ? s->vol_cur : 0.0f) < 127.0f) ? (s->vol_cur > 0.0f ? s->vol_cur : 0.0f) : 127.0f;
                    } else {
                        s->vol_cur = s->vol_target;
                    }
                    vol = movie_volume_table[(int) s->vol_cur];
                    if (stereo) {
                        l = (vol * cur[0]) >> 15;
                        if (src != NULL) {
                            l += *src++;
                        }
                        dst[0] = ((l > -0x8000 ? l : -0x8000) < 0x7FFF) ? (l > -0x8000 ? l : -0x8000) : 0x7FFF;
                        vol = (vol * cur[1]) >> 15;
                        cur += 2;
                        if (src != NULL) {
                            vol += *src++;
                        }
                        dst[1] = ((vol > -0x8000 ? vol : -0x8000) < 0x7FFF) ? (vol > -0x8000 ? vol : -0x8000) : 0x7FFF;
                        dst += 2;
                    } else {
                        l = (vol * cur[0]) >> 15;
                        if (src != NULL) {
                            l += *src++;
                        }
                        vol = (vol * cur[1]) >> 15;
                        cur += 2;
                        if (src != NULL) {
                            vol += *src++;
                        }
                        l = l + vol;
                        l = l / 2;
                        dst[0] = ((l > -0x8000 ? l : -0x8000) < 0x7FFF) ? (l > -0x8000 ? l : -0x8000) : 0x7FFF;
                        dst[1] = ((l > -0x8000 ? l : -0x8000) < 0x7FFF) ? (l > -0x8000 ? l : -0x8000) : 0x7FFF;
                        dst += 2;
                    }
                }
                ab->cur = cur;
                n -= m;
                if ((ab->remain -= m) == 0) {
                    s->audio_rd = (s->audio_rd + 1) % MOVIE_AUDIO_BUFS;
                }
            } else {
                if (src != NULL) {
                    mem_copy_words((u8*) dst, (u8*) src, n);
                } else {
                    game_fill_words((u32*) dst, 0, n);
                }
                return;
            }
        }
    } else {
        if (src != NULL) {
            mem_copy_words((u8*) dst, (u8*) src, n);
        } else {
            game_fill_words((u32*) dst, 0, n);
        }
    }
}

/* Shuts the player down: restores the driver's DMA callback, cancels the thread and disables the locked cache. Returns 0 when it was not up. */
int movie_shutdown(void)
{
    MoviePlayer* p = MOVIE();
    int intr;

    if (movie_active[0] == 0) {
        return 0;
    }
    intr = OSDisableInterrupts();
    if (p->old_cb != NULL) {
        AIRegisterDMACallback(p->old_cb);
    }
    OSRestoreInterrupts(intr);
    OSCancelThread(&p->thread);
    LCDisable();
    movie_active[0] = 0;
    return 1;
}

/* Opens movie `index` of the file table; the only entry is the opening movie. */
int movie_open(int index, int loop)
{
    if (index < 0 || index >= 1) {
        return 0;
    }
    return movie_open_path(movie_names[index], loop);
}

/* Opens a THP file by DVD path. Returns 0 when the path does not resolve; the player thread then runs through the open stages. */
int movie_open_path(char* path, int loop)
{
    MoviePlayer* p = MOVIE();
    MovieState* s = &p->st;

    if (path == NULL) {
        return 0;
    }
    if (movie_active[0] == 0) {
        return 0;
    }
    if (!dvd_file_exists(path)) {
        return 0;
    }
    game_memset(s, 0, sizeof(MovieState));
    strcpy(s->path, path);
    s->buf_base = (u8*) (((uintptr_t) p + sizeof(MoviePlayer) + 31) & ~31);
    s->planes.cur_frame = -1;
    s->vol_cur = 127.0f;
    s->vol_target = 127.0f;
    s->vol_step = 0.0f;
    s->loop = loop != 0;
    s->stage = MOVIE_STAGE_OPEN;
    movie_wake_thread();
    return 1;
}

/* Body of the player thread: steps until a step asks to wait, then sleeps. */
void* movie_thread_main(void* arg)
{
    MoviePlayer* p = MOVIE();

    for (;;) {
        while (movie_player_step() == 0) {
        }
        OSSuspendThread(&p->thread);
    }
}

/* Wakes the player thread; nothing from the thread itself, or when the player is down or in error. */
int movie_wake_thread(void)
{
    MoviePlayer* p = MOVIE();
    MovieState* s = &p->st;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->error) {
        return 0;
    }
    if (OSGetCurrentThread() == &p->thread) {
        return 0;
    }
    OSResumeThread(&p->thread);
    return 1;
}

/* One step of the opening state machine: wait for the disc, read and check the header, set up the buffers, then prefetch the first frames. Returns 0 when it should step again. */
int movie_player_step(void)
{
    MoviePlayer* p = MOVIE();
    MovieState* s = &p->st;
    MovieVideoInfo* video;
    MovieAudioInfo* audio;
    u32 comp_off;
    MovieCompInfo* comp;
    u32 off;
    u32 i;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->error) {
        return 0;
    }
    switch (s->stage) {
    case 2:
        if (dvd_request_find(DVD_CAT_MOVIE, 1) != NULL) {
            break;
        }
        s->stage++;
    case 3:
        s->pending = 1;
        if (dvd_request_queue(DVD_ID_MOVIE, 0, s->path, p->scratch, 0x30, 0, movie_on_header_read, s) == NULL) {
            s->error = 1;
            return 0;
        }
        s->stage++;
        break;
    case 5:
        comp_off = s->hdr.component_offset;
        if (strcmp((char*) s, "THP") != 0) {
            s->error = 1;
            return 0;
        }
        if (s->hdr.version != 0x10000) {
            s->error = 1;
            return 0;
        }
        s->pending = 1;
        if (dvd_request_queue(DVD_ID_MOVIE, 0, s->path, p->scratch, 0x14, comp_off, movie_on_header_read, &s->comp) == NULL) {
            s->error = 1;
            return 0;
        }
        s->stage++;
        break;
    case 7:
        video = &s->video;
        comp = &s->comp;
        off = s->hdr.component_offset + 0x14;
        audio = &s->audio;
        s->pending = comp->num_components;
        for (i = 0; i < comp->num_components; i++) {
            switch (comp->frame_comp[i]) {
            case 0:
                if (dvd_request_queue(DVD_ID_MOVIE, 0, s->path, p->scratch, 8, off, movie_on_header_read, video) == NULL) {
                    s->error = 1;
                    return 0;
                }
                off += 8;
                break;
            case 1:
                if (dvd_request_queue(DVD_ID_MOVIE, 0, s->path, p->scratch, 0xC, off, movie_on_header_read, audio) == NULL) {
                    s->error = 1;
                    return 0;
                }
                s->has_audio = 1;
                off += 0xC;
                break;
            default:
                s->error = 1;
                return 0;
            }
        }
        s->stage++;
        break;
    case 9:
        if (dvd_request_find(DVD_CAT_MOVIE, 1) != NULL) {
            break;
        }
        s->stage++;
    case 10: {
        u32 ysize = (s->video.width * s->video.height + 31) & ~31;
        u32 uvsize = (s->video.width * s->video.height / 4 + 31) & ~31;
        u32 fsize = (s->hdr.max_buffer_size + 31) & ~31;
        u32 asize = (s->hdr.max_audio_samples * 4 + 31) & ~31;
        u8* cur = s->buf_base;
        int i;

        DCInvalidateRange(cur, ysize);
        s->planes.y = cur;
        cur += ysize;
        DCInvalidateRange(cur, uvsize);
        s->planes.u = cur;
        cur += uvsize;
        DCInvalidateRange(cur, uvsize);
        s->planes.v = cur;
        cur += uvsize;
        for (i = 0; i != MOVIE_READ_BUFS; i++) {
            s->rbuf[i].filled = 0;
            s->rbuf[i].data = cur;
            cur += fsize;
        }
        if (s->has_audio) {
            for (i = 0; i < MOVIE_AUDIO_BUFS; i++) {
                s->abuf[i].remain = 0;
                s->abuf[i].base = (s16*) cur;
                s->abuf[i].cur = (s16*) cur;
                cur += asize;
            }
        }
        s->work = cur;
        s->read_frame = 0;
        s->next_off = s->hdr.first_frame_offset;
        s->next_size = s->hdr.first_frame_size;
        movie_queue_reads(0x14);
        s->stage++;
        break;
    }
    case 0:
    case 1:
    case 4:
    case 6:
    case 8:
    case 11:
    case 12:
        break;
    default:
        s->error = 1;
        return 0;
    }
    return 1;
}

/* DVD callback of the header read: moves the player to its next stage. */
void movie_on_header_read(DvdRequest* req, int ok)
{
    MovieState* s = &MOVIE()->st;

    if (!ok) {
        s->error = 1;
    } else {
        mem_copy_bytes(req->user, req->dest, req->size);
        if (s->pending != 0) {
            s->pending--;
        }
        if (s->pending == 0) {
            s->stage++;
            movie_wake_thread();
        }
    }
}

/* Queues reads of the next n frames into free ring buffers. */
int movie_queue_reads(int n)
{
    MoviePlayer* p = MOVIE();
    int intr;
    MovieState* s;
    MovieBuf* rb;
    s32 id;

    intr = OSDisableInterrupts();
    s = &p->st;
    rb = &s->rbuf[s->read_idx];
    if (s->read_frame >= s->hdr.num_frames) {
        OSRestoreInterrupts(intr);
        return 0;
    }
    if (!s->loop && n > s->hdr.num_frames) {
        n = s->hdr.num_frames;
    }
    if (rb->filled == 0) {
        id = s->read_frame | DVD_ID_MOVIE;
        if (dvd_request_find_id(id) == NULL) {
            if (dvd_request_queue(id, 0, s->path, rb->data, s->next_size, s->next_off, movie_on_frame_read, (void*) (uintptr_t) n) == NULL) {
                OSRestoreInterrupts(intr);
                return 0;
            }
        }
    }
    OSRestoreInterrupts(intr);
    return 1;
}

/* DVD callback of a frame read: stores its frame number and sets up the next read, wrapping to frame 0 when looping. */
void movie_on_frame_read(DvdRequest* req, int ok)
{
    int n = (int) (uintptr_t) req->user;
    MovieState* s = &MOVIE()->st;
    MovieBuf* rb = &s->rbuf[s->read_idx];


    if (!ok) {
        s->error = 1;
        return;
    }
    rb->filled = 1;
    rb->frame = s->read_frame;
    s->next_off += s->next_size;
    s->next_size = *(u32*) rb->data;
    s->read_idx = (s->read_idx + 1) % MOVIE_READ_BUFS;

    if (++s->read_frame >= s->hdr.num_frames) {
        if (s->loop) {
            s->read_frame = 0;
            s->next_off = s->hdr.first_frame_offset;
            s->next_size = s->hdr.first_frame_size;
        } else if (n == 0) {
            return;
        }
    }
    if (n != 0 && --n <= 0) {
        s->stage++;
        movie_wake_thread();
    } else {
        movie_queue_reads(n);
    }
}

/* Stops the movie: playing becomes stopped, an opening movie goes idle. */
int movie_stop(void)
{
    MovieState* s = &MOVIE()->st;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->stage == 0 || s->stage == 1) {
        return 1;
    }
    if (s->stage == MOVIE_STAGE_PLAYING) {
        s->stage = 1;
    } else {
        s->stage = 0;
    }
    return 1;
}

/* Restarts the movie from frame 0, or from the header read when it was not playing or stopped. */
int movie_restart(void)
{
    MovieState* s = &MOVIE()->st;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->stage == 1 || s->stage == MOVIE_STAGE_PLAYING) {
        s->stage = 9;
    } else {
        s->stage = 2;
    }
    movie_wake_thread();
    return 1;
}

/* Pauses (1) or resumes (0) decoding and audio. */
int movie_set_paused(int pause)
{
    MovieState* s = &MOVIE()->st;
    int intr;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->stage == 0) {
        return 0;
    }
    if (s->error) {
        return 0;
    }
    intr = OSDisableInterrupts();
    s->paused = pause != 0;
    OSRestoreInterrupts(intr);
    return 1;
}

/* Turns the movie audio on or off while playing; it is off after open. */
int movie_set_audio_on(int on)
{
    MovieState* s = &MOVIE()->st;
    int intr;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->stage != MOVIE_STAGE_PLAYING) {
        return 0;
    }
    if (s->error) {
        return 0;
    }
    if (!s->has_audio) {
        return 0;
    }
    intr = OSDisableInterrupts();
    s->audio_on = on != 0;
    OSRestoreInterrupts(intr);
    return 1;
}

/* Sets the volume (0..127) with a linear fade over `fade` milliseconds. Returns 0 when the movie has no audio. */
int movie_set_volume(int fade, f32 volume)
{
    MoviePlayer* p = MOVIE();
    MovieState* s = &p->st;
    int intr;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->stage == 0) {
        return 0;
    }
    if (!s->has_audio) {
        return 0;
    }
    intr = OSDisableInterrupts();
    s->vol_target = ((volume > 0.0f ? volume : 0.0f) < 127.0f) ? (volume > 0.0f ? volume : 0.0f) : 127.0f;
    s->fade_left = ((fade > 0 ? fade : 0) < 60000) ? (fade > 0 ? fade : 0) : 60000;
    if (s->fade_left != 0) {
        s->fade_left = s->fade_left << 5;
        s->vol_step = (s->vol_target - s->vol_cur) / (f32) s->fade_left;
    } else {
        s->vol_cur = s->vol_target;
    }
    OSRestoreInterrupts(intr);
    return 1;
}

/* Per logic tick: decodes the next frame of the ring (video, and audio when its ring has room) and queues the next read. Returns 1 when a frame was consumed. */
int movie_update(void)
{
    MovieState* s = &MOVIE()->st;
    MovieAudioBuf* wa;
    MovieCompInfo* comp;
    MovieBuf* rb;
    u8* data;
    u32* sizes;
    u32 i;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->error) {
        return 0;
    }
    if (s->paused) {
        return 0;
    }
    if (s->stage == MOVIE_STAGE_PLAYING) {
        comp = &s->comp;
        rb = &s->rbuf[s->disp_idx];
        wa = &s->abuf[s->audio_wr];
        sizes = (u32*) (rb->data + 8);
        data = rb->data + 8 + comp->num_components * 4;
        if (rb->filled == 0) {
            return 0;
        }
        if (s->has_audio && wa->remain != 0) {
            return 0;
        }
        for (i = 0; i < comp->num_components; i++) {
            switch (comp->frame_comp[i]) {
            case 0:
                if (!movie_decode_video(data)) {
                    s->error = 1;
                    return 0;
                }
                break;
            case 1:
                if (s->has_audio) {
                    if (!movie_decode_audio(data)) {
                        s->error = 1;
                        return 0;
                    }
                }
                break;
            }
            data += *sizes;
            sizes++;
        }
        rb->filled = 0;
        s->disp_idx = (s->disp_idx + 1) % MOVIE_READ_BUFS;
        movie_queue_reads(0);
        return 1;
    } else {
        movie_wake_thread();
        return 0;
    }
}

/* Decodes a frame's video into the planes. Returns 0 on a decode error. */
int movie_decode_video(void* data)
{
    MovieState* s = &MOVIE()->st;

    if ((s32) THPVideoDecode(data, s->planes.y, s->planes.u, s->planes.v, s->work) != 0) {
        return 0;
    }
    s->planes.cur_frame = s->rbuf[s->disp_idx].frame;
    return 1;
}

/* Decodes a frame's audio into the next audio buffer. */
int movie_decode_audio(u8* frame)
{
    MoviePlayer* p = MOVIE();
    int intr;
    MovieState* s;
    MovieAudioBuf* ab;

    intr = OSDisableInterrupts();
    s = &p->st;
    ab = &s->abuf[s->audio_wr];
    ab->remain = THPAudioDecode(ab->base, frame, 0);
    ab->cur = ab->base;
    s->audio_wr = (s->audio_wr + 1) % MOVIE_AUDIO_BUFS;
    OSRestoreInterrupts(intr);
    return 1;
}

/* Number of the frame in the planes; -1 unless playing. */
int movie_get_cur_frame(void)
{
    MoviePlayer* p = MOVIE();
    MoviePlanes* pl = &p->st.planes;

    if (movie_active[0] == 0) {
        return -1;
    }
    if (p->st.stage != MOVIE_STAGE_PLAYING) {
        return -1;
    }
    return pl->cur_frame;
}

/* Frame count of the open movie; -1 until the header is read. */
int movie_get_frame_count(void)
{
    MoviePlayer* p = MOVIE();

    if (movie_active[0] == 0) {
        return -1;
    }
    if (p->st.stage < 5) {
        return -1;
    }
    return p->st.hdr.num_frames;
}

/* Draws the current frame as a quad at (x, y, z) of size w by h with the YUV to RGB TEV. Returns 0 unless a frame was decoded. */
int movie_draw_frame(f32 x, f32 y, f32 z, f32 w, f32 h)
{
    MovieState* s = &MOVIE()->st;
    Mtx m;
    GXTexObj tex_y;
    GXTexObj tex_u;
    GXTexObj tex_v;
    int hh;
    int hw;
    u16 tw;
    u16 th;
    f32 x2;
    f32 y2;

    if (movie_active[0] == 0) {
        return 0;
    }
    if (s->stage != MOVIE_STAGE_PLAYING) {
        return 0;
    }
    if (s->planes.cur_frame < 0) {
        return 0;
    }
    tw = s->video.width;
    th = s->video.height;
    gfx_invalidate_hsd_state();
    GXSetDither(GX_FALSE);
    PSMTXIdentity(m);
    m[1][1] *= -1.0f;
    m[2][2] *= -1.0f;
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetNumChans(0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 0);
    GXSetNumTevStages(4);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);

    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_A0);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);

    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K1);
    GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_K1_A);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);

    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);

    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_APREV, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKColorSel(GX_TEVSTAGE3, GX_TEV_KCSEL_K2);

    {
        GXColorS10 c0 = { -90, 0, -114, 135 };
        GXSetTevColorS10(GX_TEVREG0, c0);
    }
    {
        GXColor k0 = { 0, 0, 0xE2, 0x58 };
        GXSetTevKColor(GX_KCOLOR0, k0);
    }
    {
        GXColor k1 = { 0xB3, 0, 0, 0xB6 };
        GXSetTevKColor(GX_KCOLOR1, k1);
    }
    {
        GXColor k2 = { 0xFF, 0, 0xFF, 0x80 };
        GXSetTevKColor(GX_KCOLOR2, k2);
    }
    GXInvalidateTexAll();

    GXInitTexObj(&tex_y, s->planes.y, tw, th, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tex_y, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tex_y, GX_TEXMAP0);

    hw = tw >> 1;
    hh = th >> 1;
    GXInitTexObj(&tex_u, s->planes.u, hw, hh, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tex_u, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tex_u, GX_TEXMAP1);

    GXInitTexObj(&tex_v, s->planes.v, hw, hh, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tex_v, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&tex_v, GX_TEXMAP2);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, z);
    GXTexCoord2u16(0, 0);
    x2 = x + w;
    GXPosition3f32(x2, y, z);
    GXTexCoord2u16(1, 0);
    y2 = y + h;
    GXPosition3f32(x2, y2, z);
    GXTexCoord2u16(1, 1);
    GXPosition3f32(x, y2, z);
    GXTexCoord2u16(0, 1);
    GXEnd();
    gfx_set_2d_state();
    return 1;
}

/* Draws the current frame over the whole screen and copies the EFB into texture slot `slot`. Returns 0 when there is nothing to draw. */
int movie_draw(s32 slot)
{
    /* Written this way to match the original build; see docs/hard-functions.md, movie_draw. */
    int v[2];
    if (!movie_draw_frame(-320.0f, -240.0f, 633.0f, 640.0f, 480.0f)) {
        return 0;
    }
    gfx_cmd_color_update(1);
    gfx_cmd_alpha_update(1);
    gfx_set_z_mode(3);
    v[0] = tex_slot_capture(slot, 1, 1);
    v[1] = -1;
    gfx_set_z_mode(v[1]);
    gfx_cmd_alpha_update(v[1]);
    gfx_cmd_color_update(v[1]);
    return v[0];
}

/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The movie (THP) player, src/game/thp.c, 0x800CAF74-0x800CCF1C. It is the
 * Dolphin SDK "THPSimple" demo player folded into one structure. The structure
 * lives in the game arena (game_arena_base + 0xC8000, 0x2AB0 bytes). It is driven by:
 *   - a detached thread (priority 9) that runs a small state machine;
 *   - DVD read callbacks (the THP file is read one frame at a time through the
 *     game's file loader, request ids 0x5000xxxx);
 *   - the AI DMA callback that mixes the movie's audio into the sound driver's
 *     output buffer.
 * Video frames are decoded with the SDK's THPVideoDecode (src/dolphin/thp/THPDec.c)
 * into three planes (Y, U, V). movie_draw_frame draws them as a 640x480 quad with
 * a 4 stage TEV that does the YUV to RGB conversion. Audio is decoded with
 * THPAudioDecode into a ring of six buffers.
 *
 * Users: the title scene (8) opens "Movie/fka_opmv.thp" once its jingle has
 * played (movie_open(0, 0)). It calls movie_update every logic tick, draws with
 * movie_draw_frame and shuts down with movie_shutdown. Scene 10 (SCENE_MOVIE, a debug
 * viewer pushed from the debug menu) does the same with movie_draw in its HUD
 * pass and loops the movie. movie_init(mode) must run first. Mode 0 starts the
 * movie's own AI DMA. Modes 1 and 2 chain to the sound driver's DMA callback and
 * mix the movie audio into its output (the callers pass snd_is_active() != 0).
 */
#ifndef GAME_THP_H
#define GAME_THP_H

#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <dolphin/types.h>

/* How many decoded-but-not-yet-shown frames the reader keeps ahead (read ring). */
#define MOVIE_READ_BUFS 20
/* Audio buffers of the decode-to-mixer ring. */
#define MOVIE_AUDIO_BUFS 6
/* Offset of the player in the game arena. */
#define MOVIE_ARENA_OFFSET 0xC8000

/*
 * MovieState.stage, the state machine movie_player_step steps (the player thread runs
 * it whenever movie_wake_thread wakes it; the DVD callbacks advance it by one when
 * their reads are done). Odd/even pairs are "issue the reads" and "wait for
 * them".
 */
#define MOVIE_STAGE_IDLE 0     /* nothing open, or stopped for good (movie_stop on a stopped movie) */
#define MOVIE_STAGE_STOPPED 1  /* open but stopped (movie_stop while playing); the title polls it */
/* just opened: wait until no stream request is pending, then read the 0x30 byte header */
#define MOVIE_STAGE_OPEN 2
#define MOVIE_STAGE_HEADER 3   /* header read queued */
#define MOVIE_STAGE_COMP 5     /* header in: check "THP" and version 1.0, queue the component table */
#define MOVIE_STAGE_INFO 7     /* queue one read per component (video 8 bytes, audio 12 bytes) */
/* movie_restart from a playing or stopped movie: wait for the stream requests, then rebuild the ring */
#define MOVIE_STAGE_REWIND 9
#define MOVIE_STAGE_BUFFER 10  /* carve the frame/audio buffers out of the arena and queue the first 20 frame reads */
#define MOVIE_STAGE_PRELOAD 11 /* prefetch of the first 20 frames in flight */
#define MOVIE_STAGE_PLAYING 12 /* movie_update decodes one frame per call */

/* The 0x30 byte THP file header (version 1.0). */
typedef struct MovieHeader {
    /* 0x00 */ char magic[4]; /* "THP" */
    /* 0x04 */ u32 version;   /* 0x00010000 */
    /* 0x08 */ u32 max_buffer_size;
    /* 0x0C */ u32 max_audio_samples;
    /* 0x10 */ f32 fps;
    /* 0x14 */ u32 num_frames;
    /* 0x18 */ u32 first_frame_size;
    /* 0x1C */ u32 data_size;
    /* 0x20 */ u32 component_offset;
    /* 0x24 */ u32 offsets_offset;
    /* 0x28 */ u32 first_frame_offset;
    /* 0x2C */ u32 last_frame_offset;
} MovieHeader;

/* Component table at THP header.component_offset: how many components a frame holds and what each is (0 video, 1
   audio). */
typedef struct MovieCompInfo {
    /* 0x00 */ u32 num_components;
    /* 0x04 */ u8 frame_comp[16];
} MovieCompInfo; /* size 0x14 */

typedef struct MovieVideoInfo {
    /* 0x0 */ u32 width;
    /* 0x4 */ u32 height;
} MovieVideoInfo; /* size 8 (THP 1.0) */

typedef struct MovieAudioInfo {
    /* 0x0 */ u32 channels;
    /* 0x4 */ u32 frequency;
    /* 0x8 */ u32 samples;
} MovieAudioInfo; /* size 0xC (THP 1.0) */

/* One slot of the frame ring: the raw (still compressed) frame as read from the disc. */
typedef struct MovieBuf {
    /* 0x0 */ u8* data;
    /* 0x4 */ u32 frame;  /* number of the frame held */
    /* 0x8 */ s32 filled; /* 1 once the read finished, until the frame is decoded */
} MovieBuf;

/* The three planes THPVideoDecode writes and the number of the frame they hold. */
typedef struct MoviePlanes {
    /* 0x0 */ u8* y;
    /* 0x4 */ u8* u;
    /* 0x8 */ u8* v;
    /* 0xC */ s32 cur_frame; /* -1 before the first frame is decoded */
} MoviePlanes; /* size 0x10 */

/* One slot of the audio ring: decoded 16 bit stereo samples waiting for the mixer. */
typedef struct MovieAudioBuf {
    /* 0x0 */ s16* base;
    /* 0x4 */ s16* cur;    /* next sample the mixer takes */
    /* 0x8 */ u32 remain;  /* samples (L and R pairs) left; 0 = empty */
} MovieAudioBuf;

/* The player state, 0x24C bytes (cleared when a movie is opened). */
typedef struct MovieState {
    /* 0x000 */ MovieHeader hdr;
    /* 0x030 */ MovieCompInfo comp;
    /* 0x044 */ MovieVideoInfo video;
    /* 0x04C */ MovieAudioInfo audio;
    /* 0x058 */ MovieBuf rbuf[MOVIE_READ_BUFS];
    /* 0x148 */ MovieAudioBuf abuf[MOVIE_AUDIO_BUFS];
    /* 0x190 */ MoviePlanes planes;
    /* 0x1A0 */ char path[0x80];
    /* 0x220 */ u8* buf_base; /* start of the memory the frame/audio buffers are carved from */
    /* 0x224 */ u8* work;     /* THPVideoDecode work area (right behind them) */
    /* 0x228 */ f32 vol_cur;
    /* 0x22C */ f32 vol_target;
    /* 0x230 */ f32 vol_step; /* added per sample while fade_left != 0 */
    /* 0x234 */ u32 next_off;  /* file offset of the next frame to read */
    /* 0x238 */ u32 next_size; /* its size (taken from the previous frame's header) */
    /* 0x23C */ s32 fade_left; /* samples of the volume fade left */
    /* 0x240 */ u32 read_frame; /* next frame number to read */
    /* 0x244 */ u8 read_idx;    /* ring slot the next read goes to */
    /* 0x245 */ u8 disp_idx;    /* ring slot the next decode takes */
    /* 0x246 */ u8 audio_wr;    /* audio ring slot the decoder fills */
    /* 0x247 */ u8 audio_rd;    /* audio ring slot the mixer drains */
    /* 0x248 */ u8 stage;       /* MOVIE_STAGE_*, stepped by movie_player_step */
    /* 0x249 */ u8 pending;     /* header-chunk reads still in flight (movie_on_header_read counts it down) */
    /* 0x24A */ u8 has_audio : 1; /* the file has an audio component (0x80) */
    /* 0x24A */ u8 audio_on : 1;  /* the mixer outputs the movie audio (0x40; movie_set_audio_on, off after open) */
    /* 0x24A */ u8 paused : 1;    /* movie_set_paused: decode and mixer stand still (0x20) */
    /* 0x24A */ u8 loop : 1;      /* start again at frame 0 after the last frame (0x10) */
    /* 0x24A */ u8 error : 1;     /* a read or decode failed (0x08); every entry point returns 0 from now on */
    /* 0x24B */ u8 pad_24B;
} MovieState; /* size 0x24C */

typedef struct MoviePlayer {
    /* 0x0000 */ u8 scratch[0x40];   /* DMA aligned landing area of the header reads (copied to the state by
                                        movie_on_header_read) */
    /* 0x0040 */ s16 dma[2][0x140];  /* the two AI DMA buffers, 160 stereo samples each */
    /* 0x0540 */ MovieState st;
    /* 0x078C */ u8 pad_78C[4];
    /* 0x0790 */ OSThread thread;    /* 0x310 bytes */
    /* 0x0AA0 */ u8 stack[0x2000];
    /* 0x2AA0 */ AIDCallback old_cb; /* the sound driver's AI DMA callback this one replaced */
    /* 0x2AA4 */ uintptr_t prev_buf;  /* DMA buffer the old callback queued one call ago */
    /* 0x2AA8 */ uintptr_t cur_src;   /* DMA buffer the old callback queued last (mixed with the movie audio) */
    /* 0x2AAC */ u8 buf_idx;         /* DMA buffer being filled */
    /* 0x2AAD */ u8 mode;            /* 0 own DMA, 1 and 2 mix into the sound driver's output */
    /* 0x2AAE */ u8 pad_2AAE[2];
} MoviePlayer; /* size 0x2AB0 */

/* 0x800CAF74: draws the current frame over the whole 640x480 screen (movie_draw_frame at (-320, -240, 633)) and copies
   the EFB into texture slot `slot`; 0 when there is nothing to draw. */
int movie_draw(s32 slot);
/* 0x800CB014: draws the current frame as a quad at (x, y, z) of size w x h (2D layer coordinates, y down) with the 4
   stage YUV to RGB TEV. 0 unless the movie is playing and a frame was decoded. */
int movie_draw_frame(f32 x, f32 y, f32 z, f32 w, f32 h);
/* 0x800CB6F4: number of frames of the open movie, -1 until the header is read. */
int movie_get_frame_count(void);
/* 0x800CB738: number of the frame in the planes (the one that is drawn), -1 unless playing. */
int movie_get_cur_frame(void);
/* 0x800CB8A4: per logic tick. Decodes the next frame of the ring (video, and the audio into the audio ring when it has
   room) and queues the next read; 1 when a frame was consumed. While the movie is still opening it wakes the player
   thread instead and returns 0. */
int movie_update(void);
/* 0x800CBA78: sets the volume (0..127) with a linear fade over `fade` milliseconds (fade * 32 samples at 32 kHz; 0 = at
   once); 0 if there is no audio. */
int movie_set_volume(int fade, f32 volume);
/* 0x800CBBD8: turns the movie audio output on or off (it is off after open); only while playing. */
int movie_set_audio_on(int on);
/* 0x800CBC88: pauses (1) or resumes (0) decode and audio. */
int movie_set_paused(int pause);
/* 0x800CBD28: restarts the movie: from playing or stopped it rebuilds the ring and prefetches from frame 0, from any
   other state it goes back to re-reading the header. */
int movie_restart(void);
/* 0x800CBD9C: stops: playing becomes stopped (stage 1), an opening movie goes idle. */
int movie_stop(void);
/* 0x800CC590: wakes the player thread (no-op from the thread itself, when the player is down or in error). */
int movie_wake_thread(void);
/* 0x800CC64C: opens a THP file by DVD path; 0 if the path does not resolve. The movie then runs through its open states
   on the player thread. */
int movie_open_path(char* path, int loop);
/* 0x800CC74C: opens movie `index` of the table of file names (only 0, "Movie/fka_opmv.thp"). */
int movie_open(int index, int loop);
/* 0x800CC794: shuts the player down (restores the sound driver's DMA callback, cancels the thread, disables the locked
   cache); 0 if it was not up. */
int movie_shutdown(void);
/* 0x800CCD4C: brings the player up (THPInit, AI DMA hook, thread); mode 0 own DMA, 1 and 2 mix with the sound driver; 0
   on failure. */
int movie_init(int mode);

#endif /* GAME_THP_H */

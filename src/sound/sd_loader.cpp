// Konami sound driver, unit 4: 0x800E16C0-0x800E2494 (docs/sound-splits.md).
// Volume curve, the two DVD/ARAM streaming state machines (bank loads from grp.pac, stream data from str.pac) and the
// start-up read of the two pack headers. Written in descending address order (-inline deferred,auto emits functions in
// reverse source order, callbacks therefore come before the functions that register them).
#include <sound/driver_internal.h>

extern u8* g_sd_stream_buf;   /* the 0x80040 byte DVD read buffer (data starts at +0x20 / +0x40040) */
extern u8 sd_str_header[];  /* the str.pac header (0x160 bytes), defined by the init unit */
extern u32 sd_grp_header[]; /* the grp.pac header (0x300 bytes), defined by the init unit */

// Volume curve: 128 entries, 0 to 0x400 (about 0.5 dB steps near the top).
u16 sd_volume_table[128] = {
    0x0000, 0x0001, 0x0001, 0x0001, 0x0002, 0x0002, 0x0003, 0x0004,
    0x0005, 0x0006, 0x0008, 0x0009, 0x000B, 0x000C, 0x000E, 0x0010,
    0x0012, 0x0014, 0x0017, 0x0019, 0x001C, 0x001E, 0x0021, 0x0024,
    0x0027, 0x002A, 0x002E, 0x0031, 0x0035, 0x0038, 0x003C, 0x0040,
    0x0044, 0x0048, 0x004D, 0x0051, 0x0056, 0x005A, 0x005F, 0x0064,
    0x0069, 0x006E, 0x0074, 0x0079, 0x007F, 0x0084, 0x008A, 0x0090,
    0x0096, 0x009C, 0x00A3, 0x00A9, 0x00B0, 0x00B6, 0x00BD, 0x00C4,
    0x00CB, 0x00D2, 0x00DA, 0x00E1, 0x00E9, 0x00F0, 0x00F8, 0x0100,
    0x0108, 0x0110, 0x0119, 0x0121, 0x012A, 0x0132, 0x013B, 0x0144,
    0x014D, 0x0156, 0x0160, 0x0169, 0x0173, 0x017C, 0x0186, 0x0190,
    0x019A, 0x01A4, 0x01AF, 0x01B9, 0x01C4, 0x01CE, 0x01D9, 0x01E4,
    0x01EF, 0x01FA, 0x0206, 0x0211, 0x021D, 0x0228, 0x0234, 0x0240,
    0x024C, 0x0258, 0x0265, 0x0271, 0x027E, 0x028A, 0x0297, 0x02A4,
    0x02B1, 0x02BE, 0x02CC, 0x02D9, 0x02E7, 0x02F4, 0x0302, 0x0310,
    0x031E, 0x032C, 0x033B, 0x0349, 0x0358, 0x0366, 0x0375, 0x0384,
    0x0393, 0x03A2, 0x03B2, 0x03C1, 0x03D1, 0x03E0, 0x03F0, 0x0400,
};

// State of the bank load machine (sd_bank_loader_step), 0x50 bytes of .bss (only this unit touches it).
typedef struct SndLoadState {
    u8 pad00[0x2C];
    s32 chunk;          /* 0x2C: bytes of the read in flight */
    s32 pos;            /* 0x30: bytes of the bank already copied to ARAM */
    s32 total;          /* 0x34: size of the bank's sample data */
    u8 pad38[4];
    u32 saved_count;    /* 0x3C: sound count of the bank, restored when the load is done */
    SndGroupBank* bank; /* 0x40: the bank being loaded */
    SndGroupReq* req;   /* 0x44: the request being served */
    u8 pad48[8];
} SndLoadState;         /* size 0x50 */

static SndLoadState snd_load; /* sd_load_state */

extern "C" {

void sd_memset(u8* p, int v, int n);
void sd_memcpy(u8* d, u8* s, int n);

// The DVD states that stop the state machines (fatal error, no disc, cover open, wrong disc, retry).
static int snd_dvd_ready(DVDCommandBlock* cb)
{
    switch (DVDGetCommandBlockStatus(cb)) {
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        return 0;
    default:
        return 1;
    }
}

// DVD callback, the grp.pac header has been read
void sd_grp_header_cb(s32 result, DVDFileInfo* fi)
{
    g_sd->grp_header_ready = 1;
}

// DVD callback, the str.pac header has been read
void sd_str_header_cb(s32 result, DVDFileInfo* fi)
{
    g_sd->str_header_ready = 1;
}

// Read the headers of grp.pac (0x300 bytes) and str.pac (0x160 bytes)
void sd_read_pack_headers(void)
{
    DVDFastOpen(sd_path_entry("/sd_intr/", "grp.pac"), &g_sd->grp_pack_file);
    DVDReadAsyncPrio(&g_sd->grp_pack_file, sd_grp_header, 0x300, 0, sd_grp_header_cb, 0);
    DVDFastOpen(sd_path_entry("/sd_strm/", "str.pac"), &g_sd->str_pack_file);
    DVDReadAsyncPrio(&g_sd->str_pack_file, sd_str_header, 0x160, 0, sd_str_header_cb, 0);
}

// DVD callback of the stream reads: the read is done, advance the phase of the current stream
void sd_stream_dvd_cb(s32 result, DVDFileInfo* fi)
{
    g_sd->busy_flags &= ~2;
    switch (g_sd->stream[g_sd->ev_stream].load_step) {
    case 0x14:
        g_sd->stream[g_sd->ev_stream].load_step = 0x1E;
        break;
    case 0xD2:
        g_sd->stream[g_sd->ev_stream].load_step = 0xDC;
        break;
    case 0xE6:
        g_sd->stream[g_sd->ev_stream].load_step = 0x12C;
        break;
    case 0x104:
        g_sd->stream[g_sd->ev_stream].load_step = 0x12C;
        break;
    }
}

// ARQ callback of the stream data: the transfer to ARAM is done
void sd_stream_arq_cb(ARQRequest* req)
{
    if (g_sd->stream[g_sd->ev_stream].load_step == 0x136) {
        g_sd->stream[g_sd->ev_stream].load_step = 0x190;
    }
}

// The stream machine: advance the phase of the stream of the current event (open str.pac, read the
// 0xE0 byte header, work out the ARAM layout, read the data in pieces and send it to ARAM with ARQ)
void sd_stream_loader_step(void)
{
    SndStream* st;
    SndEvent* ev;
    int idx = g_sd->ev_stream;

    if (idx == -1) {
        return;
    }
    if (g_sd->busy_flags != 0) {
        return;
    }
    if ((u32)g_sd->stream[idx].load_step > 10) {
        if (!snd_dvd_ready(&g_sd->stream_file.cb)) {
            return;
        }
    }
    st = &g_sd->stream[idx];
    ev = &g_sd->event[g_sd->ev_head];
    switch (st->load_step) {
    case SND_LOAD_START:
        g_sd->busy_flags |= 2;
        DVDFastOpen(st->id, &g_sd->stream_file);
        DVDReadAsyncPrio(&g_sd->stream_file, g_sd_stream_buf + 0x20, 0xE0, st->file_offset, sd_stream_dvd_cb, 1);
        st->load_step = 0x14;
        break;
    case 0x14:
    case 0xD2:
    case 0xE6:
    case 0x104:
    case 0x136:
        break;
    case 0x1E: {
        SndStreamBank* bank = &g_sd->stream_bank[idx];
        sd_memcpy((u8*)bank, g_sd_stream_buf + 0x20, 0xE0);
        st->flags = *(u32*)&bank->header[8] | st->flags;
        st->play_chunk = 0;
        st->fill_chunk = 1;
        st->read_offset = 0;
        st->reading = 1;
        st->loops = bank->sound[0].loop_flag;
        st->chunk_count = st->aram_size / 0x40000;
        st->chunk_size = GAME_DIV(st->aram_size, (s32)st->chunk_count);
        st->loop_addr = bank->sound[0].loop_addr;
        st->end_addr = bank->sound[0].end_addr;
        if (st->loops == 0) {
            if (GAME_MODU((u32)st->end_addr, (u32)(st->aram_size * 2)) < 0x200) {
                st->end_addr = bank->sound[0].end_addr - 0x200;
            } else {
                st->end_addr = bank->sound[0].end_addr;
            }
        }
        if ((u32)st->aram_size < (((u32)st->end_addr + 0x3F) & ~0x3F) / 2) {
            st->loop_hi = st->aram_addr * 2 + 2;
            st->loop_end = (st->aram_addr + st->aram_size) * 2 - 1;
            st->mono = 1;
        } else {
            u32 hi;
            if (st->loops != 0) {
                hi = st->loop_addr + st->aram_addr * 2;
            } else {
                hi = g_sd->aram_chunk * 2 + 2;
            }
            st->loop_hi = hi;
            st->loop_end = st->end_addr + st->aram_addr * 2;
            st->mono = 0;
        }
        st->pos = st->aram_addr * 2 + 2;
        st->load_step = 0xC8;
    }
    case SND_LOAD_NEXT: {
        int len;
        int fcc;
        fcc = st->end_addr;
        len = (fcc + 0x3F) & ~0x3F;
        if ((u32)st->read_offset >= (u32)len / 2 && (st->loops == 0 || st->mono == 0)) {
            st->load_step = SND_LOAD_END;
            break;
        }
        if ((u32)ev->serial == 0 && len / 2 - st->read_offset < st->aram_size && st->loops == 0 && st->mono != 0) {
            st->end_off = fcc - st->read_offset * 2;
            if ((u32)st->end_off < 0x200) {
                st->end_off = 0x202;
            }
            st->state |= 2;
        }
        st->load_step = 0xC8;
    }
    case 0xC8: {
        int size;
        g_sd->busy_flags |= 2;
        DVDFastOpen(st->id, &g_sd->stream_file);
        size = ((st->end_addr + 0x3F) & ~0x3F) / 2 - st->read_offset;
        if (size < st->chunk_size) {
            g_sd->xfer = size;
            DVDReadAsyncPrio(&g_sd->stream_file, g_sd_stream_buf + 0x20, g_sd->xfer, st->read_offset + 0xE0 + st->file_offset, sd_stream_dvd_cb, 1);
            st->load_step = 0xD2;
        } else {
            g_sd->xfer = st->chunk_size;
            DVDReadAsyncPrio(&g_sd->stream_file, g_sd_stream_buf + 0x20, g_sd->xfer + 0x20, st->read_offset + 0xE0 + st->file_offset, sd_stream_dvd_cb, 1);
            st->load_step = 0x104;
        }
        break;
    }
    case 0xDC:
        if (st->loops == 0 || st->mono == 0) {
            st->load_step = 0x118;
            break;
        }
        g_sd->busy_flags |= 2;
        st->read_offset = (u32)(st->loop_addr - 2) >> 1;
        DVDReadAsyncPrio(&g_sd->stream_file, g_sd_stream_buf + g_sd->xfer + 0x20, st->chunk_size - g_sd->xfer + 0x20,
                         st->read_offset + 0xE0 + st->file_offset, sd_stream_dvd_cb, 1);
        st->read_offset -= g_sd->xfer;
        g_sd->xfer = st->chunk_size;
        st->load_step = 0xE6;
        break;
    case 0x118:
        st->reading = 0;
        sd_memset(g_sd_stream_buf + g_sd->xfer + 0x20, 0, st->chunk_size - g_sd->xfer);
        g_sd->xfer = st->chunk_size;
        st->load_step = 0x12C;
    case 0x12C:
        ARQPostRequest(&g_sd->arq_stream, 0x3100002, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_HIGH, (uintptr_t)(g_sd_stream_buf + 0x20),
                       st->aram_addr + st->chunk_size * ev->serial, g_sd->xfer, sd_stream_arq_cb);
        st->load_step = 0x136;
        break;
    case 0x190:
        st->read_offset += g_sd->xfer;
        if (st->state & 0xC0000000) {
            sd_stream_start_checked(idx, 0);
        }
        if (ev->serial == st->chunk_count - 1) {
            u8* tail = g_sd_stream_buf + 0x40000;
            st->adpcm_loop.loop_yn2 = tail[0x1E];
            st->adpcm_loop.loop_yn1 = tail[0x1F];
            st->adpcm_loop.loop_pred_scale = tail[0x20];
        }
        st->load_step = SND_LOAD_END;
    case SND_LOAD_END:
        g_sd->ev_head = (g_sd->ev_head + 1) & 0x1F;
        g_sd->ev_stream = -1;
        st->load_step = 0;
        break;
    }
}

// DVD callback of the bank reads
void sd_bank_dvd_cb(s32 result, DVDFileInfo* fi)
{
    g_sd->busy_flags &= ~4;
    g_sd->bank_load_step++;
}

// ARQ callback of the bank transfer
void sd_bank_arq_cb(ARQRequest* req)
{
    g_sd->bank_load_step++;
}

// The bank load machine (its step in g_sd->bank_load_step): open grp.pac, read the 0x6020 byte bank header, then the
// samples in pieces of at most 0x40000 bytes, each sent to the group's ARAM region with ARQ
void sd_bank_loader_step(void)
{
    SndLoadState* L = &snd_load;

    if (g_sd->busy_flags != 0) {
        return;
    }
    if (g_sd->bank_load_step > 1) {
        if (!snd_dvd_ready(&g_sd->group_file.cb)) {
            return;
        }
    }
    switch (g_sd->bank_load_step) {
    case 1:
        g_sd->busy_flags |= 4;
        L->req = &g_sd->greq[g_sd->greq_head];
        DVDFastOpen(L->req->entry, &g_sd->group_file);
        DVDReadAsyncPrio(&g_sd->group_file, g_sd_stream_buf + 0x40040, 0x6020, L->req->offset, sd_bank_dvd_cb, 2);
        g_sd->bank_load_step++;
        break;
    case 3:
        L->bank = &g_sd->group_bank[L->req->group];
        sd_memcpy((u8*)L->bank, g_sd_stream_buf + 0x40040, 0x6020);
        L->saved_count = L->bank->count;
        L->bank->count = 0;
        L->total = L->bank->sample_size;
        L->pos = 0;
        g_sd->bank_load_step++;
    case 4: {
        int pos;
        int n;
        g_sd->busy_flags |= 4;
        pos = L->pos;
        n = (L->total - pos > 0x40000) ? 0x40000 : L->total - pos;
        L->chunk = n;
        DVDReadAsyncPrio(&g_sd->group_file, g_sd_stream_buf + 0x40040, n, pos + 0x6020 + L->req->offset, sd_bank_dvd_cb, 2);
        g_sd->bank_load_step++;
        break;
    }
    case 6:
        ARQPostRequest(&g_sd->arq_group, 0x3100003, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_LOW, (uintptr_t)(g_sd_stream_buf + 0x40040),
                       g_sd->group[L->req->group].aram_base + L->pos, L->chunk, sd_bank_arq_cb);
        g_sd->bank_load_step++;
        break;
    case 8:
        L->pos += L->chunk;
        if (L->total - L->pos > 0) {
            int pos;
            int n;
            g_sd->busy_flags |= 4;
            pos = L->pos;
            n = (L->total - pos > 0x40000) ? 0x40000 : L->total - pos;
            L->chunk = n;
            DVDReadAsyncPrio(&g_sd->group_file, g_sd_stream_buf + 0x40040, n, pos + 0x6020 + L->req->offset, sd_bank_dvd_cb,
                             2);
            g_sd->bank_load_step = 5;
            break;
        }
    case 9:
        L->bank->count = L->saved_count;
        g_sd->greq_head = (g_sd->greq_head + 1) & 0xF;
        g_sd->bank_load_step = 0;
        break;
    }
}

// Run both state machines
void sd_poll(void)
{
    sd_stream_loader_step();
    sd_bank_loader_step();
}

// Volume curve (0 to 0x7F -> 0 to 0x400)
int sd_volume_curve(int volume)
{
    if (volume < 0) {
        volume = 0;
    } else if (volume > 0x7F) {
        volume = 0x7F;
    }
    return sd_volume_table[volume];
}
}

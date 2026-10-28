// Konami sound driver, unit 6: 0x800E25F4-0x800E2CC0 (docs/sound-splits.md).
// The command dispatcher, the "pack headers loaded" check, the driver initialisation, and the data the driver owns: the
// sound-effect script lists (read by the interpreter sd_script_run) and the global buffers. Written in descending address
// order (-inline deferred,auto emits functions in reverse source order).
#include <sound/driver_internal.h>

/*
 * Sound-effect scripts (.data 0x8018D168-0x8018E230): one list of s32 command words per sound id, each list ends with -1.
 * sd_script_run walks them (11 commands; its jump table has 35 entries because it spans the values -1 to 33, see
 * sd_stream.cpp); sd_evt_empty is the empty list. sd_event_scripts maps the
 * low bits of an event id to its list.
 */
s32 sd_evt_empty[1] = { -1 };
s32 sd_evt_1000[7] = { 16, 63, 0, 500, 0, 3, -1 };
s32 sd_evt_1036[7] = { 16, 48, 0, 2000, 0, 3, -1 };
s32 sd_evt_1037[7] = { 16, 15, 0, 2000, 0, 3, -1 };
s32 sd_evt_1044[13] = { 5, 16, 15, 1, 14000, 127, 16, 15, 0, 50, 0, 3, -1 };
s32 sd_evt_1038[7] = { 16, 48, 0, 1000, 0, 3, -1 };
s32 sd_evt_1039[7] = { 16, 48, 0, 4000, 0, 3, -1 };
s32 sd_evt_103B[7] = { 16, 48, 0, 6000, 0, 3, -1 };
s32 sd_evt_103C[7] = { 16, 48, 0, 6000, 0, 3, -1 };
s32 sd_evt_1009[7] = { 4, 16, 15, 1, 1000, 0, -1 };
s32 sd_evt_100A[7] = { 5, 16, 15, 1, 2000, 127, -1 };
s32 sd_evt_103A[7] = { 5, 16, 15, 1, 10000, 127, -1 };
s32 sd_evt_1041[7] = { 5, 16, 15, 1, 14000, 127, -1 };
s32 sd_evt_100C[13] = { 16, 3, 2, 7000, 127, 8, 16, 12, 2, 16000, 0, 8, -1 };
s32 sd_evt_100D[13] = { 16, 3, 2, 16000, 0, 8, 16, 12, 2, 7000, 127, 8, -1 };
s32 sd_evt_103D[17] = { 1, 48, 6, 2, 4, 100, 0, 0, 127, 6, 3, 5, 100, 0, 0, 127, -1 };
s32 sd_evt_1001[17] = { 1, 48, 2, 2, 4, 100, 0, 0, 127, 2, 3, 5, 100, 0, 0, 127, -1 };
s32 sd_evt_103E[7] = { 16, 48, 0, 2000, 0, 3, -1 };
s32 sd_evt_1002[17] = { 1, 48, 2, 4, 4, 1000, 0, 0, 127, 2, 5, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1003[17] = { 1, 48, 2, 6, 4, 1000, 0, 0, 127, 2, 7, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1004[17] = { 1, 48, 2, 8, 4, 1000, 0, 0, 127, 2, 9, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1005[17] = { 1, 48, 2, 10, 4, 1000, 0, 0, 127, 2, 11, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1006[17] = { 1, 48, 2, 12, 4, 1000, 0, 0, 127, 2, 13, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1007[17] = { 1, 48, 2, 14, 4, 1000, 0, 0, 127, 2, 15, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1008[17] = { 1, 48, 2, 16, 4, 1000, 0, 0, 127, 2, 17, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1034[17] = { 1, 48, 2, 18, 4, 1000, 0, 0, 127, 2, 19, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1035[17] = { 1, 48, 2, 20, 4, 1000, 0, 0, 127, 2, 21, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1040[17] = { 1, 48, 2, 22, 4, 1000, 0, 0, 127, 2, 23, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1042[17] = { 1, 48, 2, 24, 4, 1000, 0, 0, 127, 2, 25, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1043[17] = { 1, 48, 2, 26, 4, 1000, 0, 0, 127, 2, 27, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_100E[35] = {
    1, 15, 32, 12, 2, 0, 2, 28,
    0, 1000, 0, 0, 127, 2, 29, 1,
    1000, 0, 0, 127, 2, 30, 2, 1000,
    0, 0, 127, 2, 31, 3, 1000, 0,
    0, 127, -1,
};
s32 sd_evt_100F[35] = {
    1, 15, 32, 3, 2, 0, 2, 28,
    0, 1000, 0, 0, 127, 2, 29, 1,
    1000, 0, 0, 127, 2, 30, 2, 1000,
    0, 0, 127, 2, 31, 3, 1000, 0,
    0, 127, -1,
};
s32 sd_evt_1010[35] = {
    1, 15, 32, 12, 2, 0, 2, 32,
    0, 1000, 0, 0, 127, 2, 33, 1,
    1000, 0, 0, 127, 2, 34, 2, 1000,
    0, 0, 127, 2, 35, 3, 1000, 0,
    0, 127, -1,
};
s32 sd_evt_1011[35] = {
    1, 15, 32, 3, 2, 0, 2, 32,
    0, 1000, 0, 0, 127, 2, 33, 1,
    1000, 0, 0, 127, 2, 34, 2, 1000,
    0, 0, 127, 2, 35, 3, 1000, 0,
    0, 127, -1,
};
s32 sd_evt_1012[31] = {
    1, 15, 2, 36, 0, 1000, 0, 0,
    127, 2, 37, 1, 1000, 0, 0, 127,
    2, 0, 2, 1000, 0, 0, 127, 2,
    1, 3, 1000, 0, 0, 127, -1,
};
s32 sd_evt_1013[31] = {
    1, 15, 2, 38, 0, 1000, 0, 0,
    127, 2, 39, 1, 1000, 0, 0, 127,
    2, 0, 2, 1000, 0, 0, 127, 2,
    1, 3, 1000, 0, 0, 127, -1,
};
s32 sd_evt_1014[31] = {
    1, 15, 2, 40, 0, 1000, 0, 0,
    127, 2, 41, 1, 1000, 0, 0, 127,
    2, 0, 2, 1000, 0, 0, 127, 2,
    1, 3, 1000, 0, 0, 127, -1,
};
s32 sd_evt_1015[31] = {
    1, 15, 2, 42, 0, 1000, 0, 0,
    127, 2, 43, 1, 1000, 0, 0, 127,
    2, 0, 2, 1000, 0, 0, 127, 2,
    1, 3, 1000, 0, 0, 127, -1,
};
s32 sd_evt_1016[17] = { 1, 48, 2, 44, 4, 1000, 0, 0, 127, 2, 45, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1018[17] = { 1, 48, 2, 46, 4, 1000, 0, 0, 127, 2, 47, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1019[17] = { 1, 48, 2, 48, 4, 1000, 0, 0, 127, 2, 49, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_101A[35] = {
    1, 15, 32, 12, 2, 0, 2, 50,
    0, 1000, 0, 0, 127, 2, 51, 1,
    1000, 0, 0, 127, 2, 52, 2, 1000,
    0, 0, 127, 2, 53, 3, 1000, 0,
    0, 127, -1,
};
s32 sd_evt_101B[35] = {
    1, 15, 32, 3, 2, 0, 2, 50,
    0, 1000, 0, 0, 127, 2, 51, 1,
    1000, 0, 0, 127, 2, 52, 2, 1000,
    0, 0, 127, 2, 53, 3, 1000, 0,
    0, 127, -1,
};
s32 sd_evt_1020[17] = { 1, 48, 2, 54, 4, 1000, 0, 0, 127, 2, 55, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1022[17] = { 1, 48, 2, 56, 4, 1000, 0, 0, 127, 2, 57, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1023[35] = {
    1, 15, 32, 12, 2, 0, 2, 58,
    0, 1000, 0, 0, 127, 2, 59, 1,
    1000, 0, 0, 127, 2, 60, 2, 1000,
    0, 0, 127, 2, 61, 3, 1000, 0,
    0, 127, -1,
};
s32 sd_evt_1024[35] = {
    1, 15, 32, 3, 2, 0, 2, 58,
    0, 1000, 0, 0, 127, 2, 59, 1,
    1000, 0, 0, 127, 2, 60, 2, 1000,
    0, 0, 127, 2, 61, 3, 1000, 0,
    0, 127, -1,
};
s32 sd_evt_1029[17] = { 1, 48, 2, 62, 4, 1000, 0, 0, 127, 2, 63, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_102B[17] = { 1, 48, 2, 64, 4, 1000, 0, 0, 127, 2, 65, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_102E[17] = { 1, 48, 2, 70, 4, 1000, 0, 0, 127, 2, 71, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_102F[17] = { 1, 48, 2, 72, 4, 1000, 0, 0, 127, 2, 73, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1030[17] = { 1, 48, 2, 74, 4, 1000, 0, 0, 127, 2, 75, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1031[17] = { 1, 48, 2, 76, 4, 1000, 0, 0, 127, 2, 77, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1032[17] = { 1, 48, 2, 78, 4, 1000, 0, 0, 127, 2, 79, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_1033[17] = { 1, 48, 2, 80, 4, 1000, 0, 0, 127, 2, 81, 5, 1000, 0, 0, 127, -1 };
s32 sd_evt_103F[17] = { 1, 48, 2, 82, 4, 1000, 0, 0, 127, 2, 83, 5, 1000, 0, 0, 127, -1 };
/* The sound-effect script table: one list per sound id (low bits of the event id), 0 ends the table. */
s32* sd_event_scripts[70] = {
    sd_evt_1000, sd_evt_1001, sd_evt_1002, sd_evt_1003,
    sd_evt_1004, sd_evt_1005, sd_evt_1006, sd_evt_1007,
    sd_evt_1008, sd_evt_1009, sd_evt_100A, sd_evt_empty,
    sd_evt_100C, sd_evt_100D, sd_evt_100E, sd_evt_100F,
    sd_evt_1010, sd_evt_1011, sd_evt_1012, sd_evt_1013,
    sd_evt_1014, sd_evt_1015, sd_evt_1016, sd_evt_empty,
    sd_evt_1018, sd_evt_1019, sd_evt_101A, sd_evt_101B,
    sd_evt_empty, sd_evt_empty, sd_evt_empty, sd_evt_empty,
    sd_evt_1020, sd_evt_empty, sd_evt_1022, sd_evt_1023,
    sd_evt_1024, sd_evt_empty, sd_evt_empty, sd_evt_empty,
    sd_evt_empty, sd_evt_1029, sd_evt_empty, sd_evt_102B,
    sd_evt_empty, sd_evt_empty, sd_evt_102E, sd_evt_102F,
    sd_evt_1030, sd_evt_1031, sd_evt_1032, sd_evt_1033,
    sd_evt_1034, sd_evt_1035, sd_evt_1036, sd_evt_1037,
    sd_evt_1038, sd_evt_1039, sd_evt_103A, sd_evt_103B,
    sd_evt_103C, sd_evt_103D, sd_evt_103E, sd_evt_103F,
    sd_evt_1040, sd_evt_1041, sd_evt_1042, sd_evt_1043,
    sd_evt_1044, 0,
};

/* .bss in address order (this unit defines them, every other unit reaches them through the names): the str.pac header, the
   pointers to the DVD read buffer and to the driver state (g_sd), the DVD read buffer (32 byte aligned for DVD reads), the
   0x32A28 byte driver state SndState and the grp.pac header. */
u8 sd_str_header[0x160] __attribute__((aligned(32)));        /* str.pac header */
u8* g_sd_stream_buf;
SndState* g_sd;
u8 sd_dvd_buf[0x80040] __attribute__((aligned(32)));      /* DVD read buffer (0x20 header + data, bank header at +0x40040) */
SndState sd_state;
u32 sd_grp_header[0xC0] __attribute__((aligned(32)));        /* grp.pac header (0x300 bytes) */

extern "C" {

// 0x800E2790: initialise the driver: set up the buffers, AR/ARQ/AI/AX, the ARAM layout (6 streams of 0x80000 bytes, then 8
// groups), the per-stream and per-group defaults, master volumes, the reverb and the AX frame callback
int sd_init(void)
{
    long i;

    g_sd_stream_buf = sd_dvd_buf;
    g_sd = &sd_state;
    sd_memset(sd_dvd_buf, 0, 0x80040);
    sd_memset((u8*)g_sd, 0, 0x32A28);
    ARInit(0, 0);
    ARQInit();
    AIInit(0);
    AXInit();
    sd_stream_place(0, 0x640, 0x80000);
    sd_stream_place(1, 0x80640, 0x80000);
    sd_stream_place(2, 0x100640, 0x80000);
    sd_stream_place(3, 0x180640, 0x80000);
    sd_stream_place(4, 0x200640, 0x80000);
    sd_stream_place(5, 0x280640, 0x80000);
    for (i = 0; i != 6; i++) {
        g_sd->stream[i].id = -1;
        g_sd->stream[i].key = -1;
        g_sd->stream[i].voice[0] = -1;
        g_sd->stream[i].voice[1] = -1;
        g_sd->stream[i].fade[0].cur = 0x7F;
        g_sd->stream[i].fade[1].cur = 0x7F;
        g_sd->stream[i].fade[2].cur = 0x7F;
    }
    g_sd->ev_stream = -1;
    sd_group_place(0, 0x300640, 0x600000);
    sd_group_place(1, 0x900640, 0x80000);
    sd_group_place(2, 0x980640, 0x80000);
    sd_group_place(3, 0xA00640, 0x80000);
    sd_group_place(4, 0xA80640, 0x80000);
    sd_group_place(5, 0xB00640, 0x80000);
    sd_group_place(6, 0xB80640, 0x80000);
    sd_group_place(7, 0xC00640, 0xC0000 - 0x2000);
    for (i = 0; i != 8; i++) {
        g_sd->group[i].entry = -1;
        g_sd->group[i].bank = -1;
        g_sd->group[i].fade[0].cur = 0x7F;
        g_sd->group[i].fade[1].cur = 0x7F;
        g_sd->group[i].fade[2].cur = 0x7F;
    }
    for (i = 0; i < 64; i++) {
        g_sd->voice[i].vol = 0x7F;
    }
    for (i = 0; i < 6; i++) {
        g_sd->req[i].path = -1;
        g_sd->req[i].key = -1;
    }
    g_sd->aram_chunk = ARGetBaseAddress();
    /* PC: ARStartDMA takes the main-memory address as u32 (SDK and Aurora), so a host pointer truncates here;
       the audio backend replaces this call or widens the parameter. */
    ARStartDMA(0, (uintptr_t)(g_sd_stream_buf + 0x40040), g_sd->aram_chunk, 0x640);
    if (OSGetSoundMode() == 1) {
        g_sd->stereo = 1;
    } else {
        g_sd->stereo = 0;
    }
    AXSetMode(0);
    sd_set_voice_limits(0, 0x30);
    sd_set_volume_b(0x7F);
    sd_set_volume_a(0x7F);
    sd_set_volume_c(0x7F);
    sd_reverb_setup(0x2000);
    sd_aram_used();
    sd_read_pack_headers();
    sd_srand(OSGetTick());
    AXRegisterCallback((void (*)())sd_ax_callback);
    return 1;
}

// 0x800E2758: have both pack headers (grp.pac, str.pac) been read?
int sd_headers_ready(void)
{
    if (g_sd->grp_header_ready == 0) {
        return 0;
    }
    return g_sd->str_header_ready != 0;
}

// 0x800E25F4: the command dispatcher: the high nibble of the command picks the kind (0x1nnn / 0x2nnn: sound-effect scripts,
// 0x8nbb / 0x9nbb: one-shot sound bb of group n, 0xFnnn: timed sequence nnn), run with interrupts off
int sd_command(int cmd)
{
    int ret;
    int en = OSDisableInterrupts();
    int kind = cmd & 0xF000;
    u16 id = cmd;
    int n;

    switch (kind) {
    case 0x1000:
        n = id & 0xFFF;
        if (n <= 0x44) {
            ret = sd_script_run_ok(cmd, n | 0x90000);
        } else {
            ret = 0;
        }
        break;
    case 0x2000:
        n = id & 0xFFF;
        if (n <= 0x44) {
            ret = sd_script_run_ok(cmd, n | 0xA0000);
        } else {
            ret = 0;
        }
        break;
    case 0x3000: /* 0x3000, 0x5000 and 0xA000 have case labels of their own but do what the default does (nothing) */
        ret = 0;
        break;
    case 0x5000:
        ret = 0;
        break;
    case 0x8000:
        n = (id >> 8) & 0xF;
        ret = sd_play_b(n, id & 0xFF);
        break;
    case 0x9000:
        n = (id >> 8) & 0xF;
        ret = sd_play_a(n, id & 0xFF);
        break;
    case 0xA000:
        ret = 0;
        break;
    case 0xF000:
        ret = sd_seq_start(cmd);
        break;
    default:
        ret = 0;
        break;
    }
    OSRestoreInterrupts(en);
    return ret;
}
}

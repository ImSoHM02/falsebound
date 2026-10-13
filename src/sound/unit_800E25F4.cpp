// Konami sound driver, unit 6: 0x800E25F4-0x800E2CC0 (docs/sound-splits.md).
// The command dispatcher, the "pack headers loaded" check, the driver initialisation, and the data the driver owns: the
// sound-effect script lists (read by the interpreter fn_800DEC70) and the global buffers. Written in descending address
// order (-inline deferred,auto emits functions in reverse source order).
#include <sound/driver_internal.h>

/*
 * Sound-effect scripts (.data 0x8018D168-0x8018E230): one list of s32 command words per sound id, each list ends with -1.
 * fn_800DEC70 walks them (35 commands, see unit_800DDB3C.cpp); lbl_8018D168 is the empty list. lbl_8018E118 maps the
 * low bits of an event id to its list.
 */
s32 lbl_8018D168[1] = { -1 };
s32 lbl_8018D16C[7] = { 16, 63, 0, 500, 0, 3, -1 };
s32 lbl_8018D188[7] = { 16, 48, 0, 2000, 0, 3, -1 };
s32 lbl_8018D1A4[7] = { 16, 15, 0, 2000, 0, 3, -1 };
s32 lbl_8018D1C0[13] = { 5, 16, 15, 1, 14000, 127, 16, 15, 0, 50, 0, 3, -1 };
s32 lbl_8018D1F4[7] = { 16, 48, 0, 1000, 0, 3, -1 };
s32 lbl_8018D210[7] = { 16, 48, 0, 4000, 0, 3, -1 };
s32 lbl_8018D22C[7] = { 16, 48, 0, 6000, 0, 3, -1 };
s32 lbl_8018D248[7] = { 16, 48, 0, 6000, 0, 3, -1 };
s32 lbl_8018D264[7] = { 4, 16, 15, 1, 1000, 0, -1 };
s32 lbl_8018D280[7] = { 5, 16, 15, 1, 2000, 127, -1 };
s32 lbl_8018D29C[7] = { 5, 16, 15, 1, 10000, 127, -1 };
s32 lbl_8018D2B8[7] = { 5, 16, 15, 1, 14000, 127, -1 };
s32 lbl_8018D2D4[13] = { 16, 3, 2, 7000, 127, 8, 16, 12, 2, 16000, 0, 8, -1 };
s32 lbl_8018D308[13] = { 16, 3, 2, 16000, 0, 8, 16, 12, 2, 7000, 127, 8, -1 };
s32 lbl_8018D33C[17] = { 1, 48, 6, 2, 4, 100, 0, 0, 127, 6, 3, 5, 100, 0, 0, 127, -1 };
s32 lbl_8018D380[17] = { 1, 48, 2, 2, 4, 100, 0, 0, 127, 2, 3, 5, 100, 0, 0, 127, -1 };
s32 lbl_8018D3C4[7] = { 16, 48, 0, 2000, 0, 3, -1 };
s32 lbl_8018D3E0[17] = { 1, 48, 2, 4, 4, 1000, 0, 0, 127, 2, 5, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D424[17] = { 1, 48, 2, 6, 4, 1000, 0, 0, 127, 2, 7, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D468[17] = { 1, 48, 2, 8, 4, 1000, 0, 0, 127, 2, 9, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D4AC[17] = { 1, 48, 2, 10, 4, 1000, 0, 0, 127, 2, 11, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D4F0[17] = { 1, 48, 2, 12, 4, 1000, 0, 0, 127, 2, 13, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D534[17] = { 1, 48, 2, 14, 4, 1000, 0, 0, 127, 2, 15, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D578[17] = { 1, 48, 2, 16, 4, 1000, 0, 0, 127, 2, 17, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D5BC[17] = { 1, 48, 2, 18, 4, 1000, 0, 0, 127, 2, 19, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D600[17] = { 1, 48, 2, 20, 4, 1000, 0, 0, 127, 2, 21, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D644[17] = { 1, 48, 2, 22, 4, 1000, 0, 0, 127, 2, 23, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D688[17] = { 1, 48, 2, 24, 4, 1000, 0, 0, 127, 2, 25, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D6CC[17] = { 1, 48, 2, 26, 4, 1000, 0, 0, 127, 2, 27, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018D710[35] = {
    1, 15, 32, 12, 2, 0, 2, 28,
    0, 1000, 0, 0, 127, 2, 29, 1,
    1000, 0, 0, 127, 2, 30, 2, 1000,
    0, 0, 127, 2, 31, 3, 1000, 0,
    0, 127, -1,
};
s32 lbl_8018D79C[35] = {
    1, 15, 32, 3, 2, 0, 2, 28,
    0, 1000, 0, 0, 127, 2, 29, 1,
    1000, 0, 0, 127, 2, 30, 2, 1000,
    0, 0, 127, 2, 31, 3, 1000, 0,
    0, 127, -1,
};
s32 lbl_8018D828[35] = {
    1, 15, 32, 12, 2, 0, 2, 32,
    0, 1000, 0, 0, 127, 2, 33, 1,
    1000, 0, 0, 127, 2, 34, 2, 1000,
    0, 0, 127, 2, 35, 3, 1000, 0,
    0, 127, -1,
};
s32 lbl_8018D8B4[35] = {
    1, 15, 32, 3, 2, 0, 2, 32,
    0, 1000, 0, 0, 127, 2, 33, 1,
    1000, 0, 0, 127, 2, 34, 2, 1000,
    0, 0, 127, 2, 35, 3, 1000, 0,
    0, 127, -1,
};
s32 lbl_8018D940[31] = {
    1, 15, 2, 36, 0, 1000, 0, 0,
    127, 2, 37, 1, 1000, 0, 0, 127,
    2, 0, 2, 1000, 0, 0, 127, 2,
    1, 3, 1000, 0, 0, 127, -1,
};
s32 lbl_8018D9BC[31] = {
    1, 15, 2, 38, 0, 1000, 0, 0,
    127, 2, 39, 1, 1000, 0, 0, 127,
    2, 0, 2, 1000, 0, 0, 127, 2,
    1, 3, 1000, 0, 0, 127, -1,
};
s32 lbl_8018DA38[31] = {
    1, 15, 2, 40, 0, 1000, 0, 0,
    127, 2, 41, 1, 1000, 0, 0, 127,
    2, 0, 2, 1000, 0, 0, 127, 2,
    1, 3, 1000, 0, 0, 127, -1,
};
s32 lbl_8018DAB4[31] = {
    1, 15, 2, 42, 0, 1000, 0, 0,
    127, 2, 43, 1, 1000, 0, 0, 127,
    2, 0, 2, 1000, 0, 0, 127, 2,
    1, 3, 1000, 0, 0, 127, -1,
};
s32 lbl_8018DB30[17] = { 1, 48, 2, 44, 4, 1000, 0, 0, 127, 2, 45, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DB74[17] = { 1, 48, 2, 46, 4, 1000, 0, 0, 127, 2, 47, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DBB8[17] = { 1, 48, 2, 48, 4, 1000, 0, 0, 127, 2, 49, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DBFC[35] = {
    1, 15, 32, 12, 2, 0, 2, 50,
    0, 1000, 0, 0, 127, 2, 51, 1,
    1000, 0, 0, 127, 2, 52, 2, 1000,
    0, 0, 127, 2, 53, 3, 1000, 0,
    0, 127, -1,
};
s32 lbl_8018DC88[35] = {
    1, 15, 32, 3, 2, 0, 2, 50,
    0, 1000, 0, 0, 127, 2, 51, 1,
    1000, 0, 0, 127, 2, 52, 2, 1000,
    0, 0, 127, 2, 53, 3, 1000, 0,
    0, 127, -1,
};
s32 lbl_8018DD14[17] = { 1, 48, 2, 54, 4, 1000, 0, 0, 127, 2, 55, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DD58[17] = { 1, 48, 2, 56, 4, 1000, 0, 0, 127, 2, 57, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DD9C[35] = {
    1, 15, 32, 12, 2, 0, 2, 58,
    0, 1000, 0, 0, 127, 2, 59, 1,
    1000, 0, 0, 127, 2, 60, 2, 1000,
    0, 0, 127, 2, 61, 3, 1000, 0,
    0, 127, -1,
};
s32 lbl_8018DE28[35] = {
    1, 15, 32, 3, 2, 0, 2, 58,
    0, 1000, 0, 0, 127, 2, 59, 1,
    1000, 0, 0, 127, 2, 60, 2, 1000,
    0, 0, 127, 2, 61, 3, 1000, 0,
    0, 127, -1,
};
s32 lbl_8018DEB4[17] = { 1, 48, 2, 62, 4, 1000, 0, 0, 127, 2, 63, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DEF8[17] = { 1, 48, 2, 64, 4, 1000, 0, 0, 127, 2, 65, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DF3C[17] = { 1, 48, 2, 70, 4, 1000, 0, 0, 127, 2, 71, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DF80[17] = { 1, 48, 2, 72, 4, 1000, 0, 0, 127, 2, 73, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018DFC4[17] = { 1, 48, 2, 74, 4, 1000, 0, 0, 127, 2, 75, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018E008[17] = { 1, 48, 2, 76, 4, 1000, 0, 0, 127, 2, 77, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018E04C[17] = { 1, 48, 2, 78, 4, 1000, 0, 0, 127, 2, 79, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018E090[17] = { 1, 48, 2, 80, 4, 1000, 0, 0, 127, 2, 81, 5, 1000, 0, 0, 127, -1 };
s32 lbl_8018E0D4[17] = { 1, 48, 2, 82, 4, 1000, 0, 0, 127, 2, 83, 5, 1000, 0, 0, 127, -1 };
/* The sound-effect script table: one list per sound id (low bits of the event id), 0 ends the table. */
s32* lbl_8018E118[70] = {
    lbl_8018D16C, lbl_8018D380, lbl_8018D3E0, lbl_8018D424,
    lbl_8018D468, lbl_8018D4AC, lbl_8018D4F0, lbl_8018D534,
    lbl_8018D578, lbl_8018D264, lbl_8018D280, lbl_8018D168,
    lbl_8018D2D4, lbl_8018D308, lbl_8018D710, lbl_8018D79C,
    lbl_8018D828, lbl_8018D8B4, lbl_8018D940, lbl_8018D9BC,
    lbl_8018DA38, lbl_8018DAB4, lbl_8018DB30, lbl_8018D168,
    lbl_8018DB74, lbl_8018DBB8, lbl_8018DBFC, lbl_8018DC88,
    lbl_8018D168, lbl_8018D168, lbl_8018D168, lbl_8018D168,
    lbl_8018DD14, lbl_8018D168, lbl_8018DD58, lbl_8018DD9C,
    lbl_8018DE28, lbl_8018D168, lbl_8018D168, lbl_8018D168,
    lbl_8018D168, lbl_8018DEB4, lbl_8018D168, lbl_8018DEF8,
    lbl_8018D168, lbl_8018D168, lbl_8018DF3C, lbl_8018DF80,
    lbl_8018DFC4, lbl_8018E008, lbl_8018E04C, lbl_8018E090,
    lbl_8018D5BC, lbl_8018D600, lbl_8018D188, lbl_8018D1A4,
    lbl_8018D1F4, lbl_8018D210, lbl_8018D29C, lbl_8018D22C,
    lbl_8018D248, lbl_8018D33C, lbl_8018D3C4, lbl_8018E0D4,
    lbl_8018D644, lbl_8018D2B8, lbl_8018D688, lbl_8018D6CC,
    lbl_8018D1C0, 0,
};

/* .bss in address order (this unit defines them, every other unit reaches them through the names): the str.pac header, the
   pointers to the DVD read buffer and to the driver state (g_sd), the DVD read buffer (32 byte aligned for DVD reads), the
   0x32A28 byte driver state SndState and the grp.pac header. */
u8 lbl_801D15A0[0x160] __attribute__((aligned(32)));        /* str.pac header */
u8* lbl_801D1700;                                           /* g_sd_stream_buf */
SndState* lbl_801D1704;                                     /* g_sd */
u8 lbl_801D1720[0x80040] __attribute__((aligned(32)));      /* DVD read buffer (0x20 header + data, bank header at +0x40040) */
SndState lbl_80251760;
u32 lbl_802841A0[0xC0] __attribute__((aligned(32)));        /* grp.pac header (0x300 bytes) */

extern "C" {

// 0x800E2790: initialise the driver: set up the buffers, AR/ARQ/AI/AX, the ARAM layout (6 streams of 0x80000 bytes, then 8
// groups), the per-stream and per-group defaults, master volumes, the reverb and the AX frame callback
int fn_800E2790(void)
{
    long i;

    lbl_801D1700 = lbl_801D1720;
    g_sd = &lbl_80251760;
    fn_800E2494(lbl_801D1720, 0, 0x80040);
    fn_800E2494((u8*)g_sd, 0, 0x32A28);
    ARInit(0, 0);
    ARQInit();
    AIInit(0);
    AXInit();
    fn_800DEBDC(0, 0x640, 0x80000);
    fn_800DEBDC(1, 0x80640, 0x80000);
    fn_800DEBDC(2, 0x100640, 0x80000);
    fn_800DEBDC(3, 0x180640, 0x80000);
    fn_800DEBDC(4, 0x200640, 0x80000);
    fn_800DEBDC(5, 0x280640, 0x80000);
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
    fn_800E0360(0, 0x300640, 0x600000);
    fn_800E0360(1, 0x900640, 0x80000);
    fn_800E0360(2, 0x980640, 0x80000);
    fn_800E0360(3, 0xA00640, 0x80000);
    fn_800E0360(4, 0xA80640, 0x80000);
    fn_800E0360(5, 0xB00640, 0x80000);
    fn_800E0360(6, 0xB80640, 0x80000);
    fn_800E0360(7, 0xC00640, 0xC0000 - 0x2000);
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
    ARStartDMA(0, (uintptr_t)(lbl_801D1700 + 0x40040), g_sd->aram_chunk, 0x640);
    if (OSGetSoundMode() == 1) {
        g_sd->stereo = 1;
    } else {
        g_sd->stereo = 0;
    }
    AXSetMode(0);
    fn_800DB978(0, 0x30);
    fn_800DB420(0x7F);
    fn_800DB23C(0x7F);
    fn_800DB058(0x7F);
    fn_800E2CC0(0x2000);
    fn_800DC094();
    fn_800E2380();
    fn_800DC1D0(OSGetTick());
    AXRegisterCallback((void (*)())fn_800DC1E8);
    return 1;
}

// 0x800E2758: have both pack headers (grp.pac, str.pac) been read?
int fn_800E2758(void)
{
    if (g_sd->grp_header_ready == 0) {
        return 0;
    }
    return g_sd->str_header_ready != 0;
}

// 0x800E25F4: the command dispatcher: the high nibble of the command picks the kind (0x1nnn / 0x2nnn: sound-effect scripts,
// 0x8nbb / 0x9nbb: one-shot sound bb of group n, 0xFnnn: timed sequence nnn), run with interrupts off
int fn_800E25F4(int cmd)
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
            ret = fn_800DEC44(cmd, n | 0x90000);
        } else {
            ret = 0;
        }
        break;
    case 0x2000:
        n = id & 0xFFF;
        if (n <= 0x44) {
            ret = fn_800DEC44(cmd, n | 0xA0000);
        } else {
            ret = 0;
        }
        break;
    case 0x3000:
        ret = 0;
        break;
    case 0x5000:
        ret = 0;
        break;
    case 0x8000:
        n = (id >> 8) & 0xF;
        ret = fn_800E0E14(n, id & 0xFF);
        break;
    case 0x9000:
        n = (id >> 8) & 0xF;
        ret = fn_800E0F68(n, id & 0xFF);
        break;
    case 0xA000:
        ret = 0;
        break;
    case 0xF000:
        ret = fn_800E2F58(cmd);
        break;
    default:
        ret = 0;
        break;
    }
    OSRestoreInterrupts(en);
    return ret;
}
}

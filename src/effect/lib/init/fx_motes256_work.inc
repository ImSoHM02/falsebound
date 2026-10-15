/*
 * The work area of the 256-mote group (fx_motes256_init_p3), on its own so that a module whose init is defined after
 * `_unresolved` (b136) can declare the type first. Same layout as the copies in fx_motes256_init.inc / _p1.inc.
 */
#ifndef FX_MOTES256_WORK_DEFINED
#define FX_MOTES256_WORK_DEFINED
typedef struct FxMotes256Work {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0xC];
    /* 0x010 */ s32 prog[256];
    /* 0x410 */ s16 laps[256];
    /* 0x610 */ u8 pad610[0x1210 - 0x610];
    /* 0x1210 */ s32 w1210;
    /* 0x1214 */ s32 w1214;
    /* 0x1218 */ s32 w1218;
    /* 0x121C */ s32 w121c;
    /* 0x1220 */ s32 w1220;
    /* 0x1224 */ s32 w1224;
    /* 0x1228 */ s32 w1228;
    /* 0x122C */ s32 w122c;
    /* 0x1230 */ f32 f1230;
    /* 0x1234 */ f32 f1234;
    /* 0x1238 */ f32 f1238;
    /* 0x123C */ f32 f123c;
    /* 0x1240 */ f32 f1240;
    /* 0x1244 */ u8 col[4];
    /* 0x1248 */ u8 alpha[256];
} FxMotes256Work;
#endif

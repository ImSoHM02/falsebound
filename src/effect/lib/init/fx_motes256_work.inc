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
    /* 0x1210 */ s32 mode;
    /* 0x1214 */ s32 flag;
    /* 0x1218 */ s32 tick;
    /* 0x121C */ s32 w121c;
    /* 0x1220 */ s32 rate;
    /* 0x1224 */ s32 tick_step;
    /* 0x1228 */ s32 spin;
    /* 0x122C */ s32 spin_rate;
    /* 0x1230 */ f32 spiral_r;
    /* 0x1234 */ f32 glow_size;
    /* 0x1238 */ f32 glow_amp;
    /* 0x123C */ f32 rise_amp;
    /* 0x1240 */ f32 bob_amp;
    /* 0x1244 */ u8 col[4];
    /* 0x1248 */ u8 alpha[256];
} FxMotes256Work;
#endif

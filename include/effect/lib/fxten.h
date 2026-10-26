/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code.
 *
 * The work area of the z069 family's ten-part start state (src/effect/lib/init/fx_ten_init*.inc): one texture,
 * ten parts with a start progress and a speed, the effect's size constants and its colour. In a header so that a
 * module can declare its start (`static s32 fx_ten_init_p1(void*, s32, FxTenWork*);`) before `_unresolved` and
 * compile the body after it.
 */
#ifndef EFFECT_LIB_FXTEN_H
#define EFFECT_LIB_FXTEN_H

typedef struct FxTenWork {
    /* 0x00 */ GameTexBuf* tex;
    /* 0x04 */ u8 pad4[0x18];
    /* 0x1C */ s32 w1c;
    /* 0x20 */ s32 w20;
    /* 0x24 */ u8 pad24[0x30 - 0x24];
    /* 0x30 */ s32 w30;
    /* 0x34 */ u8 pad34[4];
    /* 0x38 */ s32 w38;
    /* 0x3C */ s32 w3c;
    /* 0x40 */ f32 speed[10];
    /* 0x68 */ f32 k68;
    /* 0x6C */ f32 k6c;
    /* 0x70 */ s32 w70;
    /* 0x74 */ f32 k74;
    /* 0x78 */ f32 k78;
    /* 0x7C */ u32 start[10];
    /* 0xA4 */ f32 ka4;
    /* 0xA8 */ f32 ka8;
    /* 0xAC */ s32 wac;
    /* 0xB0 */ u8 col[3];
    /* 0xB3 */ u8 alpha_lo;
    /* 0xB4 */ u8 alpha;
    /* 0xB5 */ u8 padb5[3];
    /* 0xB8 */ s32 wb8;
} FxTenWork;

#endif /* EFFECT_LIB_FXTEN_H */

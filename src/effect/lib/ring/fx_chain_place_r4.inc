/* Retargeted from fx_chain_place (same code at other offsets and constants). */
/*
 * Places the points of the chain effect: point j of chain i lies on the line from the chain's start point to the
 * end point at the fraction prog / 0x4000 (progress clamped to 0..0x4000). The two ribbon widths of a point are
 * the base width times the point's taper; once the point has reached the end (progress above 0x4000) the width
 * grows by `grow` per 0x4000 of the excess, and on odd frames it is multiplied by 1.1. The colour is the point's
 * table colour, faded to black over the last quarter of the excess (from 0x3000 on).
 */
typedef struct FxChainWork_fxchainplacer4 {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s32 step;
    /* 0x020 */ u8 pad20[0x4];
    /* 0x024 */ s32 count;
    /* 0x028 */ Vec from[8];        /* start points (b006/b013 have room for eight chains) */
    /* 0x088 */ Vec to;             /* the end point (+0x88 in these modules, read by the original) */
    /* 0x094 */ u8 pad94[0x50];
    /* 0x0E4 */ s32 prog[4][8];
    /* 0x164 */ u8 pad164[0xE4];
    /* 0x248 */ f32 width[2];
    /* 0x250 */ f32 taper[8];
    /* 0x270 */ f32 grow;
    /* 0x274 */ u8 pad274[0x9];
    /* 0x27D */ u8 col[8][3];
} FxChainWork_fxchainplacer4;

typedef struct FxChainScratch_fxchainplacer4 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ Vec pts[4][8];
    /* 0x1A0 */ u8 pad1A0[0x180];
    /* 0x320 */ f32 size[4][8][2];
    /* 0x420 */ u8 pad420[0x100];
    /* 0x520 */ u8 col[4][8][3];
} FxChainScratch_fxchainplacer4;

static void fx_chain_place_r4(void* unused, FxChainWork_fxchainplacer4* w, FxChainScratch_fxchainplacer4* s)
{
    Vec d;
    f32 k;
    s32 n;
    s32 i;
    s32 k2;
    s32 p;
    s32 u;
    s32 j;
    s32 t;
    s32 m;

    n = w->count;
    k = 16384.0f;
    for (i = 0; i < n; i++) {
        PSVECSubtract(&w->to, &w->from[i], &d);
        for (j = 0; j < 8; j++) {
            t = w->prog[i][j];
            p = t;
            u = t - 0x4000;
            if (t > 0x4000) {
                p = 0x4000;
            } else if (t <= 0) {
                p = 0;
            }
            if (u > 0x4000) {
                u = 0x4000;
            } else if (u <= 0) {
                u = 0;
            }
            s->pts[i][j].x = w->from[i].x + (d.x * (f32)p) / k;
            s->pts[i][j].y = w->from[i].y + (d.y * (f32)p) / k;
            s->pts[i][j].z = w->from[i].z + (d.z * (f32)p) / k;
            for (k2 = 0; k2 < 2; k2++) {
                if (p < 0x4000) {
                    s->size[i][j][k2] = w->width[k2] * w->taper[j];
                } else {
                    s->size[i][j][k2] = w->width[k2] * w->taper[j] * (1.0f + (w->grow * (f32)u) / 16384.0f);
                }
                if (w->step % 2 != 0) {
                    s->size[i][j][k2] = 1.1f * s->size[i][j][k2];
                }
            }
            m = 0x4000 - u;
            if (u < 0x3000) {
                s->col[i][j][0] = w->col[j][0];
                s->col[i][j][1] = w->col[j][1];
                s->col[i][j][2] = w->col[j][2];
            } else {
                s->col[i][j][0] = w->col[j][0] * m / 4096;
                s->col[i][j][1] = w->col[j][1] * m / 4096;
                s->col[i][j][2] = w->col[j][2] * m / 4096;
            }
        }
    }
}

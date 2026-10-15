/*
 * The two-row 17-point band that follows the effect's target (z030 family): the centre moves from the previous
 * centre towards the target by the progress, row 0 and row 1 have their own radius, a flag quadruples the radius.
 */
typedef struct FxBand2dWork {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec org;
    /* 0x044 */ u8 pad44[4];
    /* 0x048 */ s32 frame;
    /* 0x04C */ u8 pad4C[4];
    /* 0x050 */ Vec org2;
    /* 0x05C */ s32 size;
    /* 0x060 */ u8 pad60[4];
    /* 0x064 */ s32 prog;
    /* 0x068 */ u8 pad68[4];
    /* 0x06C */ s32 mode;
    /* 0x070 */ f32 r0;
    /* 0x074 */ f32 r1;
    /* 0x078 */ u8 pad78[0x8C - 0x78];
    /* 0x08C */ s32 off;
    /* 0x090 */ f32 amp;
} FxBand2dWork;

typedef struct FxBand2dScratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec pos;
    /* 0x018 */ f32 sin_t[2][17];
    /* 0x0A0 */ f32 cos_t[2][17];
} FxBand2dScratch;

static void fx_band2d_place(FxWaveCtl* ctl, FxBand2dWork* w, FxBand2dScratch* s)
{
    s32 off = 0;
    s32 u;
    s32 j;
    s32 k;
    s32 t;
    s32 v;
    f32 amp = 1.0f;
    f32 f;
    Vec e;
    Vec d;

    u = w->size;
    if (w->frame % 2 != 0) {
        off = w->off;
        amp = w->amp;
    }
    t = w->prog;
    if (t <= 0) {
        w->org2 = w->org;
    } else if (t > 0x4000) {
        w->org2 = w->org;
    }
    if (u <= 0) {
        u = 0;
    } else if (u > 0x4000) {
        u = 0x4000;
    }
    PSVECSubtract(&ctl->dst, &w->org2, &d);
    e.x = (d.x * (f32)t) / 16384.0f;
    e.y = (d.y * (f32)t) / 16384.0f;
    e.z = (d.z * (f32)t) / 16384.0f;
    PSVECAdd(&w->org2, &e, &s->pos);
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            f = amp * ((w->r0 * (f32)u) / 16384.0f);
        } else {
            f = amp * ((w->r1 * (f32)u) / 16384.0f);
        }
        if (w->mode == 1) {
            f *= 4.0f;
        }
        for (k = 0; k <= 16; k++) {
            v = off + (k * 0x10000) / 16;
            s->sin_t[j][k] = f * fn_800A99F4(v);
            s->cos_t[j][k] = f * fn_800A99F4(v + 0x4000);
        }
    }
}

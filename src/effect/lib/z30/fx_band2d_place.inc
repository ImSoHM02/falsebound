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
    s32 size_c;
    s32 j;
    s32 k;
    s32 progress;
    s32 angle;
    f32 amp = 1.0f;
    f32 radius;
    Vec step;
    Vec to_dst;

    size_c = w->size;
    if (w->frame % 2 != 0) {
        off = w->off;
        amp = w->amp;
    }
    progress = w->prog;
    if (progress <= 0) {
        w->org2 = w->org;
    } else if (progress > 0x4000) {
        w->org2 = w->org;
    }
    if (size_c <= 0) {
        size_c = 0;
    } else if (size_c > 0x4000) {
        size_c = 0x4000;
    }
    PSVECSubtract(&ctl->dst, &w->org2, &to_dst);
    step.x = (to_dst.x * (f32)progress) / 16384.0f;
    step.y = (to_dst.y * (f32)progress) / 16384.0f;
    step.z = (to_dst.z * (f32)progress) / 16384.0f;
    PSVECAdd(&w->org2, &step, &s->pos);
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            radius = amp * ((w->r0 * (f32)size_c) / 16384.0f);
        } else {
            radius = amp * ((w->r1 * (f32)size_c) / 16384.0f);
        }
        if (w->mode == 1) {
            radius *= 4.0f;
        }
        for (k = 0; k <= 16; k++) {
            angle = off + (k * 0x10000) / 16;
            s->sin_t[j][k] = radius * math_sin(angle);
            s->cos_t[j][k] = radius * math_sin(angle + 0x4000);
        }
    }
}

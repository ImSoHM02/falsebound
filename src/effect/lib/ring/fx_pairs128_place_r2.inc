/* Retargeted from fx_pairs128_place (same code at other offsets and constants). */
/*
 * Places the 128 spark pairs of the b001 family's burst: spark i has the progress prog[i] (a spark at 0 restarts
 * at the work area's source point); its two points are on a sphere round the start (radius k26E4 * progress /
 * 16384, the second point 0xD00 of progress behind the first) on two angle seeds that advance by fixed steps per
 * spark, the glow size is k26E8 + sin(progress) * (k26EC + k26F0 * sin(seed)) and the alpha fades over the second
 * half (halved on odd frames while k26D0 is set).
 */
typedef struct FxPairs128Work_fxpairs128placer2 {
    /* 0x000 */ u8 pad0[0x74];
    /* 0x074 */ Vec src;
    /* 0x080 */ u8 pad80[0xD0];
    /* 0x150 */ s32 frame;
    /* 0x154 */ u8 pad154[0x13FC];
    /* 0x1550 */ Vec start[128];
    /* 0x1B50 */ s32 prog[128];
    /* 0x1D50 */ u8 pad1D50[0x100];
    /* 0x1E50 */ f32 k26D0;
    /* 0x1E54 */ u8 pad1E54[0x10];
    /* 0x1E64 */ f32 k26E4;
    /* 0x1E68 */ f32 k26E8;
    /* 0x1E6C */ f32 k26EC;
    /* 0x1E70 */ f32 k26F0;
    /* 0x1E74 */ u8 pad1E74[0x3];
    /* 0x1E77 */ u8 amax;
} FxPairs128Work_fxpairs128placer2;

typedef struct FxPairs128Scratch_fxpairs128placer2 {
    /* 0x000 */ u8 pad0[0x125C];
    /* 0x125C */ Vec pts[128][2];
    /* 0x1E5C */ f32 size[128];
    /* 0x205C */ u8 alpha[128];
} FxPairs128Scratch_fxpairs128placer2;

static void fx_pairs128_place_r2(void* unused, FxPairs128Work_fxpairs128placer2* w, FxPairs128Scratch_fxpairs128placer2* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 k;
    s32 q;
    s32 qq;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 m;

    for (i = 0; i < 128; i++) {
        q = w->prog[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->start[i] = w->src;
        }
        m = w->k26F0 * fn_800A99F4(c1);
        m = w->k26EC + m;
        qq = q;
        s->size[i] = w->k26E8 + fn_800A99F4(q) * m;
        for (k = 0; k < 2; k++) {
            f = (w->k26E4 * (f32)qq) / 16384.0f;
            if (qq < 0) {
                qq = 0;
            } else if (qq > 0x4000) {
                qq = 0x4000;
            }
            g = f * fn_800A99F4(c3 + 0x4000);
            h = f * fn_800A99F4(c3);
            s->pts[i][k].x = h * fn_800A99F4(c2);
            s->pts[i][k].y = g;
            s->pts[i][k].z = h * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&w->start[i], &s->pts[i][k], &s->pts[i][k]);
            qq -= 0xD00;
        }
        if (q < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - q)) / 8192;
        }
        if (w->k26D0 != zero) {
            if (w->frame % 2 != 0) {
                s->alpha[i] = (f32)s->alpha[i] * 0.5f;
            }
        }
        c3 += 0x2358;
        c2 += 0x5358;
        c1 += 0x5853;
    }
}

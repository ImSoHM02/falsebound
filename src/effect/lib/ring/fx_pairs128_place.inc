/*
 * Places the 128 spark pairs of the b001 family's burst: spark i has the progress prog[i] (a spark at 0 restarts
 * at the work area's source point); its two points are on a sphere round the start (radius k26E4 * progress /
 * 16384, the second point 0xD00 of progress behind the first) on two angle seeds that advance by fixed steps per
 * spark, the glow size is k26E8 + sin(progress) * (k26EC + k26F0 * sin(seed)) and the alpha fades over the second
 * half (halved on odd frames while k26D0 is set).
 */
typedef struct FxPairs128Work {
    /* 0x0000 */ u8 pad0[0x4C];
    /* 0x004C */ s32 frame;
    /* 0x0050 */ u8 pad50[0x88 - 0x50];
    /* 0x0088 */ Vec src;
    /* 0x0094 */ u8 pad94[0x1DD0 - 0x94];
    /* 0x1DD0 */ Vec start[128];
    /* 0x23D0 */ s32 prog[128];
    /* 0x25D0 */ u8 pad25d0[0x26D0 - 0x25D0];
    /* 0x26D0 */ f32 k26D0;
    /* 0x26D4 */ u8 pad26d4[0x26E4 - 0x26D4];
    /* 0x26E4 */ f32 k26E4;
    /* 0x26E8 */ f32 k26E8;
    /* 0x26EC */ f32 k26EC;
    /* 0x26F0 */ f32 k26F0;
    /* 0x26F4 */ u8 pad26f4[3];
    /* 0x26F7 */ u8 amax;
} FxPairs128Work;

typedef struct FxPairs128Scratch {
    /* 0x0000 */ u8 pad0[0x1F50];
    /* 0x1F50 */ Vec pts[128][2];
    /* 0x2B50 */ f32 size[128];
    /* 0x2D50 */ u8 alpha[128];
} FxPairs128Scratch;

static void fx_pairs128_place(void* unused, FxPairs128Work* w, FxPairs128Scratch* s)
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

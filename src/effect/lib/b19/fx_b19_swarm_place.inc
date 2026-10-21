/* Retargeted from fx_swarm128b_place (same code at other offsets and constants). */
/*
 * The 128-spark swarm of fx_swarm128_place with the sparks' origins reset to a point of the work area (+0x138, the
 * attachment point FxB19Work.tip; the library body takes the scratch's +4)
 * and a per-spark flag that widens the shell radius (k3dc0 + k3dc4 * k3dc8 * sin instead of k3dc0 + k3dc4 * sin).
 */
typedef struct FxSwarm128bWork_fxb19swarmplace {
    /* 0x000 */ u8 pad0[0x24];
    /* 0x024 */ s32 frame;
    /* 0x028 */ u8 pad28[0x110];
    /* 0x138 */ Vec start;            /* FxB19Work.tip */
    /* 0x144 */ Vec org[128];
    /* 0x744 */ s32 prog[128];
    /* 0x944 */ s16 flag[128];
    /* 0xA44 */ f32 k3da8;
    /* 0xA48 */ u8 padA48[0x14];
    /* 0xA5C */ f32 k3dc0;
    /* 0xA60 */ f32 k3dc4;
    /* 0xA64 */ f32 k3dc8;
    /* 0xA68 */ f32 k3dcc;
    /* 0xA6C */ f32 k3dd0;
    /* 0xA70 */ f32 k3dd4;
    /* 0xA74 */ u8 padA74[0x3];
    /* 0xA77 */ u8 amax;
} FxSwarm128bWork_fxb19swarmplace;

typedef struct FxSwarm128bScratch_fxb19swarmplace {
    /* 0x000 */ u8 pad0[0x86C];
    /* 0x86C */ Vec pts[128];
    /* 0xE6C */ f32 size[128];
    /* 0x106C */ u8 alpha[128];
} FxSwarm128bScratch_fxb19swarmplace;

static void fx_b19_swarm_place(void* unused, FxSwarm128bWork_fxb19swarmplace* w, FxSwarm128bScratch_fxb19swarmplace* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 p;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 x;
    f32 f1;
    f32 f2;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    for (i = 0; i < 128; i++) {
        p = w->prog[i];
        if (p > 0x4000) {
            p = 0x4000;
        } else if (p <= 0) {
            p = 0;
            w->org[i] = w->start;
        }
        if (w->flag[i] != 0) {
            r = w->k3dc0 + (w->k3dc4 * w->k3dc8 * fn_800A99F4(p));
        } else {
            r = w->k3dc0 + (w->k3dc4 * fn_800A99F4(p));
        }
        y = r * fn_800A99F4(a1 + 0x4000);
        x = r * fn_800A99F4(a1);
        f2 = w->k3dd4 * fn_800A99F4(a3);
        f2 = w->k3dd0 + f2;
        f1 = fn_800A99F4(p);
        f1 = f1 * f2;
        s->size[i] = w->k3dcc + f1;
        s->pts[i].x = x * fn_800A99F4(a2);
        s->pts[i].y = y;
        s->pts[i].z = x * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&w->org[i], &s->pts[i], &s->pts[i]);
        if (p < 0x2000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - p)) / 8192;
        }
        if (w->k3da8 != zero) {
            if (w->frame % 2 != 0) {
                s->size[i] *= 1.2f;
                s->alpha[i] *= 0.7f;
            }
        }
        a3 += 0x5853;
        a1 += 0x2358;
        a2 += 0x5358;
    }
}

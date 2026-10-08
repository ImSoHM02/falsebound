/*
 * The 128-spark swarm of fx_swarm128_place with the sparks' origins reset to a point in the scratch (offset 4)
 * and a per-spark flag that widens the shell radius (k3dc0 + k3dc4 * k3dc8 * sin instead of k3dc0 + k3dc4 * sin).
 */
typedef struct FxSwarm128bWork {
    /* 0x0000 */ u8 pad0[0x40];
    /* 0x0040 */ s32 frame;
    /* 0x0044 */ u8 pad44[0x34A8 - 0x44];
    /* 0x34A8 */ Vec org[128];
    /* 0x3AA8 */ s32 prog[128];
    /* 0x3CA8 */ s16 flag[128];
    /* 0x3DA8 */ f32 k3da8;
    /* 0x3DAC */ u8 pad3dac[0x3DC0 - 0x3DAC];
    /* 0x3DC0 */ f32 k3dc0;
    /* 0x3DC4 */ f32 k3dc4;
    /* 0x3DC8 */ f32 k3dc8;
    /* 0x3DCC */ f32 k3dcc;
    /* 0x3DD0 */ f32 k3dd0;
    /* 0x3DD4 */ f32 k3dd4;
    /* 0x3DD8 */ u8 pad3dd8[3];
    /* 0x3DDB */ u8 amax;
} FxSwarm128bWork;

typedef struct FxSwarm128bScratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec start;
    /* 0x0010 */ u8 pad10[0xCE0 - 0x10];
    /* 0x0CE0 */ Vec pts[128];
    /* 0x12E0 */ f32 size[128];
    /* 0x14E0 */ u8 alpha[128];
} FxSwarm128bScratch;

static void fx_swarm128b_place(void* unused, FxSwarm128bWork* w, FxSwarm128bScratch* s)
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
            w->org[i] = s->start;
        }
        if (w->flag[i] != 0) {
            r = w->k3dc0 + (w->k3dc4 * w->k3dc8 * fn_800A99F4(p));
        } else {
            r = w->k3dc0 + (w->k3dc4 * fn_800A99F4(p));
        }
        y = r * fn_800A99F4(a1 + 0x4000);
        x = r * fn_800A99F4(a1);
        f2 = w->k3dd4;
        f1 = f2 * fn_800A99F4(a3);
        r = w->k3dd0 + f1;
        f1 = fn_800A99F4(p) * r;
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
                s->size[i] = s->size[i] * 1.2f;
                s->alpha[i] = (f32)s->alpha[i] * 0.7f;
            }
        }
        a1 += 0x2358;
        a2 += 0x5358;
        a3 += 0x5853;
    }
}

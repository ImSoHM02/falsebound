/*
 * fx_swarm128b_place for the scr80 family (fields 0x80 further on): the 128-spark swarm with the sparks' origins reset
 * to a point in the scratch (offset 4); a per-spark flag widens the shell radius (k3dc0 + k3dc4 * k3dc8 * sin instead
 * of k3dc0 + k3dc4 * sin) and doubles the base of the size wobble (2 k3dd0 instead of k3dd0).
 */
typedef struct FxScr80SwarmWork {
    /* 0x0000 */ u8 pad0[0x40];
    /* 0x0040 */ s32 frame;
    /* 0x0044 */ u8 pad44[0x3528 - 0x44];
    /* 0x3528 */ Vec org[128];
    /* 0x3B28 */ s32 prog[128];
    /* 0x3D28 */ s16 flag[128];
    /* 0x3E28 */ f32 k3da8;
    /* 0x3E2C */ u8 pad3e2c[0x3E40 - 0x3E2C];
    /* 0x3E40 */ f32 k3dc0;
    /* 0x3E44 */ f32 k3dc4;
    /* 0x3E48 */ f32 k3dc8;
    /* 0x3E4C */ f32 k3dcc;
    /* 0x3E50 */ f32 k3dd0;
    /* 0x3E54 */ f32 k3dd4;
    /* 0x3E58 */ u8 pad3e58[3];
    /* 0x3E5B */ u8 amax;
} FxScr80SwarmWork;

typedef struct FxScr80SwarmScratch {
    /* 0x0000 */ u8 pad0[4];
    /* 0x0004 */ Vec start;
    /* 0x0010 */ u8 pad10[0xCE0 - 0x10];
    /* 0x0CE0 */ Vec pts[128];
    /* 0x12E0 */ f32 size[128];
    /* 0x14E0 */ u8 alpha[128];
} FxScr80SwarmScratch;

static void fx_scr80_swarm_place(void* unused, FxScr80SwarmWork* w, FxScr80SwarmScratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 p;
    s32 a1;
    s32 a2;
    s32 a3;
    f32 r;
    f32 y;
    f32 f1;
    f32 x;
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
            f1 = w->k3dc4 * w->k3dc8 * math_sin(p);
            r = w->k3dc0 + f1;
        } else {
            f1 = w->k3dc4 * math_sin(p);
            r = w->k3dc0 + f1;
        }
        y = r * math_sin(a1 + 0x4000);
        x = r * math_sin(a1);
        if (w->flag[i] != 0) {
            f2 = w->k3dd4 * math_sin(a3);
            f2 = 2.0f * w->k3dd0 + f2;
            f1 = math_sin(p);
            f1 = f1 * f2;
            s->size[i] = w->k3dcc + f1;
        } else {
            f2 = w->k3dd4 * math_sin(a3);
            f2 = w->k3dd0 + f2;
            f1 = math_sin(p);
            f1 = f1 * f2;
            s->size[i] = w->k3dcc + f1;
        }
        s->pts[i].x = x * math_sin(a2);
        s->pts[i].y = y;
        s->pts[i].z = x * math_sin(a2 + 0x4000);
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

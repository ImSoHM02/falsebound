/*
 * Places the 32 strands of the b008 family's closing effect (9 points each): like fx_orbit64d_place, but the
 * point is a radius wobble around the strand axis (k798 * sin(1.8 * progress) around two stripe frequencies 8
 * and 23 with amplitudes 2816 and 768), its height is k68C * 1.2 * progress / 16384, and the glow size is 4.
 * The strand alpha is full until the progress reaches 0x3000, then fades over 4096.
 */
typedef struct FxStrands32Work {
    /* 0x000 */ u8 pad0[0x68C];
    /* 0x68C */ f32 k68C;
    /* 0x690 */ s32 prog[32];
    /* 0x710 */ s32 laps[32];
    /* 0x790 */ u8 pad790[4];
    /* 0x794 */ s32 rate;
    /* 0x798 */ f32 k798;
    /* 0x79C */ u8 pad79c[0x7A3 - 0x79C];
    /* 0x7A3 */ u8 amax;
} FxStrands32Work;

typedef struct FxStrands32Scratch {
    /* 0x0000 */ u8 pad0[0x4C3C];
    /* 0x4C3C */ Vec pts[32][9];
    /* 0x59BC */ f32 size[32][9];
    /* 0x5E3C */ u8 alpha[32];
} FxStrands32Scratch;

static void fx_strands32_place(void* unused, FxStrands32Work* w, FxStrands32Scratch* s)
{
    s32 i;
    s32 n;
    s32 t28;
    s32 t27;
    s32 k;
    s32 t24;
    s32 t23;
    s32 t22;
    s32 b1;
    s32 b2;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 ang;
    s32 a;
    s32 q;
    f32 f;
    f32 g;
    f32 x;
    f32 z;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        n = w->laps[i];
        q = w->prog[i];
        t24 = i * 0x5863 + n * 0x863;
        t23 = i * 0x2356 + n * 0x956;
        t22 = i * 0x5423 + n * 0x623;
        t28 = t24 % 0x10000;
        t27 = t24 + t23 % 0x3000;
        for (k = 0; k <= 8; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            f = w->k798 * math_sin((s32)(1.8f * (f32)q));
            b1 = q * 8;
            v1 = (s32)(2816.0f * math_sin(t22 + b1));
            b2 = q * 0x17;
            v2 = (s32)(768.0f * math_sin(t22 + b2));
            math_sin(t23 + (b1 + 0x4000));
            v3 = (s32)(768.0f * math_sin(t23 + (b2 + 0x4000)));
            if (i % 2 != 0) {
                v1 = -v1;
                v2 = -v2;
                v3 = -v3;
            }
            if (t28 <= 0x1000) {
                ang = t27;
            } else if (t28 > 0x7000 && t28 < 0x9000) {
                ang = t27;
            } else {
                ang = t24;
            }
            a = ang + (v1 + v2);
            math_sin(a + 0x4000);
            g = f * math_sin(a);
            a = t23 + v1;
            x = g * math_sin(v2 + a);
            z = g * math_sin(v3 + (a + 0x4000));
            s->pts[i][k].x = x;
            s->pts[i][k].y = (1.2f * w->k68C * (f32)q) / 16384.0f;
            s->pts[i][k].z = z;
            s->size[i][k] = 4.0f;
            q -= w->rate;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - w->prog[i])) / 4096;
        }
    }
}

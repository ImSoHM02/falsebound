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
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 i;
    s32 k;
    s32 n;
    s32 q;
    s32 t23;
    s32 t24;
    s32 t14;
    s32 t27;
    s32 t28;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 ang;
    s32 odd;
    f32 f;
    f32 g;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        n = w->laps[i];
        q = w->prog[i];
        odd = i % 2;
        t24 = c2 + n * 0x956;
        t14 = c3 + n * 0x863;
        t23 = c1 + n * 0x623;
        t28 = t14 % 0x10000;
        t27 = t14 + t24 % 0x3000;
        for (k = 0; k <= 8; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            f = w->k798 * fn_800A99F4((s32)(1.8f * (f32)q));
            v1 = (s32)(2816.0f * fn_800A99F4(t23 + q * 8));
            v2 = (s32)(768.0f * fn_800A99F4(t23 + q * 0x17));
            fn_800A99F4(t24 + (q * 8 + 0x4000));
            v3 = (s32)(768.0f * fn_800A99F4(t24 + (q * 0x17 + 0x4000)));
            if (odd != 0) {
                v1 = -v1;
                v2 = -v2;
                v3 = -v3;
            }
            if (t28 <= 0x1000) {
                ang = t27;
            } else if (t28 > 0x7000 && t28 < 0x9000) {
                ang = t27;
            } else {
                ang = t14;
            }
            ang = ang + (v1 + v2);
            fn_800A99F4(ang + 0x4000);
            f = f * fn_800A99F4(ang);
            g = f * fn_800A99F4(v2 + (t24 + v1));
            s->pts[i][k].x = g;
            s->pts[i][k].y = (1.2f * w->k68C * (f32)q) / 16384.0f;
            s->pts[i][k].z = f * fn_800A99F4(v3 + (t24 + v1 + 0x4000));
            s->size[i][k] = 4.0f;
            q -= w->rate;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - w->prog[i])) / 4096;
        }
        c3 += 0x5863;
        c2 += 0x2356;
        c1 += 0x5423;
    }
}

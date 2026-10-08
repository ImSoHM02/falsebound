/* Retargeted from fx_orbit64_place (same code at other offsets and constants). */
/*
 * Places the 64 orbiting streams of a funnel (7 points each): stream i has the lap count laps[i] and the
 * progress prog[i] (the points lag the progress by `rate` each); the point is on a shell whose radius and
 * height come from sines of angles built from the lap count and the progress (two stripe frequencies,
 * negated on odd streams), scaled by k2cc * progress / 16384, and is moved to the effect centre. The glow size is
 * 4 for every point; the stream alpha is full until the progress reaches 0x3000, then fades.
 */
typedef struct FxOrbit64Work_fxorbit64placer1 {
    /* 0x000 */ u8 pad0[0xEC];
    /* 0x0EC */ s32 prog[64];
    /* 0x1EC */ s32 laps[64];
    /* 0x2EC */ u8 pad2EC[0x4];
    /* 0x2F0 */ s32 rate;
    /* 0x2F4 */ f32 k2cc;
    /* 0x2F8 */ u8 pad2F8[0x7];
    /* 0x2FF */ u8 amax;
} FxOrbit64Work_fxorbit64placer1;

typedef struct FxOrbit64Scratch_fxorbit64placer1 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Vec center;
    /* 0x010 */ u8 pad10[0x1078];
    /* 0x1088 */ Vec pts[64][7];
    /* 0x2588 */ f32 size[64][7];
    /* 0x2C88 */ u8 alpha[64];
} FxOrbit64Scratch_fxorbit64placer1;

static void fx_orbit64_place_r1(void* unused, FxOrbit64Work_fxorbit64placer1* w, FxOrbit64Scratch_fxorbit64placer1* s)
{
    f32 k2cc = w->k2cc;
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 i;
    s32 k;
    s32 n;
    s32 q;
    s32 t22;
    s32 t23;
    s32 t24;
    s32 t27;
    s32 t28;
    s32 b1;
    s32 b2;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 ang;
    s32 a;
    f32 f;
    f32 g;
    Vec pt;
    Vec cam;

    fn_8009312C(&cam);
    for (i = 0; i < 64; i++) {
        n = w->laps[i];
        q = w->prog[i];
        t23 = c2 + n * 0x7956;
        t24 = c3 + n * 0x7863;
        t22 = c1 + n * 0x7623;
        t27 = t24 + t23 % 0x3000;
        t28 = t24 % 0x10000;
        for (k = 0; k <= 6; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            b1 = t22 + q * 6;
            b2 = t22 + (q << 5);
            f = (k2cc * (f32)q) / 16384.0f;
            v1 = (s32)(1792.0f * fn_800A99F4(b1));
            v2 = (s32)(336.0f * fn_800A99F4(b2));
            v3 = (s32)(1536.0f * fn_800A99F4(b1 + 0x4000));
            v4 = (s32)(336.0f * fn_800A99F4(b2 + 0x4000));
            if (i % 2 != 0) {
                v1 = -v1;
                v2 = -v2;
                v3 = -v3;
                v4 = -v4;
            }
            if (t28 <= 0x1000) {
                ang = t27;
            } else if (t28 > 0x7000 && t28 < 0x9000) {
                ang = t27;
            } else {
                ang = t24;
            }
            a = ang + (v1 + v2);
            g = f * fn_800A99F4(a + 0x4000);
            f = f * fn_800A99F4(a);
            a = t23 + (v3 + v4);
            pt.x = f * fn_800A99F4(a);
            pt.y = g;
            pt.z = f * fn_800A99F4(a + 0x4000);
            s->size[i][k] = 4.0f;
            PSVECAdd(&s->center, &pt, &s->pts[i][k]);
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

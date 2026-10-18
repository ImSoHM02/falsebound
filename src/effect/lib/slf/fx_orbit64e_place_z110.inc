/* Retargeted from fx_orbit64e_place_slf (same code at other offsets and constants). */
/*
 * The 64 orbiting streams of the Slifer effects (z163, z181; fx_orbit24_place with 5 points per stream): the points
 * stay relative to the origin (no centre added).
 */
typedef struct FxSlfOrbitWork_fxorbit64eplacez110 {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ s32 prog[32];
    /* 0x224 */ s32 laps[32];
    /* 0x2A4 */ u8 pad2A4[0x4];
    /* 0x2A8 */ s32 rate;
    /* 0x2AC */ f32 ksc;
    /* 0x2B0 */ u8 pad2B0[0x4];
    /* 0x2B4 */ u8 col[4];
} FxSlfOrbitWork_fxorbit64eplacez110;

typedef struct FxSlfOrbitScratch_fxorbit64eplacez110 {
    /* 0x000 */ u8 pad0[0x84];
    /* 0x084 */ Vec pts[32][7];
    /* 0xB04 */ f32 size[32][7];
    /* 0xE84 */ u8 alpha[32];
} FxSlfOrbitScratch_fxorbit64eplacez110;

static void fx_orbit64e_place_z110(void* unused, FxSlfOrbitWork_fxorbit64eplacez110* w, FxSlfOrbitScratch_fxorbit64eplacez110* s)
{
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

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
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
            f = (w->ksc * (f32)q) / 16384.0f;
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
            s->pts[i][k] = pt;
            q -= w->rate;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = (w->col[3] * (0x4000 - w->prog[i])) / 4096;
        }
        c3 += 0x5863;
        c2 += 0x2356;
        c1 += 0x5423;
    }
}

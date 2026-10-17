/* Retargeted from fx_orbit24_place (same code at other offsets and constants). */
/*
 * The 24 orbiting streams of fx_orbit64b_place_r5 at the layout of z299 and z257: 11 points per stream, each shifted by
 * the work area's centre (PSVECAdd), the glow size always 4 (stored before the point), the radius scale a work field.
 */
typedef struct FxOrbit24Work_fxorbit24placer1 {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec center;
    /* 0x024 */ u8 pad24[0x1A8];
    /* 0x1CC */ s32 prog[64];
    /* 0x2CC */ s32 laps[64];
    /* 0x3CC */ u8 pad3CC[0x4];
    /* 0x3D0 */ s32 rate;
    /* 0x3D4 */ f32 ksc;
    /* 0x3D8 */ u8 pad3D8[0x7];
    /* 0x3DF */ u8 amax;
} FxOrbit24Work_fxorbit24placer1;

typedef struct FxOrbit24Scratch_fxorbit24placer1 {
    /* 0x000 */ u8 pad0[0x3204];
    /* 0x3204 */ Vec pts[64][7];
    /* 0x4704 */ f32 size[64][7];
    /* 0x4E04 */ u8 alpha[64];
} FxOrbit24Scratch_fxorbit24placer1;

static void fx_orbit24_place_r1(void* unused, FxOrbit24Work_fxorbit24placer1* w, FxOrbit24Scratch_fxorbit24placer1* s)
{
    f32 sc = w->ksc;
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
            f = (sc * (f32)q) / 16384.0f;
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
            PSVECAdd(&w->center, &pt, &s->pts[i][k]);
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

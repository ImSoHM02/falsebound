/*
 * The 24 orbiting streams of fx_orbit64b_place_r5 at the layout of z299 and z257: 11 points per stream, each shifted by
 * the work area's centre (PSVECAdd), the glow size always 4 (stored before the point), the radius scale a work field.
 */
typedef struct FxOrbit24Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0x13C - 0x20];
    /* 0x13C */ s32 prog[24];
    /* 0x19C */ s32 laps[24];
    /* 0x1FC */ u8 pad1FC[4];
    /* 0x200 */ s32 rate;
    /* 0x204 */ f32 ksc;
    /* 0x208 */ u8 pad208[7];
    /* 0x20F */ u8 amax;
} FxOrbit24Work;

typedef struct FxOrbit24Scratch {
    /* 0x0000 */ u8 pad0[0x13E4];
    /* 0x13E4 */ Vec pts[24][11];
    /* 0x2044 */ f32 size[24][11];
    /* 0x2464 */ u8 alpha[24];
} FxOrbit24Scratch;

static void fx_orbit24_place(void* unused, FxOrbit24Work* w, FxOrbit24Scratch* s)
{
    f32 sc = w->ksc;
    s32 i;
    s32 k;
    s32 t24;
    s32 t23;
    s32 t22;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 b1;
    s32 b2;
    s32 v4;
    s32 q;
    s32 n;
    s32 ang;
    s32 a;
    Vec pt;
    Vec cam;
    f32 f;
    f32 g;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 24; i++) {
        n = w->laps[i];
        q = w->prog[i];
        t24 = i * 0x5863 + n * 0x7863;
        t23 = i * 0x2356 + n * 0x7956;
        t22 = i * 0x5423 + n * 0x7623;
        for (k = 0; k <= 10; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            f = (sc * (f32)q) / 16384.0f;
            b1 = t22 + q * 6;
            v1 = (s32)(1792.0f * fn_800A99F4(b1));
            b2 = t22 + (q << 5);
            v2 = (s32)(336.0f * fn_800A99F4(b2));
            v3 = (s32)(1536.0f * fn_800A99F4(b1 + 0x4000));
            v4 = (s32)(336.0f * fn_800A99F4(b2 + 0x4000));
            if (i % 2 != 0) {
                v1 = -v1;
                v2 = -v2;
                v3 = -v3;
                v4 = -v4;
            }
            if ((t24 % 0x10000) <= 0x1000) {
                ang = (t24 + t23 % 0x3000);
            } else if ((t24 % 0x10000) > 0x7000 && (t24 % 0x10000) < 0x9000) {
                ang = (t24 + t23 % 0x3000);
            } else {
                ang = t24;
            }
            a = ang + v1 + v2;
            g = f * fn_800A99F4(a + 0x4000);
            f = f * fn_800A99F4(a);
            a = t23 + v3 + v4;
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
    }
}

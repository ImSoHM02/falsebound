/*
 * The 40 orbiting streams of fx_orbit64b_place_r3 at the layout of the z270 family: no centre offset and no extra
 * vector (the seven points of a stream are the offsets themselves), 40 streams (the work area's tables sit at
 * +0x9FC and +0xA9C), the glow size is always 4.
 */
typedef struct FxOrbit64bWork_fxorbit64bplacer5 {
    /* 0x000 */ u8 pad0[0x9E0];
    /* 0x9E0 */ s32 k2218;
    /* 0x9E4 */ s32 k2224;
    /* 0x9E8 */ u8 pad9E8[0x14];
    /* 0x9FC */ s32 prog[40];
    /* 0xA9C */ s32 laps[40];
    /* 0xB3C */ u8 padB3C[4];
    /* 0xB40 */ s32 rate;
    /* 0xB44 */ f32 k2454;
    /* 0xB48 */ u8 padB48[7];
    /* 0xB4F */ u8 amax;
} FxOrbit64bWork_fxorbit64bplacer5;

typedef struct FxOrbit64bScratch_fxorbit64bplacer5 {
    /* 0x000 */ u8 pad0[0x42C];
    /* 0x42C */ Vec pts[40][7];
    /* 0x114C */ f32 size[40][7];
    /* 0x15AC */ u8 alpha[40];
} FxOrbit64bScratch_fxorbit64bplacer5;

static void fx_orbit64b_place_r5(void* unused, FxOrbit64bWork_fxorbit64bplacer5* w, FxOrbit64bScratch_fxorbit64bplacer5* s)
{
    f32 sc = (w->k2454 * (f32)w->k2218) / (f32)w->k2224;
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
    for (i = 0; i < 40; i++) {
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
            s->pts[i][k] = pt;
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

/*
 * Places the 64 orbiting streams of the b008 family's closing shell (7 points each): like fx_orbit64_place, but
 * the shell radius shrinks with the progress (k460 * (0x4000 - progress) / 16384), the two stripe frequencies are
 * 7 and 29 per step with amplitudes 1024 and 336, the points are first set to the scratch direction scaled by
 * the same factor and then to the work-area centre plus the offset, and the alpha fades over 4096.
 */
typedef struct FxOrbit64dWork {
    /* 0x000 */ u8 pad0[0x24C];
    /* 0x24C */ Vec center;
    /* 0x258 */ s32 prog[64];
    /* 0x358 */ s32 laps[64];
    /* 0x458 */ u8 pad458[4];
    /* 0x45C */ s32 rate;
    /* 0x460 */ f32 k460;
    /* 0x464 */ u8 pad464[0x46B - 0x464];
    /* 0x46B */ u8 amax;
} FxOrbit64dWork;

typedef struct FxOrbit64dScratch {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ u8 pad24[0x1C74 - 0x24];
    /* 0x1C74 */ Vec pts[64][7];
    /* 0x3174 */ f32 size[64][7];
    /* 0x3874 */ u8 alpha[64];
} FxOrbit64dScratch;

static void fx_orbit64d_place(void* unused, FxOrbit64dWork* w, FxOrbit64dScratch* s)
{
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 i;
    s32 k;
    s32 n;
    s32 q;
    s32 r;
    s32 t23;
    s32 t24;
    s32 t14;
    s32 t27;
    s32 t28;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 ang;
    s32 odd;
    f32 f;
    f32 g;
    Vec pt;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 64; i++) {
        n = w->laps[i];
        q = w->prog[i];
        odd = i % 2;
        t24 = c2 + n * 0x7956;
        t14 = c3 + n * 0x7863;
        t23 = c1 + n * 0x7623;
        t28 = t14 % 0x10000;
        t27 = t14 + t24 % 0x3000;
        for (k = 0; k <= 6; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            r = 0x4000 - q;
            f = (w->k460 * (f32)r) / 16384.0f;
            v1 = (s32)(1024.0f * fn_800A99F4(t23 + q * 7));
            v2 = (s32)(336.0f * fn_800A99F4(t23 + q * 0x1D));
            v3 = (s32)(1024.0f * fn_800A99F4(t23 + q * 7 + 0x4000));
            v4 = (s32)(336.0f * fn_800A99F4(t23 + q * 0x1D + 0x4000));
            if (odd != 0) {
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
                ang = t14;
            }
            g = f * fn_800A99F4(ang + (v1 + v2 + 0x4000));
            f = f * fn_800A99F4(ang + (v3 + v4));
            pt.x = f * fn_800A99F4(t24 + (v1 + v2));
            pt.y = g;
            pt.z = f * fn_800A99F4(t24 + (v3 + v4 + 0x4000));
            s->pts[i][k].x = (s->dir.x * (f32)r) / 16384.0f;
            s->pts[i][k].y = (s->dir.y * (f32)r) / 16384.0f;
            s->pts[i][k].z = (s->dir.z * (f32)r) / 16384.0f;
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

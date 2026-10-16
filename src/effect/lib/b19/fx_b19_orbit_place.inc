/* fx_orbit64c_place_r2 at the b019 family's offsets (b019, z010): 96 streams, no camera fetch. */
/*
 * The 96 orbiting streams of the b019 family (fx_orbit64_place's code): the shell scale is k240, the centre and the
 * direction vector sit at the start of the scratch (the points are first set to the direction scaled by the progress,
 * then overwritten by centre plus offset), the stream alpha fades over 4096.
 */
typedef struct FxB19OrbitWork {
    /* 0x000 */ u8 pad0[0xAA4];
    /* 0xAA4 */ s32 prog[96];
    /* 0xC24 */ s32 laps[96];
    /* 0xDA4 */ u8 padDA4[0x4];
    /* 0xDA8 */ s32 rate;
    /* 0xDAC */ f32 k240;
    /* 0xDB0 */ u8 padDB0[0x7];
    /* 0xDB7 */ u8 amax;
} FxB19OrbitWork;

typedef struct FxB19OrbitScratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec center;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ u8 pad24[0x10EC - 0x24];
    /* 0x10EC */ Vec pts[96][7];
    /* 0x306C */ f32 size[96][7];
    /* 0x3AEC */ u8 alpha[96];
} FxB19OrbitScratch;

static void fx_b19_orbit_place(void* unused, FxB19OrbitWork* w, FxB19OrbitScratch* s)
{
    f32 k240 = w->k240;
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

    for (i = 0; i < 96; i++) {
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
            f = (k240 * (f32)q) / 16384.0f;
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
            s->pts[i][k].x = (s->dir.x * (f32)q) / 16384.0f;
            s->pts[i][k].y = (s->dir.y * (f32)q) / 16384.0f;
            s->pts[i][k].z = (s->dir.z * (f32)q) / 16384.0f;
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

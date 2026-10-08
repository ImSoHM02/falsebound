/* Retargeted from fx_orbit64b_place (same code at other offsets and constants). */
/*
 * The 64 orbiting streams of fx_orbit64_place at the offsets of the b032 family: the shell scale is
 * k2454 * k2218 / k2224, every point is also moved by the vector k30 / k34 / k38 scaled by kfc / 16384, the
 * effect centre is at +0x18 and the stream alpha fades over 4096 like the other.
 */
typedef struct FxOrbit64bWork_fxorbit64bplacer4 {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec center;
    /* 0x024 */ u8 pad24[0x18];
    /* 0x03C */ f32 k30;
    /* 0x040 */ f32 k34;
    /* 0x044 */ f32 k38;
    /* 0x048 */ u8 pad48[0x298];
    /* 0x2E0 */ s32 kfc;
    /* 0x2E4 */ u8 pad2E4[0x2118];
    /* 0x23FC */ s32 k2218;
    /* 0x2400 */ u8 pad2400[0x8];
    /* 0x2408 */ s32 k2224;
    /* 0x240C */ u8 pad240C[0x24];
    /* 0x2430 */ s32 prog[32];
    /* 0x24B0 */ s32 laps[32];
    /* 0x2530 */ u8 pad2530[0x4];
    /* 0x2534 */ s32 rate;
    /* 0x2538 */ f32 k2454;
    /* 0x253C */ u8 pad253C[0x7];
    /* 0x2543 */ u8 amax;
} FxOrbit64bWork_fxorbit64bplacer4;

typedef struct FxOrbit64bScratch_fxorbit64bplacer4 {
    /* 0x000 */ u8 pad0[0x1BE4];
    /* 0x1BE4 */ Vec pts[32][7];
    /* 0x2664 */ u8 pad2664[0x300];
    /* 0x2964 */ f32 size[32][7];
    /* 0x2CE4 */ u8 pad2CE4[0x100];
    /* 0x2DE4 */ u8 alpha[32];
} FxOrbit64bScratch_fxorbit64bplacer4;

static void fx_orbit64b_place_r4(void* unused, FxOrbit64bWork_fxorbit64bplacer4* w, FxOrbit64bScratch_fxorbit64bplacer4* s)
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
    Vec off;

    fn_8009312C(&cam);
    off.x = (w->k30 * (f32)w->kfc) / 16384.0f;
    off.y = (w->k34 * (f32)w->kfc) / 16384.0f;
    off.z = (w->k38 * (f32)w->kfc) / 16384.0f;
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
            PSVECAdd(&pt, &off, &pt);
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

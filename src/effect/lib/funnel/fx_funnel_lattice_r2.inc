/* Retargeted from fx_funnel_lattice (same code at other offsets and constants). */
/*
 * Lattice of the funnel's shell: 5 rows of 25 points. Row r has the progress
 * prog[r], from which two radii are derived (k0 * t / 16384 and the same plus
 * k1 * t / 16384, t as stored) and a fading alpha; the tables hold radius *
 * sin and radius * cos of the angle (c << 16) / 24 (shifted by phase on odd
 * frames) for the outer and the inner radius. The five row origins are
 * set to the work area's position first.
 */
typedef struct FxFnLatticeWork_fxfunnellatticer2 {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x2C];
    /* 0x080 */ Vec pos;
    /* 0x08C */ u8 pad8C[0xEC];
    /* 0x178 */ f32 k0;
    /* 0x17C */ f32 k1;
    /* 0x180 */ u8 pad180[0x1E];
    /* 0x19E */ u8 al[5];
    /* 0x1A3 */ u8 pad1A3;
    /* 0x1A4 */ s32 phase;
    /* 0x1A8 */ s32 prog[5];
} FxFnLatticeWork_fxfunnellatticer2;

typedef struct FxFnLatticeScratch_fxfunnellatticer2 {
    /* 0x000 */ u8 pad0[0x19C0];
    /* 0x19C0 */ Vec org[5];
    /* 0x19FC */ f32 sin_tab[5][2][25];
    /* 0x1DE4 */ f32 cos_tab[5][2][25];
    /* 0x21CC */ u8 alpha[5];
} FxFnLatticeScratch_fxfunnellatticer2;

static void fx_funnel_lattice_r2(void* unused, FxFnLatticeWork_fxfunnellatticer2* w, FxFnLatticeScratch_fxfunnellatticer2* s)
{
    s32 i;
    s32 c;
    s32 base;
    s32 r;
    s32 a;
    s32 t;
    f32 sn;
    f32 cs;
    f32 rb;
    f32 ra;
    f32 r_out;
    f32 r_in;
    f32 fz = 0.0f;
    f32 fo = 1.0f;

    if (w->frame % 2 != 0) {
        base = w->phase;
    } else {
        base = 0;
    }
    for (i = 0; i < 5; i++) {
        s->org[i].x = 0.0f;
        s->org[i].y = 0.0f;
        s->org[i].z = 0.0f;
        PSVECAdd(&w->pos, &s->org[i], &s->org[i]);
    }
    for (c = 0; c <= 24; c++) {
        a = base + (c << 16) / 24;
        sn = fn_800A99F4(a);
        cs = fn_800A99F4(a + 0x4000);
        for (r = 0; r < 5; r++) {
            t = w->prog[r];
            rb = w->k1 * (f32)t / 16384.0f;
            ra = w->k0 * (f32)t / 16384.0f;
            if (t < 0x2000) {
                s->alpha[r] = w->al[r];
            } else {
                s->alpha[r] = w->al[r] * (0x2000 - (t - 0x2000)) / 8192;
            }
            r_out = ra + fz * rb;
            r_in = ra + fo * rb;
            s->sin_tab[r][0][c] = sn * r_out;
            s->cos_tab[r][0][c] = cs * r_out;
            s->sin_tab[r][1][c] = sn * r_in;
            s->cos_tab[r][1][c] = cs * r_in;
        }
    }
}

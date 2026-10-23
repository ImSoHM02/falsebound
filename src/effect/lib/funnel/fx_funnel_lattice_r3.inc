/* Retargeted from fx_funnel_lattice (same code at other offsets and constants). */
/*
 * Lattice of the funnel's shell: 5 rows of 25 points. Row r has the progress
 * prog[r], from which two radii are derived (k0 * t / 16384 and the same plus
 * k1 * t / 16384, t as stored) and a fading alpha; the tables hold radius *
 * sin and radius * cos of the angle (c << 16) / 24 (shifted by phase on odd
 * frames) for the outer and the inner radius. The five row origins are
 * set to the work area's position first.
 */
typedef struct FxFnLatticeWork_fxfunnellatticer3 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x8];
    /* 0x02C */ Vec pos;
    /* 0x038 */ u8 pad38[0x280];
    /* 0x2B8 */ f32 k0;
    /* 0x2BC */ f32 k1;
    /* 0x2C0 */ u8 pad2C0[0x30];
    /* 0x2F0 */ u8 al[5];
    /* 0x2F5 */ u8 pad2F5[0x3];
    /* 0x2F8 */ s32 phase;
    /* 0x2FC */ s32 prog[5];
} FxFnLatticeWork_fxfunnellatticer3;

typedef struct FxFnLatticeScratch_fxfunnellatticer3 {
    /* 0x000 */ u8 pad0[0x5910];
    /* 0x5910 */ Vec org[5];
    /* 0x594C */ f32 sin_tab[5][2][25];
    /* 0x5D34 */ f32 cos_tab[5][2][25];
    /* 0x611C */ u8 alpha[5];
} FxFnLatticeScratch_fxfunnellatticer3;

static void fx_funnel_lattice_r3(void* unused, FxFnLatticeWork_fxfunnellatticer3* w, FxFnLatticeScratch_fxfunnellatticer3* s)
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

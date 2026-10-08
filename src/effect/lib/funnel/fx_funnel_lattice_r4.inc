/* Retargeted from fx_funnel_lattice (same code at other offsets and constants). */
/*
 * Lattice of the funnel's shell: 5 rows of 25 points. Row r has the progress
 * prog[r], from which two radii are derived (k0 * t / 16384 and the same plus
 * k1 * t / 16384, t as stored) and a fading alpha; the tables hold radius *
 * sin and radius * cos of the angle (c << 16) / 24 (shifted by phase on odd
 * frames) for the outer and the inner radius. The five row origins are
 * set to the work area's position first.
 */
typedef struct FxFnLatticeWork_fxfunnellatticer4 {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ s32 frame;
    /* 0x048 */ u8 pad48[0x78];
    /* 0x0C0 */ Vec pos;
    /* 0x0CC */ u8 padCC[0x124];
    /* 0x1F0 */ f32 k0;
    /* 0x1F4 */ f32 k1;
    /* 0x1F8 */ u8 pad1F8[0x1E];
    /* 0x216 */ u8 al[5];
    /* 0x21B */ u8 pad21B;
    /* 0x21C */ s32 phase;
    /* 0x220 */ s32 prog[5];
} FxFnLatticeWork_fxfunnellatticer4;

typedef struct FxFnLatticeScratch_fxfunnellatticer4 {
    /* 0x000 */ u8 pad0[0xCAC];
    /* 0xCAC */ Vec org[5];
    /* 0xCE8 */ f32 sin_tab[5][2][25];
    /* 0x10D0 */ f32 cos_tab[5][2][25];
    /* 0x14B8 */ u8 alpha[5];
} FxFnLatticeScratch_fxfunnellatticer4;

static void fx_funnel_lattice_r4(void* unused, FxFnLatticeWork_fxfunnellatticer4* w, FxFnLatticeScratch_fxfunnellatticer4* s)
{
    s32 base;
    s32 i;
    s32 c;
    s32 r;
    s32 a;
    s32 t;
    f32 sn;
    f32 cs;
    f32 ra;
    f32 rb;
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
                s->alpha[r] = w->al[r] * (0x4000 - t) / 8192;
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

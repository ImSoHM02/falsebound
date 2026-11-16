/* Same code as fx_funnel_lattice, with other field offsets and constants. */
/*
 * Lattice of the funnel's shell: 5 rows of 25 points. Row r has the progress
 * prog[r], from which two radii are derived (k0 * progress / 16384 and the same plus
 * k1 * progress / 16384, progress as stored) and a fading alpha; the tables hold radius *
 * sin and radius * cos of the angle (c << 16) / 24 (shifted by phase on odd
 * frames) for the outer and the inner radius. The five row origins are
 * set to the work area's position first.
 */
typedef struct FxFunnelLatticeR4Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ s32 frame;
    /* 0x048 */ u8 pad48[0x78];
    /* 0x0C0 */ Vec pos;
    /* 0x0CC */ u8 padCC[0x124];
    /* 0x1F0 */ f32 radius;
    /* 0x1F4 */ f32 width;
    /* 0x1F8 */ u8 pad1F8[0x1E];
    /* 0x216 */ u8 al[5];
    /* 0x21B */ u8 pad21B;
    /* 0x21C */ s32 phase;
    /* 0x220 */ s32 prog[5];
} FxFunnelLatticeR4Work;

static void fx_funnel_lattice_r4(void* unused, FxFunnelLatticeR4Work* w, FxFnLatticeScratch* s)
{
    s32 i;
    s32 spoke;
    s32 base;
    s32 ring;
    s32 angle;
    s32 progress;
    f32 sin_a;
    f32 cos_a;
    f32 width;
    f32 radius;
    f32 r_out;
    f32 r_in;
    f32 frac_out = 0.0f;
    f32 frac_in = 1.0f;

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
    for (spoke = 0; spoke <= 24; spoke++) {
        angle = base + (spoke << 16) / 24;
        sin_a = math_sin(angle);
        cos_a = math_sin(angle + 0x4000);
        for (ring = 0; ring < 5; ring++) {
            progress = w->prog[ring];
            width = w->width * (f32)progress / 16384.0f;
            radius = w->radius * (f32)progress / 16384.0f;
            if (progress < 0x2000) {
                s->alpha[ring] = w->al[ring];
            } else {
                s->alpha[ring] = w->al[ring] * (0x2000 - (progress - 0x2000)) / 8192;
            }
            r_out = radius + frac_out * width;
            r_in = radius + frac_in * width;
            s->sin_tab[ring][0][spoke] = sin_a * r_out;
            s->cos_tab[ring][0][spoke] = cos_a * r_out;
            s->sin_tab[ring][1][spoke] = sin_a * r_in;
            s->cos_tab[ring][1][spoke] = cos_a * r_in;
        }
    }
}

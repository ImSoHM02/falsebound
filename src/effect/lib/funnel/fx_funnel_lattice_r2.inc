/* Same code as fx_funnel_lattice, with other field offsets and constants. */
/*
 * Lattice of the funnel's shell: 5 rows of 25 points. Row r has the progress
 * prog[r], from which two radii are derived (k0 * progress / 16384 and the same plus
 * k1 * progress / 16384, progress as stored) and a fading alpha; the tables hold radius *
 * sin and radius * cos of the angle (c << 16) / 24 (shifted by phase on odd
 * frames) for the outer and the inner radius. The five row origins are
 * set to the work area's position first.
 */
typedef struct FxFunnelLatticeR2Work {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x2C];
    /* 0x080 */ Vec pos;
    /* 0x08C */ u8 pad8C[0xEC];
    /* 0x178 */ f32 radius;
    /* 0x17C */ f32 width;
    /* 0x180 */ u8 pad180[0x1E];
    /* 0x19E */ u8 al[5];
    /* 0x1A3 */ u8 pad1A3;
    /* 0x1A4 */ s32 phase;
    /* 0x1A8 */ s32 prog[5];
} FxFunnelLatticeR2Work;

typedef struct FxFunnelLatticeR2Scratch {
    /* 0x000 */ u8 pad0[0x19C0];
    /* 0x19C0 */ Vec org[5];
    /* 0x19FC */ f32 sin_tab[5][2][25];
    /* 0x1DE4 */ f32 cos_tab[5][2][25];
    /* 0x21CC */ u8 alpha[5];
} FxFunnelLatticeR2Scratch;

static void fx_funnel_lattice_r2(void* unused, FxFunnelLatticeR2Work* w, FxFunnelLatticeR2Scratch* s)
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

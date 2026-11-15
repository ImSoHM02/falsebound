/*
 * The lattice placement of fx_funnel_lattice at the offsets of the z064 family: the five centres sit at the
 * effect position; the 25 angles of a turn give, for every helix, two radii (k0 and k0 + k1, scaled by the
 * helix progress) as x and y offsets. The alpha of a helix is full until its progress reaches 0x2000, then
 * fades.
 */
typedef struct FxLattice5Work {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ Vec pos;
    /* 0x08C */ u8 pad8c[0xD4 - 0x8C];
    /* 0x0D4 */ s32 frame;
    /* 0x0D8 */ u8 padd8[0x1C4 - 0xD8];
    /* 0x1C4 */ f32 k0;
    /* 0x1C8 */ f32 k1;
    /* 0x1CC */ u8 pad1cc[0x1EA - 0x1CC];
    /* 0x1EA */ u8 al[5];
    /* 0x1EF */ u8 pad1ef;
    /* 0x1F0 */ s32 phase;
    /* 0x1F4 */ s32 prog[5];
} FxLattice5Work;

typedef struct FxLattice5Scratch {
    /* 0x000 */ u8 pad0[0xCAC];
    /* 0xCAC */ Vec org[5];
    /* 0xCE8 */ f32 sin_tab[5][2][25];
    /* 0x10D0 */ f32 cos_tab[5][2][25];
    /* 0x14B8 */ u8 alpha[5];
} FxLattice5Scratch;

static void fx_lattice5_place(void* unused, FxLattice5Work* w, FxLattice5Scratch* s)
{
    s32 k;
    s32 turn_phase;
    s32 i;
    s32 progress;
    s32 angle;
    f32 sin_a;
    f32 cos_a;
    f32 width;
    f32 radius;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    if (w->frame % 2 != 0) {
        turn_phase = w->phase;
    } else {
        turn_phase = 0;
    }
    for (i = 0; i < 5; i++) {
        s->org[i].x = zero;
        s->org[i].y = zero;
        s->org[i].z = zero;
        PSVECAdd(&w->pos, &s->org[i], &s->org[i]);
    }
    for (k = 0; k <= 24; k++) {
        angle = turn_phase + (k * 0x10000) / 24;
        sin_a = math_sin(angle);
        cos_a = math_sin(angle + 0x4000);
        for (i = 0; i < 5; i++) {
            progress = w->prog[i];
            width = (w->k1 * (f32)progress) / 16384.0f;
            radius = (w->k0 * (f32)progress) / 16384.0f;
            if (progress < 0x2000) {
                s->alpha[i] = w->al[i];
            } else {
                s->alpha[i] = (w->al[i] * (0x2000 - (progress - 0x2000))) / 8192;
            }
            s->sin_tab[i][0][k] = sin_a * (radius + zero * width);
            s->cos_tab[i][0][k] = cos_a * (radius + zero * width);
            s->sin_tab[i][1][k] = sin_a * (radius + one * width);
            s->cos_tab[i][1][k] = cos_a * (radius + one * width);
        }
    }
}

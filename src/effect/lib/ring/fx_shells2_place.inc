/*
 * Places up to 2 shells of 64 points (like fx_sphere64_place): shell g has the progress prog[g] (negative counts as
 * 0), the radius radius_k[g] * progress / 16384 (1.05 times larger on odd frames) round its own start point, and its alpha
 * is amax * left[g] / 16384. The second shell is skipped when the shell count (live + 1 against total) says so; the angle
 * seeds carry over from the first shell to the second (one running point counter seed_idx over both shells, as in
 * fx_funnel_helix2; the radius is assigned inside the point loop).
 */
typedef struct FxShells2Work {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x60 - 0x54];
    /* 0x060 */ s32 live;
    /* 0x064 */ s32 total;
    /* 0x068 */ u8 pad68[0x8C - 0x68];
    /* 0x08C */ Vec start0;
    /* 0x098 */ Vec start1;
    /* 0x0A4 */ u8 pada4[0x128 - 0xA4];
    /* 0x128 */ s32 prog[2];
    /* 0x130 */ u8 pad130[4];
    /* 0x134 */ s32 left[2];
    /* 0x13C */ u8 pad13c[4];
    /* 0x140 */ s32 seed;
    /* 0x144 */ u8 pad144[0x150 - 0x144];
    /* 0x150 */ f32 kr[2];
    /* 0x158 */ u8 pad158[0x174 - 0x158];
    /* 0x174 */ u8 amax;           /* read as a byte by the original */
    /* 0x175 */ u8 amax_pad[3];
} FxShells2Work;

typedef struct FxShells2Scratch {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxShells2Scratch;

static void fx_shells2_place(void* unused, FxShells2Work* w, FxShells2Scratch* s)
{
    s32 seed_base = w->seed * w->frame;
    s32 progress;
    s32 turn_seed;
    s32 tilt_seed;
    s32 n = 2;
    s32 shell;
    s32 k;
    s32 seed_idx;
    f32 radius_k;
    f32 lift;
    f32 flat;
    f32 radius;

    if (w->live + 1 < w->total) {
        n = 1;
    }
    tilt_seed = seed_base + 0x2B8A3;
    turn_seed = seed_base + 0x407BC;
    seed_idx = 0;
    for (shell = 0; shell < n; shell++) {
        progress = w->prog[shell];
        if (progress < 0) {
            progress = 0;
        }
        radius_k = w->kr[shell];
        if (w->frame % 2 != 0) {
            radius_k = 1.05f * radius_k;
        }
        if (shell == 0) {
            s->org[shell] = w->start0;
        } else {
            s->org[shell] = w->start1;
        }
        for (k = 0; k < 64; k++) {
            radius = (radius_k * (f32)progress) / 16384.0f;
            lift = radius * math_sin(tilt_seed + seed_idx * 0x6385);
            flat = radius * math_sin(tilt_seed + seed_idx * 0x6385 + 0x4000);
            s->pts[shell][k].x = flat * math_sin(turn_seed + seed_idx * 0x9364);
            s->pts[shell][k].y = lift;
            s->pts[shell][k].z = flat * math_sin(turn_seed + seed_idx * 0x9364 + 0x4000);
            PSVECAdd(&s->org[shell], &s->pts[shell][k], &s->pts[shell][k]);
            seed_idx++;
        }
        s->alpha[shell] = (w->amax * w->left[shell]) / 16384;
    }
}

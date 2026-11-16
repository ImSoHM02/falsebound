/* Same code as fx_shells2_place, with other field offsets and constants. */
/*
 * Places up to 2 shells of 64 points (like fx_sphere64_place): shell g has the progress prog[g] (negative counts as
 * 0), the radius radius_k[g] * progress / 16384 (1.05 times larger on odd frames) round its own start point, and its
 * alpha is amax * left[g] / 16384. The second shell is skipped when the shell count (live + 1 against total) says so;
 * the angle seeds carry over from the first shell to the second.
 */
typedef struct FxShells2PlaceR1Work {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0xC];
    /* 0x060 */ s32 live;
    /* 0x064 */ s32 total;
    /* 0x068 */ u8 pad68[0x18];
    /* 0x080 */ Vec start0;
    /* 0x08C */ Vec start1;
    /* 0x098 */ u8 pad98[0x84];
    /* 0x11C */ s32 prog[2];
    /* 0x124 */ u8 pad124[0x4];
    /* 0x128 */ s32 left[2];
    /* 0x130 */ u8 pad130[0x4];
    /* 0x134 */ s32 seed;
    /* 0x138 */ u8 pad138[0xC];
    /* 0x144 */ f32 kr[2];
    /* 0x14C */ u8 pad14C[0x1C];
    /* 0x168 */ u8 amax;           /* read as a byte by the original */
    /* 0x169 */ u8 amax_pad[3];
} FxShells2PlaceR1Work;

typedef struct FxShells2PlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x13A4];
    /* 0x13A4 */ Vec org[2];
    /* 0x13BC */ Vec pts[2][64];
    /* 0x19BC */ u8 alpha[2];
} FxShells2PlaceR1Scratch;

static void fx_shells2_place_r1(void* unused, FxShells2PlaceR1Work* w, FxShells2PlaceR1Scratch* s)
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

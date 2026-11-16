/* Same code as fx_shells2_place, with other field offsets and constants. */
/*
 * Places up to 2 shells of 64 points (like fx_sphere64_place): shell g has the progress prog[g] (negative counts as
 * 0), the radius radius_k[g] * progress / 16384 (1.05 times larger on odd frames) round its own start point, and its alpha
 * is amax * left[g] / 16384. The second shell is skipped when the shell count (live + 1 against total) says so; the angle
 * seeds carry over from the first shell to the second.
 */
typedef struct FxShells2PlaceR3Work {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ s32 frame;
    /* 0x048 */ u8 pad48[0x54];
    /* 0x09C */ Vec start1;
    /* 0x0A8 */ u8 padA8[0x18];
    /* 0x0C0 */ Vec start0;
    /* 0x0CC */ u8 padCC[0x18];
    /* 0x0E4 */ s32 live;
    /* 0x0E8 */ s32 total;
    /* 0x0EC */ u8 padEC[0xA8];
    /* 0x194 */ s32 prog[2];
    /* 0x19C */ u8 pad19C[0x4];
    /* 0x1A0 */ s32 left[2];
    /* 0x1A8 */ u8 pad1A8[0x4];
    /* 0x1AC */ s32 seed;
    /* 0x1B0 */ u8 pad1B0[0xC];
    /* 0x1BC */ f32 kr[2];
    /* 0x1C4 */ u8 pad1C4[0x1C];
    /* 0x1E0 */ u8 amax;
} FxShells2PlaceR3Work;

typedef struct FxShells2PlaceR3Scratch {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxShells2PlaceR3Scratch;

static void fx_shells2_place_r3(void* unused, FxShells2PlaceR3Work* w, FxShells2PlaceR3Scratch* s)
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

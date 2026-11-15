/*
 * The two shells of the path funnel (z064, z154, z068; fx_shells2_place_r1 at other offsets, always both shells): shell
 * 0 is a sphere of 64 points round the near end of the funnel, shell 1 (round the far end) is flattened - its height
 * is the absolute value of the sphere's and its radius in the plane is halved.
 */
typedef struct FxShells2PlaceR2Work {
    /* 0x000 */ u8 pad0[0x5C];
    /* 0x05C */ Vec start1;
    /* 0x068 */ u8 pad68[0x80 - 0x68];
    /* 0x080 */ Vec start0;
    /* 0x08C */ u8 pad8C[0xD4 - 0x8C];
    /* 0x0D4 */ s32 frame;
    /* 0x0D8 */ u8 padD8[0x168 - 0xD8];
    /* 0x168 */ s32 prog[2];
    /* 0x170 */ u8 pad170[4];
    /* 0x174 */ s32 left[2];
    /* 0x17C */ u8 pad17C[4];
    /* 0x180 */ s32 seed;
    /* 0x184 */ u8 pad184[0xC];
    /* 0x190 */ f32 kr[2];
    /* 0x198 */ u8 pad198[0x1B4 - 0x198];
    /* 0x1B4 */ u8 amax;           /* read as a byte by the original */
    /* 0x1B5 */ u8 amax_pad[3];
} FxShells2PlaceR2Work;

typedef struct FxShells2PlaceR2Scratch {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxShells2PlaceR2Scratch;

static void fx_shells2_place_r2(void* unused, FxShells2PlaceR2Work* w, FxShells2PlaceR2Scratch* s)
{
    s32 seed_base = w->seed * w->frame;
    s32 shell;
    s32 k;
    s32 progress;
    s32 tilt_seed;
    s32 turn_seed;
    s32 seed_idx;
    f32 radius_k;
    f32 lift;
    f32 flat;
    f32 radius;

    tilt_seed = seed_base + 0x2B8A3;
    turn_seed = seed_base + 0x407BC;
    seed_idx = 0;
    for (shell = 0; shell < 2; shell++) {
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
            if (shell != 0) {
                lift = (f32)fx_fabs(radius * math_sin(tilt_seed + seed_idx * 0x6385));
                flat *= 0.5f;
            }
            s->pts[shell][k].x = flat * math_sin(turn_seed + seed_idx * 0x9364);
            s->pts[shell][k].y = lift;
            s->pts[shell][k].z = flat * math_sin(turn_seed + seed_idx * 0x9364 + 0x4000);
            PSVECAdd(&s->org[shell], &s->pts[shell][k], &s->pts[shell][k]);
            seed_idx++;
        }
        s->alpha[shell] = (w->amax * w->left[shell]) / 16384;
    }
}

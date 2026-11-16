/* Same code as fx_sphere32_place, with other field offsets and constants. */
/*
 * Places the 32 points of a shell round the start point (like fx_sphere64_place): radius `radius` * progress / 16384
 * (1.2 times larger on even frames), two angle seeds that advance by fixed steps per point; while w->mode is
 * negative the points lie on one circle instead (the second seed 0, the first the index in 32nds of a turn).
 * The shell's alpha and its two sizes (scaled by the time left) are copied for the draw.
 */
typedef struct FxSphere32PlaceR2Work {
    /* 0x000 */ u8 pad0[0xC4];
    /* 0x0C4 */ Vec start;
    /* 0x0D0 */ u8 padD0[0x74];
    /* 0x144 */ s32 frame;
    /* 0x148 */ s32 mode;
    /* 0x14C */ u8 pad14C[0x39A0];
    /* 0x3AEC */ s32 prog;
    /* 0x3AF0 */ u8 pad3AF0[0x8];
    /* 0x3AF8 */ s32 left;
    /* 0x3AFC */ s32 seed;
    /* 0x3B00 */ u8 pad3B00[0x4];
    /* 0x3B04 */ f32 size_a;
    /* 0x3B08 */ f32 size_b;
    /* 0x3B0C */ f32 radius;
    /* 0x3B10 */ u8 pad3B10[0x12];
    /* 0x3B22 */ u8 alpha;
} FxSphere32PlaceR2Work;

typedef struct FxSphere32PlaceR2Scratch {
    /* 0x000 */ u8 pad0[0x1B44];
    /* 0x1B44 */ Vec org;
    /* 0x1B50 */ Vec pts[32];
    /* 0x1CD0 */ u8 pad1CD0[0x4];
    /* 0x1CD4 */ u8 alpha;
    /* 0x1CD5 */ u8 pad1CD5[0x3];
    /* 0x1CD8 */ f32 size_a;
    /* 0x1CDC */ f32 size_b;
} FxSphere32PlaceR2Scratch;

static void fx_sphere32_place_r2(void* unused, FxSphere32PlaceR2Work* w, FxSphere32PlaceR2Scratch* s)
{
    s32 tilt_seed;
    f32 radius_k;
    int turn_seed;
    s32 i;
    s32 tilt;
    s32 turn;
    f32 lift;
    f32 flat;
    f32 radius;
    Vec pt;

    tilt_seed = w->frame;
    tilt_seed = w->seed * tilt_seed;
    turn_seed = tilt_seed;
    if (w->frame % 2 != 0) {
        radius_k = w->radius;
    } else {
        radius_k = 1.2f * w->radius;
    }
    radius = (radius_k * (f32)w->prog) / 16384.0f;
    s->org = w->start;
    for (i = 0; i < 32; i++) {
        if (w->mode < 0) {
            turn = 0;
            tilt = (i * 0x10000) / 32;
        } else {
            tilt = tilt_seed + i * 0x7682;
            turn = turn_seed + i * 0x3585;
        }
        lift = radius * math_sin(tilt);
        flat = radius * math_sin(tilt + 0x4000);
        s->pts[i].x = flat * math_sin(turn);
        s->pts[i].y = lift;
        s->pts[i].z = flat * math_sin(turn + 0x4000);
        PSVECAdd(&s->org, &s->pts[i], &s->pts[i]);
    }
    s->alpha = w->alpha;
    s->size_a = (w->size_a * (f32)w->left) / 16384.0f;
    s->size_b = (w->size_b * (f32)w->left) / 16384.0f;
}

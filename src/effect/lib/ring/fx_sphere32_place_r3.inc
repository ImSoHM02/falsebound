/* Same code as fx_sphere32_place, with other field offsets and constants. */
/*
 * Places the 32 points of a shell round the start point (like fx_sphere64_place): radius `radius` * progress / 16384
 * (1.2 times larger on even frames), two angle seeds that advance by fixed steps per point; while w->mode is
 * negative the points lie on one circle instead (the second seed 0, the first the index in 32nds of a turn).
 * The shell's alpha and its two sizes (scaled by the time left) are copied for the draw.
 */
typedef struct FxSphere32PlaceR3Work {
    /* 0x000 */ u8 pad0[0x88];
    /* 0x088 */ Vec start;
    /* 0x094 */ u8 pad94[0x74];
    /* 0x108 */ s32 frame;
    /* 0x10C */ s32 mode;
    /* 0x110 */ u8 pad110[0x2E00];
    /* 0x2F10 */ s32 prog;
    /* 0x2F14 */ u8 pad2F14[0x8];
    /* 0x2F1C */ s32 left;
    /* 0x2F20 */ s32 seed;
    /* 0x2F24 */ u8 pad2F24[0x4];
    /* 0x2F28 */ f32 size_a;
    /* 0x2F2C */ f32 size_b;
    /* 0x2F30 */ f32 radius;
    /* 0x2F34 */ u8 pad2F34[0x12];
    /* 0x2F46 */ u8 alpha;
} FxSphere32PlaceR3Work;

typedef struct FxSphere32PlaceR3Scratch {
    /* 0x000 */ u8 pad0[0x3E28];
    /* 0x3E28 */ Vec org;
    /* 0x3E34 */ Vec pts[32];
    /* 0x3FB4 */ u8 pad3FB4[0x4];
    /* 0x3FB8 */ u8 alpha;
    /* 0x3FB9 */ u8 pad3FB9[0x3];
    /* 0x3FBC */ f32 size_a;
    /* 0x3FC0 */ f32 size_b;
} FxSphere32PlaceR3Scratch;

static void fx_sphere32_place_r3(void* unused, FxSphere32PlaceR3Work* w, FxSphere32PlaceR3Scratch* s)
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

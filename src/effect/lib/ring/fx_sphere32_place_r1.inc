/* Same code as fx_sphere32_place, with other field offsets and constants. */
/*
 * Places the 32 points of a shell round the start point (like fx_sphere64_place): radius `radius` * progress / 16384
 * (1.2 times larger on even frames), two angle seeds that advance by fixed steps per point; while w->mode is
 * negative the points lie on one circle instead (the second seed 0, the first the index in 32nds of a turn).
 * The shell's alpha and its two sizes (scaled by the time left) are copied for the draw.
 */
typedef struct FxSphere32PlaceR1Work {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ Vec start;
    /* 0x03C */ u8 pad3C[0x10];
    /* 0x04C */ s32 frame;
    /* 0x050 */ s32 mode;
    /* 0x054 */ u8 pad54[0x326C];
    /* 0x32C0 */ s32 prog;
    /* 0x32C4 */ u8 pad32C4[0x8];
    /* 0x32CC */ s32 left;
    /* 0x32D0 */ s32 seed;
    /* 0x32D4 */ u8 pad32D4[0x4];
    /* 0x32D8 */ f32 size_a;
    /* 0x32DC */ f32 size_b;
    /* 0x32E0 */ f32 radius;
    /* 0x32E4 */ u8 pad32E4[0x12];
    /* 0x32F6 */ u8 alpha;
} FxSphere32PlaceR1Work;

typedef struct FxSphere32PlaceR1Scratch {
    /* 0x000 */ u8 pad0[0x12C];
    /* 0x12C */ Vec org;
    /* 0x138 */ Vec pts[32];
    /* 0x2B8 */ u8 pad2B8[0x4];
    /* 0x2BC */ u8 alpha;
    /* 0x2BD */ u8 pad2BD[0x3];
    /* 0x2C0 */ f32 size_a;
    /* 0x2C4 */ f32 size_b;
} FxSphere32PlaceR1Scratch;

static void fx_sphere32_place_r1(void* unused, FxSphere32PlaceR1Work* w, FxSphere32PlaceR1Scratch* s)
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
        if (w->mode < 10) {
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

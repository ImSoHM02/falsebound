/*
 * Places the 64 points of a shell round the start point (radius k9CC * progress / 16384, 1.05 times larger on
 * even frames) on two angle seeds that advance by fixed steps per point, and copies the shell's alpha and its two
 * sizes (scaled by the time left) for the draw. The flag says whether the progress is still running.
 */
typedef struct FxSphere64Work {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x848 - 0x24];
    /* 0x848 */ Vec start;
    /* 0x854 */ u8 pad854[0x9AC - 0x854];
    /* 0x9AC */ s32 prog;
    /* 0x9B0 */ u8 pad9b0[8];
    /* 0x9B8 */ s32 left;
    /* 0x9BC */ s32 seed;
    /* 0x9C0 */ u8 pad9c0[4];
    /* 0x9C4 */ f32 k9C4;
    /* 0x9C8 */ f32 k9C8;
    /* 0x9CC */ f32 k9CC;
    /* 0x9D0 */ u8 pad9d0[0x9E2 - 0x9D0];
    /* 0x9E2 */ u8 alpha;
} FxSphere64Work;

typedef struct FxSphere64Scratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec alt;
    /* 0x0018 */ u8 pad18[0x79D0 - 0x18];
    /* 0x79D0 */ Vec org;
    /* 0x79DC */ Vec pts[64];
    /* 0x7CDC */ s32 running;
    /* 0x7CE0 */ u8 alpha;
    /* 0x7CE1 */ u8 pad7ce1[3];
    /* 0x7CE4 */ f32 size_a;
    /* 0x7CE8 */ f32 size_b;
} FxSphere64Scratch;

static void fx_sphere64_place(void* unused, FxSphere64Work* w, FxSphere64Scratch* s)
{
    s32 seed = w->seed;
    s32 frame = w->frame;
    f32 k = 16384.0f;
    f32 kr;
    s32 q;
    s32 c1;
    s32 c2;
    s32 i;
    f32 rad;
    f32 f;
    f32 g;
    Vec pt;

    if (frame % 2 != 0) {
        kr = w->k9CC;
    } else {
        kr = 1.05f * w->k9CC;
    }
    q = w->prog;
    if (q < 0) {
        q = 0;
        s->running = 0;
    } else {
        s->running = 1;
    }
    /* The original also had a never taken alternative (the scratch's own end point at +0xC) that costs 9 words. */
    s->org = w->start;
    c1 = seed * frame + 0x2B8A3;
    c2 = (seed / 4) * frame + 0x407BC;
    rad = (kr * (f32)q) / k;
    for (i = 0; i < 64; i++) {
        f = rad * fn_800A99F4(c1);
        g = rad * fn_800A99F4(c1 + 0x4000);
        s->pts[i].x = g * fn_800A99F4(c2);
        s->pts[i].y = f;
        s->pts[i].z = g * fn_800A99F4(c2 + 0x4000);
        PSVECAdd(&s->org, &s->pts[i], &s->pts[i]);
        c1 += 0x6385;
        c2 += 0x9364;
    }
    s->alpha = w->alpha;
    s->size_a = (w->k9C4 * (f32)(0x4000 - w->left)) / k;
    s->size_b = (w->k9C8 * (f32)(0x4000 - w->left)) / k;
}

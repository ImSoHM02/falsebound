/* Retargeted from fx_sphere32_place (same code at other offsets and constants). */
/*
 * Places the 32 points of a shell round the start point (like fx_sphere64_place): radius kBAC * progress / 16384
 * (1.2 times larger on even frames), two angle seeds that advance by fixed steps per point; while w->mode is
 * negative the points lie on one circle instead (the second seed 0, the first the index in 32nds of a turn).
 * The shell's alpha and its two sizes (scaled by the time left) are copied for the draw.
 */
typedef struct FxSphere32Work_fxsphere32placer2 {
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
    /* 0x3B04 */ f32 k2BA4;
    /* 0x3B08 */ f32 k2BA8;
    /* 0x3B0C */ f32 k2BAC;
    /* 0x3B10 */ u8 pad3B10[0x12];
    /* 0x3B22 */ u8 alpha;
} FxSphere32Work_fxsphere32placer2;

typedef struct FxSphere32Scratch_fxsphere32placer2 {
    /* 0x000 */ u8 pad0[0x1B44];
    /* 0x1B44 */ Vec org;
    /* 0x1B50 */ Vec pts[32];
    /* 0x1CD0 */ u8 pad1CD0[0x4];
    /* 0x1CD4 */ u8 alpha;
    /* 0x1CD5 */ u8 pad1CD5[0x3];
    /* 0x1CD8 */ f32 size_a;
    /* 0x1CDC */ f32 size_b;
} FxSphere32Scratch_fxsphere32placer2;

static void fx_sphere32_place_r2(void* unused, FxSphere32Work_fxsphere32placer2* w, FxSphere32Scratch_fxsphere32placer2* s)
{
    s32 ca = w->seed * w->frame;
    f32 kr;
    s32 cb;
    s32 a1;
    s32 a2;
    s32 i;
    s32 ia;
    f32 rad;
    f32 f;
    f32 g;
    Vec pt;

    if (w->frame % 2 != 0) {
        kr = w->k2BAC;
    } else {
        kr = 1.2f * w->k2BAC;
    }
    cb = ca;
    ia = 0;
    s->org = w->start;
    rad = (kr * (f32)w->prog) / 16384.0f;
    for (i = 0; i < 32; i++) {
        if (w->mode < 0) {
            a2 = 0;
            a1 = ia / 32;
        } else {
            a1 = ca;
            a2 = cb;
        }
        f = rad * fn_800A99F4(a1);
        g = rad * fn_800A99F4(a1 + 0x4000);
        s->pts[i].x = g * fn_800A99F4(a2);
        s->pts[i].y = f;
        s->pts[i].z = g * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&s->org, &s->pts[i], &s->pts[i]);
        ia += 0x10000;
        ca += 0x7682;
        cb += 0x3585;
    }
    s->alpha = w->alpha;
    s->size_a = (w->k2BA4 * (f32)w->left) / 16384.0f;
    s->size_b = (w->k2BA8 * (f32)w->left) / 16384.0f;
}

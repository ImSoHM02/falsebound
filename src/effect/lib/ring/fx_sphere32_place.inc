/*
 * Places the 32 points of a shell round the start point (like fx_sphere64_place): radius kBAC * progress / 16384
 * (1.2 times larger on even frames), two angle seeds that advance by fixed steps per point; while w->mode is
 * negative the points lie on one circle instead (the second seed 0, the first the index in 32nds of a turn).
 * The shell's alpha and its two sizes (scaled by the time left) are copied for the draw.
 */
typedef struct FxSphere32Work {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ Vec start;
    /* 0x03C */ u8 pad3c[0x4C - 0x3C];
    /* 0x04C */ s32 frame;
    /* 0x050 */ s32 mode;
    /* 0x054 */ u8 pad54[0x2B8C - 0x54];
    /* 0x2B8C */ s32 prog;
    /* 0x2B90 */ u8 pad2b90[8];
    /* 0x2B98 */ s32 left;
    /* 0x2B9C */ s32 seed;
    /* 0x2BA0 */ u8 pad2ba0[4];
    /* 0x2BA4 */ f32 k2BA4;
    /* 0x2BA8 */ f32 k2BA8;
    /* 0x2BAC */ f32 k2BAC;
    /* 0x2BB0 */ u8 pad2bb0[0x2BC2 - 0x2BB0];
    /* 0x2BC2 */ u8 alpha;
} FxSphere32Work;

typedef struct FxSphere32Scratch {
    /* 0x000 */ u8 pad0[0x124];
    /* 0x124 */ Vec org;
    /* 0x130 */ Vec pts[32];
    /* 0x2B0 */ u8 pad2b0[4];
    /* 0x2B4 */ u8 alpha;
    /* 0x2B5 */ u8 pad2b5[3];
    /* 0x2B8 */ f32 size_a;
    /* 0x2BC */ f32 size_b;
} FxSphere32Scratch;

static void fx_sphere32_place(void* unused, FxSphere32Work* w, FxSphere32Scratch* s)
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

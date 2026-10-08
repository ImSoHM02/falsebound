/* Retargeted from fx_sphere32_place (same code at other offsets and constants). */
/*
 * Places the 32 points of a shell round the start point (like fx_sphere64_place): radius kBAC * progress / 16384
 * (1.2 times larger on even frames), two angle seeds that advance by fixed steps per point; while w->mode is
 * negative the points lie on one circle instead (the second seed 0, the first the index in 32nds of a turn).
 * The shell's alpha and its two sizes (scaled by the time left) are copied for the draw.
 */
typedef struct FxSphere32Work_fxsphere32placer3 {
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
    /* 0x2F28 */ f32 k2BA4;
    /* 0x2F2C */ f32 k2BA8;
    /* 0x2F30 */ f32 k2BAC;
    /* 0x2F34 */ u8 pad2F34[0x12];
    /* 0x2F46 */ u8 alpha;
} FxSphere32Work_fxsphere32placer3;

typedef struct FxSphere32Scratch_fxsphere32placer3 {
    /* 0x000 */ u8 pad0[0x3E28];
    /* 0x3E28 */ Vec org;
    /* 0x3E34 */ Vec pts[32];
    /* 0x3FB4 */ u8 pad3FB4[0x4];
    /* 0x3FB8 */ u8 alpha;
    /* 0x3FB9 */ u8 pad3FB9[0x3];
    /* 0x3FBC */ f32 size_a;
    /* 0x3FC0 */ f32 size_b;
} FxSphere32Scratch_fxsphere32placer3;

static void fx_sphere32_place_r3(void* unused, FxSphere32Work_fxsphere32placer3* w, FxSphere32Scratch_fxsphere32placer3* s)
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

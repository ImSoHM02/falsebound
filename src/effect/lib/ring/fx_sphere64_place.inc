/*
 * Places the 64 points of a shell round the start point (radius k9CC * progress / 16384, 1.05 times larger on
 * even frames) on two angle seeds that advance by fixed steps per point, and copies the shell's alpha and its two
 * sizes (scaled by the time left) for the draw. The flag says whether the progress is still running.
 * Same library body as fx_helix64b_place at other offsets: written for N shells with N = 1 (shell 0 starts at
 * the start point, the others at the scratch's own end point), seeds driven by a running point counter from 7.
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
    /* 0x79D0 */ Vec org[1];
    /* 0x79DC */ Vec pts[1][64];
    /* 0x7CDC */ s32 running;
    /* 0x7CE0 */ u8 alpha;
    /* 0x7CE1 */ u8 pad7ce1[3];
    /* 0x7CE4 */ f32 size_a;
    /* 0x7CE8 */ f32 size_b;
} FxSphere64Scratch;

static void fx_sphere64_place(void* unused, FxSphere64Work* w, FxSphere64Scratch* s)
{
    f32 kr;
    f32 f;
    f32 g;
    f32 rad;
    s32 c1;
    s32 c2;
    s32 b1;
    s32 b2;
    s32 i;
    s32 n;
    s32 sel;
    s32 q;

    c2 = w->seed / 4 * w->frame;
    c1 = w->seed * w->frame;
    n = 7;
    for (sel = 0; sel < 1; sel++) {
        if (w->frame % 2 != 0) {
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
        if (sel == 0) {
            s->org[sel] = w->start;
        } else {
            s->org[sel] = s->alt;
        }
        for (i = 0; i < 64; i++) {
            b1 = c1 + n * 0x6385;
            b2 = c2 + n * 0x9364;
            rad = (kr * (f32)q) / 16384.0f;
            f = rad * math_sin(b1);
            g = rad * math_sin(b1 + 0x4000);
            s->pts[sel][i].x = g * math_sin(b2);
            s->pts[sel][i].y = f;
            s->pts[sel][i].z = g * math_sin(b2 + 0x4000);
            PSVECAdd(&s->org[sel], &s->pts[sel][i], &s->pts[sel][i]);
            n++;
        }
        s->alpha = w->alpha;
        s->size_a = (w->k9C4 * (f32)(0x4000 - w->left)) / 16384.0f;
        s->size_b = (w->k9C8 * (f32)(0x4000 - w->left)) / 16384.0f;
    }
}

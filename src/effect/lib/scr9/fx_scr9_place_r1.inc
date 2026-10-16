/* Retargeted from fx_scr9_place (same code at other offsets and constants). */
#include <effect/lib/fxscr9.h>

/*
 * Places the screen ribbon of b009's effect: 3 columns x 33 rows of points in 640 x 480 screen units (x = -320, 0, 320;
 * y falls from 240 by 480 / 32 per row; z = -633), and for each point two jittered copies (p1, p2) that the draw uses as
 * texture look-up points: the outer columns wobble in y, the first and last rows in x, the inner points in both, by 10
 * units times a sine of a phase that runs along the rows and with the frame (the second copy is a quarter turn
 * ahead). The two layer alphas follow the fade.
 */
typedef struct FxScr9Work_fxscr9placer1 {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ s32 frame;
    /* 0x044 */ u8 pad44[0x2C8C];
    /* 0x2CD0 */ s32 spin1;
    /* 0x2CD4 */ s32 spin2;
    /* 0x2CD8 */ s32 fade;
    /* 0x2CDC */ u8 pad2CDC[0x7];
    /* 0x2CE3 */ u8 amax_a;
    /* 0x2CE4 */ u8 pad2CE4[0x3];
    /* 0x2CE7 */ u8 amax_b;
} FxScr9Work_fxscr9placer1;

typedef struct FxScr9Scratch_fxscr9placer1 {
    /* 0x000 */ u8 pad0[0x25C4];
    /* 0x25C4 */ Vec p0[3][33];
    /* 0x2A68 */ Vec p1[3][33];
    /* 0x2F0C */ Vec p2[3][33];
    /* 0x33B0 */ u8 alpha_a;
    /* 0x33B1 */ u8 alpha_b;
} FxScr9Scratch_fxscr9placer1;

static void fx_scr9_place_r1(void* unused, FxScr9Work_fxscr9placer1* w, FxScr9Scratch_fxscr9placer1* s)
{
    s32 j;
    s32 i;
    Vec a;
    Vec b;
    s32 u1;
    s32 ph1;
    s32 ph2;
    s32 u2;

    ph1 = 0x3583;
    u1 = w->spin1 * w->frame;
    u2 = w->spin2 * w->frame;
    ph2 = 0x7886;
    for (i = 0; i <= 32; i++) {
        for (j = 0; j <= 2; j++) {
            if (j == 0 || j == 2) {
                a.x = 0.0f;
                a.y = 10.0f * fn_800A99F4(u2 + ph2);
                a.z = 0.0f;
                b.x = 0.0f;
                b.y = 10.0f * fn_800A99F4(u2 + ph2 + 0x4000);
                b.z = 0.0f;
            } else if (i == 0 || i == 32) {
                a.x = 10.0f * fn_800A99F4(u1 + ph1);
                a.y = 0.0f;
                a.z = 0.0f;
                b.x = 10.0f * fn_800A99F4(u1 + ph1 + 0x4000);
                b.y = 0.0f;
                b.z = 0.0f;
            } else {
                a.x = 10.0f * fn_800A99F4(u1 + ph1);
                a.y = 10.0f * fn_800A99F4(u2 + ph2);
                a.z = 0.0f;
                b.x = 10.0f * fn_800A99F4(u1 + ph1 + 0x4000);
                b.y = 10.0f * fn_800A99F4(u2 + ph2 + 0x4000);
                b.z = 0.0f;
            }
            s->p0[j][i].x = -320.0f + (640.0f * (f32)j) / 2.0f;
            s->p0[j][i].y = 240.0f - (480.0f * (f32)i) / 32.0f;
            s->p0[j][i].z = -633.0f;
            PSVECAdd(&a, &s->p0[j][i], &s->p1[j][i]);
            PSVECAdd(&b, &s->p0[j][i], &s->p2[j][i]);
        }
        ph1 += 0x2353;
        ph2 += 0x1353;
    }
    s->alpha_a = (w->amax_a * w->fade) / 16384;
    s->alpha_b = (w->amax_b * w->fade) / 16384;
}

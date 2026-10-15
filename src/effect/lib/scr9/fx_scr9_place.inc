#include <effect/lib/fxscr9.h>

/*
 * Places the screen ribbon of b009's effect: 3 columns x 33 rows of points in 640 x 480 screen units (x = -320, 0, 320;
 * y falls from 240 by 480 / 32 per row; z = -633), and for each point two jittered copies (p1, p2) that the draw uses as
 * texture look-up points: the outer columns wobble in y, the first and last rows in x, the inner points in both, by 10
 * units times a sine of a phase that runs along the rows and with the frame (the second copy is a quarter turn
 * ahead). The two layer alphas follow the fade.
 */
static void fx_scr9_place(void* unused, FxScr9Work* w, FxScr9Scratch* s)
{
    Vec a;
    Vec b;
    s32 ph2;
    s32 t1;
    s32 ph1;
    s32 t2;
    s32 j;
    s32 i;
    s32 u2;
    s32 u1;
    s32 v1;
    s32 v2;

    ph1 = 0x3583;
    ph2 = 0x7886;
    u2 = w->spin2 * w->frame;
    u1 = w->spin1 * w->frame;
    for (i = 0; i <= 32; i++) {
        t2 = u2 + ph2;
        t1 = u1 + ph1;
        v2 = t2 + 0x4000;
        v1 = t1 + 0x4000;
        for (j = 0; j <= 2; j++) {
            if (j == 0 || j == 2) {
                a.x = 0.0f;
                a.y = 10.0f * fn_800A99F4(t2);
                a.z = 0.0f;
                b.x = 0.0f;
                b.y = 10.0f * fn_800A99F4(v2);
                b.z = 0.0f;
            } else if (i == 0 || i == 32) {
                a.x = 10.0f * fn_800A99F4(t1);
                a.y = 0.0f;
                a.z = 0.0f;
                b.x = 10.0f * fn_800A99F4(v1);
                b.y = 0.0f;
                b.z = 0.0f;
            } else {
                a.x = 10.0f * fn_800A99F4(t1);
                a.y = 10.0f * fn_800A99F4(t2);
                a.z = 0.0f;
                b.x = 10.0f * fn_800A99F4(v1);
                b.y = 10.0f * fn_800A99F4(v2);
                b.z = 0.0f;
            }
            s->p0[j][i].x = -320.0f + (640.0f * (f32)j) * 0.5f;
            s->p0[j][i].y = 240.0f - (480.0f * (f32)i) * 0.03125f;
            s->p0[j][i].z = -633.0f;
            PSVECAdd(&a, &s->p0[j][i], &s->p1[j][i]);
            PSVECAdd(&b, &s->p0[j][i], &s->p2[j][i]);
        }
        ph2 += 0x1353;
        ph1 += 0x2353;
    }
    s->alpha_a = (w->amax_a * w->fade) / 16384;
    s->alpha_b = (w->amax_b * w->fade) / 16384;
}

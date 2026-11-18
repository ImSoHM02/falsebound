#include <effect/lib/fxscreen_ribbon.h>

/*
 * Places the screen ribbon of b009's effect: 3 columns x 33 rows of points in 640 x 480 screen units (x = -320, 0, 320;
 * y falls from 240 by 480 / 32 per row; z = -633), and for each point two jittered copies (p1, p2) that the draw uses
 * as texture look-up points: the outer columns wobble in y, the first and last rows in x, the inner points in both, by
 * 10 units times a sine of a phase that runs along the rows and with the frame (the second copy is a quarter turn
 * ahead). The two layer alphas follow the fade.
 */
static void fx_scr9_place(void* unused, FxScr9Work* w, FxScr9Scratch* s)
{
    s32 j;
    s32 i;
    Vec wave_a;
    Vec wave_b;
    s32 spin_x;
    s32 phase_x;
    s32 phase_y;
    s32 spin_y;

    phase_x = 0x3583;
    spin_x = w->spin1 * w->frame;
    spin_y = w->spin2 * w->frame;
    phase_y = 0x7886;
    for (i = 0; i <= 32; i++) {
        for (j = 0; j <= 2; j++) {
            if (j == 0 || j == 2) {
                wave_a.x = 0.0f;
                wave_a.y = 10.0f * math_sin(spin_y + phase_y);
                wave_a.z = 0.0f;
                wave_b.x = 0.0f;
                wave_b.y = 10.0f * math_sin(spin_y + phase_y + 0x4000);
                wave_b.z = 0.0f;
            } else if (i == 0 || i == 32) {
                wave_a.x = 10.0f * math_sin(spin_x + phase_x);
                wave_a.y = 0.0f;
                wave_a.z = 0.0f;
                wave_b.x = 10.0f * math_sin(spin_x + phase_x + 0x4000);
                wave_b.y = 0.0f;
                wave_b.z = 0.0f;
            } else {
                wave_a.x = 10.0f * math_sin(spin_x + phase_x);
                wave_a.y = 10.0f * math_sin(spin_y + phase_y);
                wave_a.z = 0.0f;
                wave_b.x = 10.0f * math_sin(spin_x + phase_x + 0x4000);
                wave_b.y = 10.0f * math_sin(spin_y + phase_y + 0x4000);
                wave_b.z = 0.0f;
            }
            s->p0[j][i].x = -320.0f + (640.0f * (f32)j) / 2.0f;
            s->p0[j][i].y = 240.0f - (480.0f * (f32)i) / 32.0f;
            s->p0[j][i].z = -633.0f;
            PSVECAdd(&wave_a, &s->p0[j][i], &s->p1[j][i]);
            PSVECAdd(&wave_b, &s->p0[j][i], &s->p2[j][i]);
        }
        phase_x += 0x2353;
        phase_y += 0x1353;
    }
    s->alpha_a = (w->amax_a * w->fade) / 16384;
    s->alpha_b = (w->amax_b * w->fade) / 16384;
}

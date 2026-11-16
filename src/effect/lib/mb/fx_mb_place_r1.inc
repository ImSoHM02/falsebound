#include <effect/lib/fxmb2.h>

/*
 * Places the shell of b009's motes burst (see fx_mb_place): the radii are the two shell radii times
 * (1 + radius_grow * grow / 16384), the wobble is a fixed 16384 times the sine of a phase that starts at spin * frame
 * and advances 0x2453 per ring, and the alpha ramp falls from the fade (+0x60). The origin sits in the work area.
 */
static void fx_mb_place_r1(void* unused, FxMbR1Work* w, void* s)
{
    f32 poly_max;
    f32 tex_max;
    f32 poly_r;
    f32 tex_r;
    s32 k;
    u32 phase;
    s32 angle;
    s32 j;
    s32 i;
    s32 tex_angle;
    u8 shell_a;
    s32 tmpph;

    tmpph = w->spin * w->frame;
    poly_max = w->shell_ra * (1.0f + (w->radius_grow * (f32)w->grow) / 16384.0f);
    tex_max = w->shell_rb * (1.0f + (w->radius_grow * (f32)w->grow) / 16384.0f);
    for (k = 0; k < 17; k++) {
        if (k < 8) {
            w->ramp[k] = (w->shell_col[3] * w->fade) / 16384;
        } else {
            shell_a = w->shell_col[3];
            w->ramp[k] = (w->fade * (shell_a - (shell_a * (k - 8)) / 8)) / 16384;
        }
    }
    phase = tmpph;

    for (j = 0; j < 16; j++) {
        poly_r = (poly_max * (f32)(j + 1)) / 16.0f;
        tex_r = (tex_max * (f32)(j + 1)) / 16.0f;
        for (i = 0; i <= 32; i++) {
            angle = (i << 16) / 32;
            tex_angle = (s32)((f32)angle + 16384.0f * math_sin(phase));
            w->ta[j][i] = poly_r * math_sin(angle + 0x4000);
            w->tb[j][i] = poly_r * math_sin(angle);
            w->tc[j][i] = tex_r * math_sin(tex_angle + 0x4000);
            w->td[j][i] = tex_r * math_sin(tex_angle);
        }
        phase += 0x2453;
    }
}

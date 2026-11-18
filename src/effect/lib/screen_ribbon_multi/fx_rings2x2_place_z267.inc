/* Copied from fx_rings2x2b_place_n1 (z267: the group origins are the two line ends of the work area). */
#include <effect/lib/fxscreen_ribbon_multi.h>

/*
 * Two groups of 2 concentric circles of 17 points (see fx_rings2x2b_place) at z267's two line ends: the first group at
 * the source end a, the second at the target end b. The second ring of a group is ring2_scale times larger; odd frames
 * shift the phase by odd_base and scale the radius by odd_mul.
 */
static void fx_rings2x2_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    s32 i;
    s32 base = 0;
    s32 j;
    s32 k;
    s32 angle;
    f32 radius;
    f32 mul = 1.0f;

    if (w->frame % 2 != 0) {
        base = w->odd_base;
        mul = w->odd_mul;
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            w->org[i] = w->a;
        } else {
            w->org[i] = w->b;
        }
        radius = (w->ka[i] * (f32)w->kb[i]) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                radius = radius * w->ring2_scale;
                s->rad[i] = radius;
            }
            radius = radius * mul;
            for (k = 0; k <= 16; k++) {
                angle = base + (k * 0x10000) / 16;
                s->x[i][j][k] = radius * math_sin(angle);
                s->z[i][j][k] = radius * math_sin(angle + 0x4000);
            }
        }
    }
}

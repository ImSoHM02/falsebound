/* Copied from fx_rings2x2b_place_n1 (z267: the group origins are the two line ends of the work area). */
#include <effect/lib/fxz267.h>

/*
 * Two groups of 2 concentric circles of 17 points (see fx_rings2x2b_place) at z267's two line ends: the first group at
 * the source end a, the second at the target end b. The second ring of a group is k3F4 times larger; odd frames
 * shift the phase by odd_base and scale the radius by odd_mul.
 */
static void fx_rings2x2_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    s32 i;
    s32 base = 0;
    s32 j;
    s32 k;
    s32 t;
    f32 r;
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
        r = (w->ka[i] * (f32)w->kb[i]) / 16384.0f;
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                r = r * w->k3F4;
                s->rad[i] = r;
            }
            r = r * mul;
            for (k = 0; k <= 16; k++) {
                t = base + (k * 0x10000) / 16;
                s->x[i][j][k] = r * fn_800A99F4(t);
                s->z[i][j][k] = r * fn_800A99F4(t + 0x4000);
            }
        }
    }
}

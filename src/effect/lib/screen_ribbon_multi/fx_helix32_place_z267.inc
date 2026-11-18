/* Copied from fx_helix64b_place_r1 (z267: 32 points around the source end a). */
#include <effect/lib/fxscreen_ribbon_multi.h>

/*
 * The helix of z267 at the source end a: 32 points (see fx_helix64b_place), live from progress 0. The alpha and the
 * two size factors (scaled down by the helix fade) go to the scratch for fx_helix64b_draw_n1.
 */
static void fx_helix32_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    f32 amp;
    f32 lift;
    f32 flat;
    f32 radius;
    s32 turn;
    s32 tilt;
    s32 k;
    s32 progress;
    s32 spin;
    s32 tilt_seed; /* angle bases; the angles of point k are b + k * step */
    s32 turn_seed;

    spin = w->hx_spin;
    turn_seed = spin / 4 * w->frame;
    tilt_seed = spin * w->frame;
    if (w->frame % 2 != 0) {
        amp = w->hx_r;
    } else {
        amp = 1.05f * w->hx_r;
    }
    progress = w->hx_prog;
    if (progress < 0) {
        progress = 0;
        s->hx_live = 0;
    } else {
        s->hx_live = 1;
    }
    s->hx_org = w->a;
    radius = (amp * (f32)progress) / 16384.0f;
    tilt_seed += 0x2B8A3;
    turn_seed += 0x407BC;
    for (k = 0; k < 32; k++) {
        tilt = tilt_seed + k * 0x6385;
        lift = radius * math_sin(tilt);
        flat = radius * math_sin(tilt + 0x4000);
        turn = turn_seed + k * 0x9364;
        s->hx_pts[k].x = flat * math_sin(turn);
        s->hx_pts[k].y = lift;
        s->hx_pts[k].z = flat * math_sin(turn + 0x4000);
        PSVECAdd(&s->hx_org, &s->hx_pts[k], &s->hx_pts[k]);
    }
    s->hx_alpha = w->hx_ca[3];
    s->hx_ka = (w->hx_k110 * (f32)(0x4000 - w->hx_fade)) / 16384.0f;
    s->hx_kb = (w->hx_k114 * (f32)(0x4000 - w->hx_fade)) / 16384.0f;
}

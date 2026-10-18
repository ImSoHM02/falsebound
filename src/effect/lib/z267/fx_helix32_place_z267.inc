/* Copied from fx_helix64b_place_r1 (z267: 32 points around the source end a). */
#include <effect/lib/fxz267.h>

/*
 * The helix of z267 at the source end a: 32 points (see fx_helix64b_place), live from progress 0; the alpha and the
 * two size factors (scaled down by the helix fade) go to the scratch for fx_helix64b_draw_n1.
 */
static void fx_helix32_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    f32 amp;
    f32 sb;
    f32 sa;
    f32 f;
    s32 a2;
    s32 a1;
    s32 k;
    s32 p;
    s32 spin;
    s32 b1; /* angle bases; the angles of point k are b + k * step */
    s32 b2;

    spin = w->hx_spin;
    b2 = spin / 4 * w->frame;
    b1 = spin * w->frame;
    if (w->frame % 2 != 0) {
        amp = w->hx_r;
    } else {
        amp = 1.05f * w->hx_r;
    }
    p = w->hx_prog;
    if (p < 0) {
        p = 0;
        s->hx_live = 0;
    } else {
        s->hx_live = 1;
    }
    s->hx_org = w->a;
    f = (amp * (f32)p) / 16384.0f;
    b1 += 0x2B8A3;
    b2 += 0x407BC;
    for (k = 0; k < 32; k++) {
        a1 = b1 + k * 0x6385;
        sb = f * fn_800A99F4(a1);
        sa = f * fn_800A99F4(a1 + 0x4000);
        a2 = b2 + k * 0x9364;
        s->hx_pts[k].x = sa * fn_800A99F4(a2);
        s->hx_pts[k].y = sb;
        s->hx_pts[k].z = sa * fn_800A99F4(a2 + 0x4000);
        PSVECAdd(&s->hx_org, &s->hx_pts[k], &s->hx_pts[k]);
    }
    s->hx_alpha = w->hx_ca[3];
    s->hx_ka = (w->hx_k110 * (f32)(0x4000 - w->hx_fade)) / 16384.0f;
    s->hx_kb = (w->hx_k114 * (f32)(0x4000 - w->hx_fade)) / 16384.0f;
}

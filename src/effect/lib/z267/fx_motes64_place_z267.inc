/* Copied from fx_motes128d_place_r1 (z267: 64 sparks, positions kept relative to their origin). */
#include <effect/lib/fxz267.h>

/*
 * Places z267's 64 sparks: like fx_motes128d_place, but a spark that restarts takes the target end b as its origin and
 * the points stay relative to it (the draw moves them with each target's matrix). The glow size has a base
 * (f2d9c + sin(progress) * (f2da0 + f2da4 * sin(seed))); odd frames enlarge the sparks while f2d84 is set.
 */
static void fx_motes64_place_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    f32 zero = 0.0f;
    s32 i;
    s32 q;
    s32 c3 = 0x5863;
    s32 c2 = 0x2356;
    s32 c1 = 0x5423;
    f32 f;
    f32 g;
    f32 h;
    f32 m;

    for (i = 0; i < 64; i++) {
        q = w->prog64[i];
        if (q > 0x4000) {
            q = 0x4000;
        } else if (q <= 0) {
            q = 0;
            w->pos64[i] = w->b;
        }
        f = w->f2d98 * fn_800A99F4(q);
        g = f * fn_800A99F4(c3 + 0x4000);
        h = f * fn_800A99F4(c3);
        m = w->f2da4 * fn_800A99F4(c1);
        m = w->f2da0 + m;
        f = fn_800A99F4(q);
        f = f * m;
        s->size64[i] = w->f2d9c + f;
        s->pts64[i].x = h * fn_800A99F4(c2);
        s->pts64[i].y = g;
        s->pts64[i].z = h * fn_800A99F4(c2 + 0x4000);
        if (q < 0x2000) {
            s->alpha64[i] = w->c2da8[3];
        } else {
            s->alpha64[i] = (w->c2da8[3] * (0x4000 - q)) / 8192;
        }
        if (w->f2d84 != zero) {
            if (w->frame % 2 != 0) {
                s->size64[i] *= 1.4f;
            }
        }
        c1 += 0x5853;
        c3 += 0x2358;
        c2 += 0x5358;
    }
}

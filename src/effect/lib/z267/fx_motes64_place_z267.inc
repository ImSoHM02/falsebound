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
    s32 progress;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 tmp;
    f32 lift;
    f32 flat;
    f32 m;

    for (i = 0; i < 64; i++) {
        progress = w->prog64[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->pos64[i] = w->b;
        }
        tmp = w->f2d98 * math_sin(progress);
        lift = tmp * math_sin(tilt_seed + 0x4000);
        flat = tmp * math_sin(tilt_seed);
        m = w->f2da4 * math_sin(size_seed);
        m = w->f2da0 + m;
        tmp = math_sin(progress);
        tmp = tmp * m;
        s->size64[i] = w->f2d9c + tmp;
        s->pts64[i].x = flat * math_sin(turn_seed);
        s->pts64[i].y = lift;
        s->pts64[i].z = flat * math_sin(turn_seed + 0x4000);
        if (progress < 0x2000) {
            s->alpha64[i] = w->c2da8[3];
        } else {
            s->alpha64[i] = (w->c2da8[3] * (0x4000 - progress)) / 8192;
        }
        if (w->f2d84 != zero) {
            if (w->frame % 2 != 0) {
                s->size64[i] *= 1.4f;
            }
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}

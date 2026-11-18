/* Copied from fx_motes128d_place_r1 (z267: 64 sparks, positions kept relative to their origin). */
#include <effect/lib/fxscreen_ribbon_multi.h>

/*
 * Places z267's 64 sparks: like fx_motes128d_place, but a spark that restarts takes the target end b as its origin and
 * the points stay relative to it (the draw moves them with each target's matrix). The glow size has a base
 * (size_base + sin(progress) * (size_swing + size_wobble * sin(seed))); odd frames enlarge the sparks while flicker is
 * set.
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
        tmp = w->radius * math_sin(progress);
        lift = tmp * math_sin(tilt_seed + 0x4000);
        flat = tmp * math_sin(tilt_seed);
        m = w->size_wobble * math_sin(size_seed);
        m = w->size_swing + m;
        tmp = math_sin(progress);
        tmp = tmp * m;
        s->size64[i] = w->size_base + tmp;
        s->pts64[i].x = flat * math_sin(turn_seed);
        s->pts64[i].y = lift;
        s->pts64[i].z = flat * math_sin(turn_seed + 0x4000);
        if (progress < 0x2000) {
            s->alpha64[i] = w->col64[3];
        } else {
            s->alpha64[i] = (w->col64[3] * (0x4000 - progress)) / 8192;
        }
        if (w->flicker != zero) {
            if (w->frame % 2 != 0) {
                s->size64[i] *= 1.4f;
            }
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}

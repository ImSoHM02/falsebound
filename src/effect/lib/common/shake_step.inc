/*
 * The per-frame camera shake of an effect (a `static inline` helper of the original, inlined into _unresolved):
 * every other frame it moves the saved camera eye and interest point up or down by `amp` (shrunk by `factor`
 * every second frame), and puts the saved pose back on the last frame. Modules whose _unresolved has the shake
 * written out (b111) keep the shifted point in a function-scope local; in the modules that include this file the
 * point is the helper's local, allocated when the helper is inlined (below the light helper's locals in the frame).
 */
static inline void fx_cam_shake_step(FxCamShake* s)
{
    Vec shifted;
    f32 shift;
    s32 tick;

    if (s->life == 0) {
        tick = 0;
    } else if (s->delay != 0) {
        s->delay--;
        tick = 0;
    } else {
        s->life--;
        tick = 1;
    }
    if (tick != 0) {
        if (s->life == 0) {
            cam_set_eye(-1, &s->eye);
            cam_set_interest(-1, &s->interest);
        } else {
            if (((s->life_max - s->life) & 1) != 0) {
                if (s->factor != 0.0f) {
                    s->amp = s->amp * s->factor;
                }
                shift = -s->amp;
            } else {
                shift = s->amp;
            }
            shifted = s->eye;
            shifted.y += shift;
            cam_set_eye(-1, &shifted);
            shifted = s->interest;
            shifted.y += shift;
            cam_set_interest(-1, &shifted);
        }
    }
}

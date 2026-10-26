/*
 * fx_flare_step (fx_flare_step.inc) for the one-flare-set work (FxFlareWorkC) drawn by fx_flare_draw_n1: the same
 * frame of the flare part, line for line. An inline helper in the original, as fx_flare_step: its clamped fade is a
 * temporary of the inlined helper, numbered above the loop's pointer induction variables, so the fade and the dead
 * loop counter share the lowest register (z257 `_unresolved`, lane SL89).
 */
#ifndef FX_FLARE_STEP_N1_INC
#define FX_FLARE_STEP_N1_INC
static inline void fx_flare_step_n1(void* arg, FxFlareWorkC* fl, FxFlareScratch* sc, s32 a)
{
    s32 k;
    s32 p;

    fl->mask = a;
    gfx_get_ot();
    sc->pos = ((FxOrb64Ctl*)arg)->src;
    k = fl->fade;
    if (k < 0) {
        k = 0;
    } else if (k > 0x4000) {
        k = 0x4000;
    }
    fl->alpha = (fl->alpha_max * k) / 16384;
    for (k = 0; k < 10; k++) {
        p = fl->prog[k];
        if (p < 0) {
            p = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        if (p < 0x3000) {
            sc->alpha[k] = fl->alpha;
        } else {
            sc->alpha[k] = (fl->alpha * (0x4000 - p)) / 4096;
        }
    }
    fx_flare_draw_n1(arg, fl, sc);
    fl->phase = fl->phase + fl->phase_rate;
    if (fl->stage < 0xFFFF) {
        fl->fade = fl->fade + fl->fade_rate;
        if (fl->fade >= 0x4000) {
            fl->fade = 0x4000;
        }
    } else {
        fl->fade = fl->fade - fl->fade_rate;
        if (fl->fade <= 0) {
            fl->fade = 0;
            fl->stage = 0x10000;
        }
    }
    fl->frame = fl->frame + 1;
}
#endif

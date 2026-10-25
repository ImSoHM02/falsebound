/*
 * One frame of the flare part (FxFlareWork) behind a funnel or vortex effect: pops the first target's attachment mask,
 * sets the scratch position to the source point, the alpha at the current fade and each quad's alpha (dimmed over the
 * last quarter of its progress), draws the ten flares, and advances the wobble phase and the fade (in, or out once the
 * stage is 0xFFFF; 0x10000 when it reaches 0). An inline helper in the original: its counter and the clamped values
 * are numbered as the inlined helper's temporaries, above the loop's pointer induction variables, which locals of the
 * effect function do not give (lane L4).
 */
#ifndef FX_FLARE_STEP_INC
#define FX_FLARE_STEP_INC
static inline void fx_flare_step(FxWaveCtl* ctl, FxFlareWork* fl, FxFlareScratch* sc, s32 a)
{
    s32 k;
    s32 p;

    fl->mask = a;
    fn_800A1998();
    sc->pos = ctl->src;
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
    fx_flare_draw((FxWaveHost230*)ctl, fl, sc);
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

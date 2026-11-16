/*
 * One frame of the flare part (FxFlareWork) behind a funnel or vortex effect: pops the first target's attachment mask,
 * sets the scratch position to the source point, the alpha at the current fade and each quad's alpha (dimmed over the
 * last quarter of its progress), draws the ten flares, and advances the wobble phase and the fade (in, or out once the
 * stage is 0xFFFF; 0x10000 when it reaches 0). An inline helper in the original.
 */
#ifndef FX_FLARE_STEP_INC
#define FX_FLARE_STEP_INC
static inline void fx_flare_step(FxWaveCtl* ctl, FxFlareWork* fl, FxFlareScratch* sc, s32 a)
{
    s32 k;
    s32 progress;

    fl->mask = a;
    gfx_get_ot();
    sc->pos = ctl->src;
    k = fl->fade;
    if (k < 0) {
        k = 0;
    } else if (k > 0x4000) {
        k = 0x4000;
    }
    fl->alpha = (fl->alpha_max * k) / 16384;
    for (k = 0; k < 10; k++) {
        progress = fl->prog[k];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (progress < 0x3000) {
            sc->alpha[k] = fl->alpha;
        } else {
            sc->alpha[k] = (fl->alpha * (0x4000 - progress)) / 4096;
        }
    }
    fx_flare_draw((FxWaveHost230*)ctl, fl, sc);
    fl->phase = fl->phase + fl->phase_rate;
    if (fl->stage < FX_STAGE_END) {
        fl->fade = fl->fade + fl->fade_rate;
        if (fl->fade >= 0x4000) {
            fl->fade = 0x4000;
        }
    } else {
        fl->fade = fl->fade - fl->fade_rate;
        if (fl->fade <= 0) {
            fl->fade = 0;
            fl->stage = FX_STAGE_DONE;
        }
    }
    fl->frame = fl->frame + 1;
}
#endif

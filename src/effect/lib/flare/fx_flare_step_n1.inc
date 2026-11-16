/*
 * fx_flare_step (fx_flare_step.inc) for the one-flare-set work (FxFlareWorkC) drawn by fx_flare_draw_n1: the same
 * frame of the flare part, line for line. An inline helper in the original, as fx_flare_step (z257 `_unresolved`).
 */
#ifndef FX_FLARE_STEP_N1_INC
#define FX_FLARE_STEP_N1_INC
static inline void fx_flare_step_n1(void* arg, FxFlareWorkC* fl, FxFlareScratch* sc, s32 a)
{
    s32 k;
    s32 progress;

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
    fx_flare_draw_n1(arg, fl, sc);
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

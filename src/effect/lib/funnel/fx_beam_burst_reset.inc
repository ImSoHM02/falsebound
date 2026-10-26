#ifndef FX_BEAM_BURST_RESET_INC
#define FX_BEAM_BURST_RESET_INC
/*
 * Resets the beam's burst phase (k7a4, k7ac and the phase flag k7b0 to 0) and sets the burst size: the base size
 * f7b8, or the base size times the effect size when the phase is on. Inlined: the zero is a frontend temp, so the
 * compare reuses the zero register of the store loop before it (the same helper shape as fx_slf271_burst_reset).
 */
static inline void fx_beam_burst_reset(FxBeamTop* w)
{
    s32 zero = 0;

    w->k7a4 = zero;
    w->k7ac = zero;
    w->k7b0 = zero;
    if (zero == 0) {
        w->f7c4 = w->f7b8;
    } else {
        w->f7c4 = w->f7b8 * w->size;
    }
}
#endif

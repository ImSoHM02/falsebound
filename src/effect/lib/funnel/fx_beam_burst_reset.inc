#ifndef FX_BEAM_BURST_RESET_INC
#define FX_BEAM_BURST_RESET_INC
/*
 * Resets the beam's burst phase (burst_prog, burst_full and the fade progress burst_fade to 0) and sets the burst size:
 * the base size burst_base_size, or the base size times the effect size when the phase is on (the same helper shape as
 * fx_slf271_burst_reset).
 */
static inline void fx_beam_burst_reset(FxBeamTop* w)
{
    s32 zero = 0;

    w->burst_prog = zero;
    w->burst_full = zero;
    w->burst_fade = zero;
    if (zero == 0) {
        w->burst_size = w->burst_base_size;
    } else {
        w->burst_size = w->burst_base_size * w->size;
    }
}
#endif

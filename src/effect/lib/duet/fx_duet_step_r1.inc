/* b126's duet step: duet_step.inc with the spark-pair draw fx_pairs128_draw_r7. */
static void fx_pairs128_draw_r7(FxWaveHost230* host, struct FxPairs128DrawWork_fxpairs128drawr7* w,
    struct FxPairs128DrawScratch_fxpairs128drawr7* s);

#define DUET_STEP fx_duet_step_r1
#define DUET_PAIRS_DRAW fx_pairs128_draw_r7
#include "effect/lib/duet/duet_step.inc"
#undef DUET_STEP
#undef DUET_PAIRS_DRAW

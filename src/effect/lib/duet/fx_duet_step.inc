/* b124's and b115's duet step: duet_step.inc with the spark-pair draw fx_pairs128_draw_r4. */
static void fx_pairs128_draw_r4(FxWaveHost230* host, struct FxPairs128DrawWork_fxpairs128drawr4* w,
    struct FxPairs128DrawScratch_fxpairs128drawr4* s);

#define DUET_STEP fx_duet_step
#define DUET_PAIRS_DRAW fx_pairs128_draw_r4
#include "effect/lib/duet/duet_step.inc"
#undef DUET_STEP
#undef DUET_PAIRS_DRAW

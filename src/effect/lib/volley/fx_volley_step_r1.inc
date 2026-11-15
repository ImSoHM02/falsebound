/* b123's volley step: volley_step.inc with its spark-pair draw fx_pairs128_draw_r5. */
struct FxPairs128DrawR5Work;
struct FxPairs128DrawR5Scratch;
static void fx_pairs128_draw_r5(FxWaveHost230* host, struct FxPairs128DrawR5Work* w,
    struct FxPairs128DrawR5Scratch* s);

#define VLY_STEP fx_volley_step_r1
#define VLY_PAIRS_DRAW fx_pairs128_draw_r5
#include "effect/lib/volley/volley_step.inc"
#undef VLY_STEP
#undef VLY_PAIRS_DRAW

/* b128's volley step: volley_step.inc with its spark-pair draw fx_pairs128_draw_r8. */
struct FxPairs128DrawR8Work;
struct FxPairs128DrawR8Scratch;
static void fx_pairs128_draw_r8(FxWaveHost230* host, struct FxPairs128DrawR8Work* w,
    struct FxPairs128DrawR8Scratch* s);

#define VLY_STEP fx_volley_step
#define VLY_PAIRS_DRAW fx_pairs128_draw_r8
#include "effect/lib/volley/volley_step.inc"
#undef VLY_STEP
#undef VLY_PAIRS_DRAW

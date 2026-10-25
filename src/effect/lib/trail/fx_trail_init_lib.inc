/*
 * The library copy of the trail start (fx_trail_init.inc) with the generic ring constants 32, 0.8, 0.3: the rite
 * modules (b046 b087 b089 b121 b175) carry these three right after the rite update's 16384.0 and 0.125, ahead of the
 * module's own trail start (compiled after _unresolved). Nothing calls it; the linker drops it. The macros are
 * undefined afterwards so the module can define its own set.
 */
#define FXTI_NAME fx_trail_init_lib
#define FXTI_SPREAD 0x5800
#define FXTI_BASE 0x100
#define FXTI_SPEED 0x64
#define FXTI_RADIUS 32.0f
#define FXTI_WIDTH 0.8f
#define FXTI_K32C 0.3f
#define FXTI_STEP 0x600
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x40
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x40
#define FXTI_COL_B2 0x80
#include "effect/lib/trail/fx_trail_init.inc"
#undef FXTI_NAME
#undef FXTI_SPREAD
#undef FXTI_BASE
#undef FXTI_SPEED
#undef FXTI_RADIUS
#undef FXTI_WIDTH
#undef FXTI_K32C
#undef FXTI_STEP
#undef FXTI_COL_A0
#undef FXTI_COL_A1
#undef FXTI_COL_A2
#undef FXTI_COL_B0
#undef FXTI_COL_B1
#undef FXTI_COL_B2

/*
 * The scrmesh start as an uncalled library copy, included at the top of b023, b032, b034, b170 and b171 (the b102
 * lever, lane SL50): its literals open the module's pool and the module's own start, compiled after _unresolved,
 * reuses them and adds its own at the pool's end. Every module of the family has 60.0f in the pool slot after the
 * start's 18.0f, which no function loads, and no 0.4f there: the library's ring constants are 60.0f and 0.5f, the
 * values the scr80 start (b027) still uses (scr80_init.inc).
 */
#define fx_scrmesh_init fx_scrmesh_init_lib
#define FX_SCRMESH_K2454 60.0f
#define FX_SCRMESH_K2458 0.5f
#include "effect/lib/scr/fx_scrmesh_init.inc"
#undef FX_SCRMESH_K2454
#undef FX_SCRMESH_K2458
#undef fx_scrmesh_init

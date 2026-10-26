/*
 * Stand-in (fakematch class, docs/hard-functions.md) for b023's library start, uncalled at the top of the module (the
 * scrmesh family's lever, lane SL50: fx_scrmesh_init_lib.inc): its literals open the pool and the module's own start,
 * compiled after _unresolved (it sits at 0x400, right after it), reuses them and adds 32.0f at the pool's end, after
 * _unresolved's 20.0f. The library copy's ring step is not known: it is a literal already in the pool (64.0f here).
 */
#define fx_scr23_init fx_scr23_init_dead
#define FX_SCR23_RSTEP 64.0f
#include "effect/lib/scr23/fx_scr23_init.inc"
#undef FX_SCR23_RSTEP
#undef fx_scr23_init

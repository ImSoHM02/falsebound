/* Written this way to match the original build; see docs/hard-functions.md, fx_scr23_init_dead. */
#define fx_scr23_init fx_scr23_init_dead
#define FX_SCR23_RSTEP 64.0f
#include "effect/lib/scr23/fx_scr23_init.inc"
#undef FX_SCR23_RSTEP
#undef fx_scr23_init

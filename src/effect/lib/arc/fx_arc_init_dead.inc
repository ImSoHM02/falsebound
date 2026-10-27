/*
 * Stand-in (fakematch class, docs/hard-functions.md): the arc start (fx_arc_init.inc) under another name, uncalled, at
 * its pool place in b082 (its 0.2 and 128). b082's real start is compiled after `_unresolved` into .init. Nothing calls
 * this copy; the linker drops it.
 */
#define fx_arc_init fx_arc_init_dead
#include "effect/lib/arc/fx_arc_init.inc"
#undef fx_arc_init

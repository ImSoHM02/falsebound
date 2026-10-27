/*
 * Stand-in (fakematch class, docs/hard-functions.md) for the stream burst family's library start state in modules that
 * use their own start values (b048) or compile their start into .init (b082): the run of literals 2.5, 60, 0.6, 20,
 * 0.3, 6, 12, 2, 1.05, 10, 32, 4, 30, 80, 8 right after the common pool prefix is the one of fx_streams_init whichever
 * values the module's own init uses; the module's init (and its literals) is compiled after `_unresolved`. Nothing
 * calls this copy; the linker drops it. The inline helper is renamed too, so a module can include the real body later.
 */
#define fx_streams_init fx_streams_init_dead
#define fx_streams_burst_reset fx_streams_burst_reset_dead
#include "effect/lib/streams/fx_streams_init.inc"
#undef fx_streams_burst_reset
#undef fx_streams_init

/* Written this way to match the original build; see docs/hard-functions.md, fx_streams_init_dead. */
#define fx_streams_init fx_streams_init_dead
#define fx_streams_burst_reset fx_streams_burst_reset_dead
#include "effect/lib/streams/fx_streams_init.inc"
#undef fx_streams_burst_reset
#undef fx_streams_init

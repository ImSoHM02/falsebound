/*
 * Effect module b126. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x48C fn_128_48C (size 0x7C0) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC4C */
/* @text 0xEAC fn_128_EAC (size 0xB24) */
/* @text 0x19D0 fn_128_19D0 (size 0x284) */
#include "effect/lib/volley/fx_volley_disc_draw_r2.inc" /* @text 0x1C54 */
/* @text 0x21A8 fn_128_21A8 (size 0x244) */
#include "effect/lib/ring/fx_pairs128_place_r2.inc" /* @text 0x23EC */
#include "effect/lib/ring/fx_pairs128_draw_r7.inc" /* @text 0x2674 */
#include "effect/lib/ring/fx_motes96_place.inc" /* @text 0x2A3C */
#include "effect/lib/orb/fx_orbs3_draw_r2.inc" /* @text 0x2C5C */
/* @text 0x3340 fn_128_3340 (size 0x300) */
/* @text 0x3640 fn_128_3640 (size 0x350) */
#include "effect/lib/misc/fx_streaks_place.inc" /* @text 0x3990 */
/* @text 0x3AC4 fn_128_3AC4 (size 0x40C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x45C) */

/*
 * Effect module b115. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x5E8 fn_118_5E8 (size 0x7C8) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xDB0 */
/* @text 0x1010 fn_118_1010 (size 0xB24) */
/* @text 0x1B34 fn_118_1B34 (size 0x284) */
#include "effect/lib/volley/fx_volley_disc_draw_r2.inc" /* @text 0x1DB8 */
/* @text 0x230C fn_118_230C (size 0x244) */
#include "effect/lib/ring/fx_pairs128_place_r2.inc" /* @text 0x2550 */
#include "effect/lib/ring/fx_pairs128_draw_r4.inc" /* @text 0x27D8 */
#include "effect/lib/ring/fx_motes96_place.inc" /* @text 0x2BA0 */
#include "effect/lib/orb/fx_orbs3_draw_r2.inc" /* @text 0x2DC0 */
/* @text 0x34A4 fn_118_34A4 (size 0x300) */
/* @text 0x37A4 fn_118_37A4 (size 0x350) */
#include "effect/lib/misc/fx_streaks_place.inc" /* @text 0x3AF4 */
/* @text 0x3C28 fn_118_3C28 (size 0x40C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
/* @text 0x38 _unresolved (size 0x5B0) */

/*
 * Effect module b124. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x574 fn_126_574 (size 0x7C4) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD38 */
/* @text 0xF98 fn_126_F98 (size 0xB24) */
/* @text 0x1ABC fn_126_1ABC (size 0x284) */
#include "effect/lib/volley/fx_volley_disc_draw_r2.inc" /* @text 0x1D40 */
/* @text 0x2294 fn_126_2294 (size 0x244) */
#include "effect/lib/ring/fx_pairs128_place_r2.inc" /* @text 0x24D8 */
#include "effect/lib/ring/fx_pairs128_draw_r4.inc" /* @text 0x2760 */
#include "effect/lib/ring/fx_motes96_place.inc" /* @text 0x2B28 */
#include "effect/lib/orb/fx_orbs3_draw_r2.inc" /* @text 0x2D48 */
/* @text 0x342C fn_126_342C (size 0x300) */
/* @text 0x372C fn_126_372C (size 0x350) */
#include "effect/lib/misc/fx_streaks_place.inc" /* @text 0x3A7C */
/* @text 0x3BB0 fn_126_3BB0 (size 0x40C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
/* @text 0x38 _unresolved (size 0x53C) */

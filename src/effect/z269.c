/*
 * Effect module z269. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x520) */
#include "effect/lib/init/fx_ten_init.inc" /* @text 0x680 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x878 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA14 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xC74 */
/* @text 0xFF0 fn_43_FF0 (size 0x744) */
/* @text 0x1734 fn_43_1734 (size 0x71C) */
#include "effect/lib/funnel/fx_orbit24_place_r1.inc" /* @text 0x1E50 */
#include "effect/lib/funnel/fx_orbit64_draw_r4.inc" /* @text 0x21EC */
#include "effect/lib/ring/fx_band2b_place_r4.inc" /* @text 0x25A8 */
#include "effect/lib/scr/fx_scrband2_draw_r1.inc" /* @text 0x26F8 */
/* @text 0x2AE4 fn_43_2AE4 (size 0x1D0) */
/* @text 0x2CB4 fn_43_2CB4 (size 0x468) */
#include "effect/lib/ring/fx_cyls16_place_n1.inc" /* @text 0x311C */
#include "effect/lib/ring/fx_cyls16_draw_r1.inc" /* @text 0x33C0 */
#include "effect/lib/ring/fx_pairs160_place_r1.inc" /* @text 0x3670 */
/* @text 0x3820 fn_43_3820 (size 0x4D8) */
#include "effect/lib/flare/fx_flare_draw_n1.inc" /* @text 0x3CF8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

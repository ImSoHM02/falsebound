/*
 * Effect module z270. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x3B4) */
#include "effect/lib/flare/fx_flare_init_p7.inc" /* @text 0x514 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x6F4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x890 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xAF0 */
/* @text 0xE6C fn_44_E6C (size 0x648) */
/* @text 0x14B4 fn_44_14B4 (size 0x680) */
/* @text 0x1B34 fn_44_1B34 (size 0x278) */
/* @text 0x1DAC fn_44_1DAC (size 0x598) */
#include "effect/lib/ring/fx_motes128e_place_r1.inc" /* @text 0x2344 */
#include "effect/lib/funnel/fx_swarm128f_draw_r4.inc" /* @text 0x2584 */
#include "effect/lib/funnel/fx_orbit64b_place_r4.inc" /* @text 0x29AC */
#include "effect/lib/funnel/fx_orbit64_draw_r5.inc" /* @text 0x2D90 */
#include "effect/lib/ring/fx_band2b_place_r2.inc" /* @text 0x3148 */
#include "effect/lib/ring/fx_disc_draw_n1.inc" /* @text 0x32AC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

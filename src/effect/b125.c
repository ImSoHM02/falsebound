/*
 * Effect module b125. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x638 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x7D4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xA34 */
#include "effect/lib/ring/fx_chain_init.inc" /* @text 0xDB0 */
#include "effect/lib/ring/fx_chain_step_b125.inc" /* @text 0x1808 */
#include "effect/lib/ring/fx_chain_place.inc" /* @text 0x1F40 */
#include "effect/lib/ring/fx_chain_draw.inc" /* @text 0x2200 */
#include "effect/lib/ring/fx_pairs128_place.inc" /* @text 0x2848 */
#include "effect/lib/ring/fx_pairs128_draw_r6.inc" /* @text 0x2AD0 */
#include "effect/lib/ring/fx_motes128b_place.inc" /* @text 0x2E98 */
#include "effect/lib/orb/fx_orbs3_draw.inc" /* @text 0x3098 */
#include "effect/lib/ring/fx_grid4x96_place.inc" /* @text 0x377C */
#include "effect/lib/ring/fx_grid4x96_draw.inc" /* @text 0x3988 */
/* @text 0x3DF0 fn_127_3DF0 (size 0x6A4) */
/* @text 0x4494 fn_127_4494 (size 0x584) */
/* @text 0x4A18 fn_127_4A18 (size 0x298) */
/* @text 0x4CB0 fn_127_4CB0 (size 0x598) */
#include "effect/lib/orb/fx_model8_mtx_r4.inc" /* @text 0x5248 */
#include "effect/lib/orb/fx_model8_draw_r2.inc" /* @text 0x5570 */
#include "effect/lib/ring/fx_sphere32_place.inc" /* @text 0x58E0 */
/* @text 0x5AD4 fn_127_5AD4 (size 0x394) */
/* @text 0x5E68 fn_127_5E68 (size 0x2D4) */
/* @text 0x613C fn_127_613C (size 0x550) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x5F8) */

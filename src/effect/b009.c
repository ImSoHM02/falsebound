/* Effect module b009 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/screen_ribbon/fx_scr9_init.inc" /* @text 0x398 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x8AC */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xA48 */
#include "effect/lib/screen_ribbon/fx_scr9_step.inc" /* @text 0xDC4 */
#include "effect/lib/motes_burst/fx_mb_place_r1.inc" /* @text 0x1678 */
#include "effect/lib/motes_burst/fx_mb_draw_r1.inc" /* @text 0x18DC */
#include "effect/lib/orb/fx_model8_mtx_r8.inc" /* @text 0x1E2C */
#include "effect/lib/orb/fx_model8_draw_r4.inc" /* @text 0x2108 */
#include "effect/lib/ring/fx_motes128d_place.inc" /* @text 0x23FC */
#include "effect/lib/sprite/fx_sparks128_draw_r2.inc" /* @text 0x25F0 */
#include "effect/lib/screen_ribbon/fx_scr9_place.inc" /* @text 0x28FC */
#include "effect/lib/screen_ribbon/fx_scr9_draw.inc" /* @text 0x2C20 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x368) */

#include "effect/lib/screen_ribbon/scr9_unresolved.inc"

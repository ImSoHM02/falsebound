/*
 * Effect module b009. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/scr9/fx_scr9_init.inc" /* @text 0x398 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x8AC */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xA48 */
#include "effect/lib/scr9/fx_scr9_step.inc" /* @text 0xDC4 */
#include "effect/lib/mb/fx_mb_place_r1.inc" /* @text 0x1678 */
#include "effect/lib/mb/fx_mb_draw_r1.inc" /* @text 0x18DC */
#include "effect/lib/orb/fx_model8_mtx_r8.inc" /* @text 0x1E2C */
#include "effect/lib/orb/fx_model8_draw_r4.inc" /* @text 0x2108 */
#include "effect/lib/ring/fx_motes128d_place.inc" /* @text 0x23FC */
#include "effect/lib/sprite/fx_sparks128_draw_r2.inc" /* @text 0x25F0 */
#include "effect/lib/scr9/fx_scr9_place.inc" /* @text 0x28FC */
#include "effect/lib/scr9/fx_scr9_draw.inc" /* @text 0x2C20 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x368) */

#include "effect/lib/scr9/scr9_unresolved.inc"

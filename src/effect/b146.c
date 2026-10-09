/*
 * Effect module b146. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_dual128_init_p13.inc" /* @text 0x398 */
/* @text 0x708 fn_143_708 (size 0x5E8) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xCF0 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xE8C */
/* @text 0x1208 fn_143_1208 (size 0x650) */
/* @text 0x1858 fn_143_1858 (size 0x398) */
/* @text 0x1BF0 fn_143_1BF0 (size 0x678) */
#include "effect/lib/ring/fx_motes128d_place_n1.inc" /* @text 0x2268 */
#include "effect/lib/orb/fx_orbs256_draw_n1.inc" /* @text 0x2474 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2824 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2A54 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2BFC */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2F94 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x3110 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x358) */

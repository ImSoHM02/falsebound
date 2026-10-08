/*
 * Effect module b118. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/swirl/fx_swirl_init_p3.inc" /* @text 0x3B4 */
/* @text 0x9C4 fn_121_9C4 (size 0x290) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xC54 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xDF0 */
#include "effect/lib/swirl/fx_swirl_update.inc" /* @text 0x1178 */
#include "effect/lib/swirl/fx_swirl_cyl_place.inc" /* @text 0x1C9C */
#include "effect/lib/swirl/fx_swirl_cyl_draw.inc" /* @text 0x1EB0 */
#include "effect/lib/swirl/fx_swirl_b_place.inc" /* @text 0x2654 */
#include "effect/lib/swirl/fx_swirl_b_draw.inc" /* @text 0x27F8 */
#include "effect/lib/swirl/fx_swirl_c_place.inc" /* @text 0x2C04 */
#include "effect/lib/swirl/fx_swirl_c_draw.inc" /* @text 0x2E48 */
#include "effect/lib/swirl/fx_swirl_a_place.inc" /* @text 0x3244 */
#include "effect/lib/swirl/fx_swirl_a_draw.inc" /* @text 0x33DC */
/* @text 0x37B4 fn_121_37B4 (size 0x190) */
/* @text 0x3944 fn_121_3944 (size 0x1F4) */
/* @text 0x3B38 fn_121_3B38 (size 0x3D4) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x384) */

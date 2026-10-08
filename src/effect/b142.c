/*
 * Effect module b142. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/swirl/fx_swirl_init_p2.inc" /* @text 0x3D8 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x9E4 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xB80 */
#include "effect/lib/swirl/fx_swirl_update.inc" /* @text 0xF08 */
#include "effect/lib/swirl/fx_swirl_cyl_place.inc" /* @text 0x1A2C */
#include "effect/lib/swirl/fx_swirl_cyl_draw.inc" /* @text 0x1C40 */
#include "effect/lib/swirl/fx_swirl_b_place.inc" /* @text 0x23E4 */
#include "effect/lib/swirl/fx_swirl_b_draw.inc" /* @text 0x2588 */
#include "effect/lib/swirl/fx_swirl_c_place.inc" /* @text 0x2994 */
#include "effect/lib/swirl/fx_swirl_c_draw.inc" /* @text 0x2BD8 */
#include "effect/lib/swirl/fx_swirl_a_place.inc" /* @text 0x2FD4 */
#include "effect/lib/swirl/fx_swirl_a_draw.inc" /* @text 0x316C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3A8) */

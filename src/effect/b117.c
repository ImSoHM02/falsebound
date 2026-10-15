/*
 * Effect module b117. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/swirl/fx_swirl_init_p4.inc" /* @text 0x46C */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xD10 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xEAC */
#include "effect/lib/swirl/fx_swirl_update_n1.inc" /* @text 0x1234 */
#include "effect/lib/swirl/fx_swirl_cyl_place_n1.inc" /* @text 0x1D58 */
#include "effect/lib/swirl/fx_swirl_cyl_draw_r1.inc" /* @text 0x1FCC */
#include "effect/lib/swirl/fx_swirl_b_place_n1.inc" /* @text 0x2770 */
#include "effect/lib/swirl/fx_swirl_b_draw_r1.inc" /* @text 0x2950 */
#include "effect/lib/swirl/fx_swirl_c_place_r1.inc" /* @text 0x2D5C */
#include "effect/lib/swirl/fx_swirl_c_draw_r1.inc" /* @text 0x2FA0 */
#include "effect/lib/swirl/fx_swirl_a_place_r1.inc" /* @text 0x339C */
#include "effect/lib/swirl/fx_swirl_a_draw_n1.inc" /* @text 0x3534 */
#include "effect/lib/swirl/fx_swirl2_init_p1.inc" /* @text 0xA80 */
#include "effect/lib/swirl/fx_swirl2_update_r1.inc" /* @text 0x3914 */
#include "effect/lib/swirl/fx_swirl2_place.inc" /* @text 0x3AA4 */
#include "effect/lib/swirl/fx_swirl2_draw.inc" /* @text 0x3C98 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x43C) */

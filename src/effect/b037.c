/*
 * Effect module b037. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/swirl/fx_swirl_init.inc" /* @text 0x35C */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x960 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xAFC */
#include "effect/lib/swirl/fx_swirl_update.inc" /* @text 0xE84 */
#include "effect/lib/swirl/fx_swirl_cyl_place.inc" /* @text 0x19A8 */
#include "effect/lib/swirl/fx_swirl_cyl_draw.inc" /* @text 0x1BBC */
#include "effect/lib/swirl/fx_swirl_b_place.inc" /* @text 0x2360 */
#include "effect/lib/swirl/fx_swirl_b_draw.inc" /* @text 0x2504 */
#include "effect/lib/swirl/fx_swirl_c_place.inc" /* @text 0x2910 */
#include "effect/lib/swirl/fx_swirl_c_draw.inc" /* @text 0x2B54 */
#include "effect/lib/swirl/fx_swirl_a_place.inc" /* @text 0x2F50 */
#include "effect/lib/swirl/fx_swirl_a_draw.inc" /* @text 0x30E8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x32C) */

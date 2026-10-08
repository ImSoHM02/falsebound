/*
 * Effect module b026. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3F8 fn_76_3F8 (size 0x5BC) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x9B4 */
/* @text 0xC14 fn_76_C14 (size 0xF3C) */
#include "effect/lib/ring/fx_motes128c_place.inc" /* @text 0x1B50 */
/* @text 0x1D54 fn_76_1D54 (size 0x214) */
#include "effect/lib/misc/fx_copy_params.inc" /* @text 0x1F68 */
/* @text 0x1FAC fn_76_1FAC (size 0x354) */
#include "effect/lib/funnel/fx_orbit64c_place_r1.inc" /* @text 0x2300 */
#include "effect/lib/funnel/fx_orbit64c_draw_r2.inc" /* @text 0x26F4 */
#include "effect/lib/ring/fx_rings2x2_place.inc" /* @text 0x2A78 */
/* @text 0x2C38 fn_76_2C38 (size 0x46C) */
/* @text 0x30A4 fn_76_30A4 (size 0x3D4) */
/* @text 0x3478 fn_76_3478 (size 0x44C) */
#include "effect/lib/orb/fx_helix64b_place_r2.inc" /* @text 0x38C4 */
#include "effect/lib/orb/fx_helix64b_draw_r2.inc" /* @text 0x3B18 */
#include "effect/lib/ring/fx_disc33_place.inc" /* @text 0x3E2C */
#include "effect/lib/ring/fx_halo33_draw_r2.inc" /* @text 0x3FF0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3C8) */

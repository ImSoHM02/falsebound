/*
 * Effect module b040. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3F8 fn_89_3F8 (size 0x5C0) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x9B8 */
/* @text 0xC18 fn_89_C18 (size 0xF3C) */
#include "effect/lib/ring/fx_motes128c_place.inc" /* @text 0x1B54 */
/* @text 0x1D58 fn_89_1D58 (size 0x214) */
#include "effect/lib/misc/fx_copy_params.inc" /* @text 0x1F6C */
/* @text 0x1FB0 fn_89_1FB0 (size 0x354) */
#include "effect/lib/funnel/fx_orbit64c_place_r1.inc" /* @text 0x2304 */
#include "effect/lib/funnel/fx_orbit64c_draw_r2.inc" /* @text 0x26F8 */
#include "effect/lib/ring/fx_rings2x2_place.inc" /* @text 0x2A7C */
/* @text 0x2C3C fn_89_2C3C (size 0x46C) */
/* @text 0x30A8 fn_89_30A8 (size 0x3D4) */
/* @text 0x347C fn_89_347C (size 0x44C) */
#include "effect/lib/orb/fx_helix64b_place_r2.inc" /* @text 0x38C8 */
#include "effect/lib/orb/fx_helix64b_draw_r2.inc" /* @text 0x3B1C */
#include "effect/lib/ring/fx_disc33_place.inc" /* @text 0x3E30 */
#include "effect/lib/ring/fx_halo33_draw_r2.inc" /* @text 0x3FF4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3C8) */

/*
 * Effect module b151. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x6A8 fn_147_6A8 (size 0x270) */
/* @text 0x918 fn_147_918 (size 0x54C) */
/* @text 0xE64 fn_147_E64 (size 0x1E8) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x104C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11E8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1448 */
/* @text 0x17C4 fn_147_17C4 (size 0x88C) */
/* @text 0x2050 fn_147_2050 (size 0x278) */
/* @text 0x22C8 fn_147_22C8 (size 0x598) */
#include "effect/lib/ring/fx_motes128e_place.inc" /* @text 0x2860 */
#include "effect/lib/funnel/fx_swarm128g_draw.inc" /* @text 0x2AA0 */
#include "effect/lib/funnel/fx_orbit64b_place_r3.inc" /* @text 0x2ECC */
#include "effect/lib/funnel/fx_orbit64_draw_r2.inc" /* @text 0x3320 */
#include "effect/lib/ring/fx_band2b_place.inc" /* @text 0x36DC */
#include "effect/lib/ring/fx_disc_draw_r1.inc" /* @text 0x382C */
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x3BB0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x678) */

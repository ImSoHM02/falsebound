/*
 * Effect module b096. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x6A8 fn_107_6A8 (size 0x270) */
/* @text 0x918 fn_107_918 (size 0x54C) */
/* @text 0xE64 fn_107_E64 (size 0x1E4) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1048 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11E4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1444 */
/* @text 0x17C0 fn_107_17C0 (size 0x88C) */
/* @text 0x204C fn_107_204C (size 0x278) */
/* @text 0x22C4 fn_107_22C4 (size 0x598) */
#include "effect/lib/ring/fx_motes128e_place.inc" /* @text 0x285C */
#include "effect/lib/funnel/fx_swarm128g_draw.inc" /* @text 0x2A9C */
#include "effect/lib/funnel/fx_orbit64b_place_r3.inc" /* @text 0x2EC8 */
#include "effect/lib/funnel/fx_orbit64_draw_r2.inc" /* @text 0x331C */
#include "effect/lib/ring/fx_band2b_place.inc" /* @text 0x36D8 */
#include "effect/lib/ring/fx_disc_draw_r1.inc" /* @text 0x3828 */
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x3BAC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x678) */

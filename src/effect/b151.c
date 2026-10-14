/*
 * Effect module b151. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/mb/fx_mb_init.inc" /* @text 0x918 */
#include "effect/lib/mb/fx_mc_init.inc" /* @text 0x6A8 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x104C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11E8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1448 */
#include "effect/lib/mb/fx_mb_update.inc" /* @text 0x17C4 */
#include "effect/lib/mb/fx_mb_place.inc" /* @text 0x2050 */
#include "effect/lib/mb/fx_mb_draw.inc" /* @text 0x22C8 */
#include "effect/lib/ring/fx_motes128e_place.inc" /* @text 0x2860 */
#include "effect/lib/funnel/fx_swarm128g_draw.inc" /* @text 0x2AA0 */
#include "effect/lib/funnel/fx_orbit64b_place_r3.inc" /* @text 0x2ECC */
#include "effect/lib/funnel/fx_orbit64_draw_r2.inc" /* @text 0x3320 */
#include "effect/lib/ring/fx_band2b_place.inc" /* @text 0x36DC */
#include "effect/lib/ring/fx_disc_draw_r1.inc" /* @text 0x382C */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x3BB0 */
#include "effect/lib/mb/fx_mb_dead.inc"
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */

#define MB_INIT fx_mb_init
#define MB_FLARE_INIT fx_flare_init_p2
#define MB_T_FLRUN 0
#define MB_T_RUN 0
#define MB_T1 0x14
#define MB_T_MC 0x96
#define MB_T_FL 0x8C
#define MB_T2 0x3C
#define MB_T3 0x46
#define MB_T5 0x50
#define MB_T6 0x64
#define MB_TB 0x8C
#define MB_TEND 0xC8
#include "effect/lib/mb/mb_unresolved.inc"

#include "effect/lib/flare/fx_flare_init_p2.inc" /* @text 0xE64 */

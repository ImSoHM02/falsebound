/* Effect module b151 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* Matching shape: docs/hard-functions.md, fx_mb_init_p1. */
#include "effect/lib/motes_burst/fx_mb_init_p1.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x104C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11E8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1448 */
#include "effect/lib/motes_burst/fx_mb_update.inc" /* @text 0x17C4 */
#include "effect/lib/motes_burst/fx_mb_place.inc" /* @text 0x2050 */
#include "effect/lib/motes_burst/fx_mb_draw.inc" /* @text 0x22C8 */
#include "effect/lib/ring/fx_motes128e_place.inc" /* @text 0x2860 */
#include "effect/lib/funnel/fx_swarm128g_draw.inc" /* @text 0x2AA0 */
#include "effect/lib/funnel/fx_orbit64b_place_r3.inc" /* @text 0x2ECC */
#include "effect/lib/funnel/fx_orbit64_draw_r2.inc" /* @text 0x3320 */
#include "effect/lib/ring/fx_band2b_place.inc" /* @text 0x36DC */
#include "effect/lib/ring/fx_disc_draw_r1.inc" /* @text 0x382C */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x3BB0 */
#include "effect/lib/motes_burst/fx_mb_dead.inc"
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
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
/* The mote start, the module start and the flare start follow _unresolved in .init, in that order. */
static s32 fx_mc_init(FxWaveCtl* ctl, s32 cmd, FxMcWork* w);
static s32 fx_mb_init(FxWaveCtl* ctl, s32 cmd, FxMbWork* w);
static s32 fx_flare_init_p2(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
#include "effect/lib/motes_burst/mb_unresolved.inc"
#include "effect/lib/motes_burst/fx_mc_init.inc" /* @text 0x6A8 */
#include "effect/lib/motes_burst/fx_mb_init.inc" /* @text 0x918 */

#include "effect/lib/flare/fx_flare_init_p2.inc" /* @text 0xE64 */

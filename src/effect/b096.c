/*
 * Effect module b096. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/*
 * Uncalled library body (fakematch row, docs/hard-functions.md): b035's start fx_mb_init_p1, whose literals
 * 24 16 2 1.05 22 60 40 5 6 4 64 are this module's run between the pool prefix and fx_mb_update's; the module's own
 * start fx_mb_init (the same literals) is compiled after _unresolved in .init. The linker drops this copy.
 */
#include "effect/lib/mb/fx_mb_init_p1.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1048 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11E4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1444 */
#include "effect/lib/mb/fx_mb_update.inc" /* @text 0x17C0 */
#include "effect/lib/mb/fx_mb_place.inc" /* @text 0x204C */
#include "effect/lib/mb/fx_mb_draw.inc" /* @text 0x22C4 */
#include "effect/lib/ring/fx_motes128e_place.inc" /* @text 0x285C */
#include "effect/lib/funnel/fx_swarm128g_draw.inc" /* @text 0x2A9C */
#include "effect/lib/funnel/fx_orbit64b_place_r3.inc" /* @text 0x2EC8 */
#include "effect/lib/funnel/fx_orbit64_draw_r2.inc" /* @text 0x331C */
#include "effect/lib/ring/fx_band2b_place.inc" /* @text 0x36D8 */
#include "effect/lib/ring/fx_disc_draw_r1.inc" /* @text 0x3828 */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x3BAC */
#include "effect/lib/mb/fx_mb_dead.inc"
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */

#define MB_INIT fx_mb_init
#define MB_FLARE_INIT fx_flare_init_p1
#define MB_T_FLRUN 0
#define MB_T_RUN 0
#define MB_T1 0x14
#define MB_T_MC 0x78
#define MB_T_FL 0x7D
#define MB_T2 0x2D
#define MB_T3 0x2D
#define MB_T5 0x32
#define MB_T6 0x50
#define MB_TB 0x7D
#define MB_TEND 0xA0
/* The mote start, the module start and the flare start follow _unresolved in .init, in that order. */
static s32 fx_mc_init(FxWaveCtl* ctl, s32 cmd, FxMcWork* w);
static s32 fx_mb_init(FxWaveCtl* ctl, s32 cmd, FxMbWork* w);
static s32 fx_flare_init_p1(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
#include "effect/lib/mb/mb_unresolved.inc"
#include "effect/lib/mb/fx_mc_init.inc" /* @text 0x6A8 */
#include "effect/lib/mb/fx_mb_init.inc" /* @text 0x918 */

#include "effect/lib/flare/fx_flare_init_p1.inc" /* @text 0xE64 */

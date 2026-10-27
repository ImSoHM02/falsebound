/*
 * Effect module b089. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* A stripped library start of the rite effect (literals only; the module start is defined after _unresolved). */
#include "effect/lib/rite/fx_rite_init_dead.inc"

#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0xA9C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD30 */
#include "effect/lib/rite/fx_rite_update.inc" /* @text 0xF90 */
#include "effect/lib/rite/fx_rite_u_place.inc" /* @text 0x1C88 */
#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/rite/fx_rite_u_draw.inc" /* @text 0x1DE8 */
#include "effect/lib/rite/fx_rite_l_place.inc" /* @text 0x237C */
#include "effect/lib/rite/fx_rite_l_draw.inc" /* @text 0x2524 */
#include "effect/lib/rite/fx_rite_b_place.inc" /* @text 0x2888 */
#include "effect/lib/rite/fx_rite_b_draw.inc" /* @text 0x2A8C */
#include "effect/lib/rite/fx_rite_v_place.inc" /* @text 0x2E94 */
#include "effect/lib/rite/fx_rite_v_draw.inc" /* @text 0x306C */
#include "effect/lib/rite/fx_rite_w_place.inc" /* @text 0x3404 */
#include "effect/lib/rite/fx_rite_w_draw.inc" /* @text 0x362C */
#include "effect/lib/rite/fx_rite_h_place.inc" /* @text 0x3990 */
#include "effect/lib/rite/fx_rite_h_draw.inc" /* @text 0x3BDC */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3F1C */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x40B4 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4270 */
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
/* The two starts are defined after _unresolved. */
static s32 fx_rite_init_p2(FxWaveCtl* ctl, s32 unused, FxRiteWork* w);
static s32 fx_trail_init_b089(void* unused0, s32 unused1, FxTrailWork* w);
/* @text 0x30 _unresolved (size 0x38C) */

#define RU_RITE_INIT fx_rite_init_p2
#define RU_TRAIL_INIT fx_trail_init_b089
#define RU_TEX 0x4B
#define RU_TR_GATE w->ctl.frame >= 0 &&
#define RU_RT_COND w->ctl.frame >= 0x19 && rt->stage < 0x10000
#define RU_TR_END 0x23
#define RU_S4 0x2C
#define RU_S5 0x55
#include "effect/lib/rite/rite_unresolved.inc"

#include "effect/lib/rite/fx_rite_init_p2.inc" /* @text 0x3BC */
/* @text 0x8A4 fx_trail_init_b089 (size 0x1F8) */

#define FXTI_NAME fx_trail_init_b089
#define FXTI_SPREAD 0x5800
#define FXTI_BASE 0x200
#define FXTI_SPEED 0x50
#define FXTI_RADIUS 16.0f
#define FXTI_WIDTH 0.4f
#define FXTI_K32C 0.2f
#define FXTI_STEP 0x600
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x80
#define FXTI_COL_A2 0x40
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x80
#define FXTI_COL_B2 0x40
#include "effect/lib/trail/fx_trail_init.inc"

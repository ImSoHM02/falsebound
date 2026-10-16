/*
 * Effect module b129. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/surge/fx_surge_init_dead.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x9B8 */
#include "effect/lib/surge/fx_surge_step.inc" /* @text 0xC18 */
#include "effect/lib/surge/fx_surge_sparks_place.inc" /* @text 0x1634 */
#include "effect/lib/sprite/fx_sparks128_draw_r1.inc" /* @text 0x18D8 */
#include "effect/lib/misc/fx_streak1_place.inc" /* @text 0x1BE4 */
#include "effect/lib/surge/fx_surge_streak_draw.inc" /* @text 0x1CAC */
#include "effect/lib/surge/fx_surge_bursts_place.inc" /* @text 0x20AC */
#include "effect/lib/surge/fx_surge_bursts_draw.inc" /* @text 0x261C */
#include "effect/lib/prim/fx_pulses4_step.inc" /* @text 0x2DFC */
#include "effect/lib/surge/fx_surge_pulses_draw.inc" /* @text 0x2FA4 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* The module's own init is defined after _unresolved (its new literals end the pool). */
static s32 fx_surge_init_p1(FxWaveCtl* ctl, s32 unused, FxSurgeWork* w);
#define SRG_INIT fx_surge_init_p1
#define SRG_ATT_A 0x24
#define SRG_ATT_B 0x23
#define SRG_T_RUN 0x48
#define SRG_T_CLOSE 0x73
#define SRG_CLOSE_LT 0xFFFF
#define SRG_T_FADE 0x91
#define SRG_END 0x12C
#include "effect/lib/surge/surge_unresolved.inc"
#include "effect/lib/surge/fx_surge_init_p1.inc" /* @text 0x3B4 */

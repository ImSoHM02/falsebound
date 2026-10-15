/*
 * Effect module b123. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x62C fn_125_62C (size 0x604) */
/* @text 0xC30 fn_125_C30 (size 0x670) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x12A0 */
/* @text 0x1500 fn_125_1500 (size 0xA1C) */
#include "effect/lib/surge/fx_surge_sparks_place.inc" /* @text 0x1F1C */
#include "effect/lib/sprite/fx_sparks128_draw_r1.inc" /* @text 0x21C0 */
#include "effect/lib/misc/fx_streak1_place.inc" /* @text 0x24CC */
#include "effect/lib/surge/fx_surge_streak_draw.inc" /* @text 0x2594 */
#include "effect/lib/surge/fx_surge_bursts_place.inc" /* @text 0x2994 */
#include "effect/lib/surge/fx_surge_bursts_draw.inc" /* @text 0x2F04 */
#include "effect/lib/prim/fx_pulses4_step.inc" /* @text 0x36E4 */
#include "effect/lib/surge/fx_surge_pulses_draw.inc" /* @text 0x388C */
/* @text 0x3EDC fn_125_3EDC (size 0x970) */
/* @text 0x484C fn_125_484C (size 0x2D0) */
/* @text 0x4B1C fn_125_4B1C (size 0x554) */
/* @text 0x5070 fn_125_5070 (size 0x260) */
/* @text 0x52D0 fn_125_52D0 (size 0x364) */
/* @text 0x5634 fn_125_5634 (size 0x218) */
#include "effect/lib/ring/fx_pairs128_draw_r5.inc" /* @text 0x584C */
#include "effect/lib/ring/fx_motes96_place_r1.inc" /* @text 0x5C14 */
#include "effect/lib/orb/fx_orbs3_draw_r3.inc" /* @text 0x5E34 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* @text 0x48 _unresolved (size 0x5E4) */

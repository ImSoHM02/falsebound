/*
 * Effect module z151. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved (size 0x42C) */
/* @text 0x59C fn_33_59C (size 0x634) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xBD0 */
/* @text 0xE30 fn_33_E30 (size 0xC04) */
#include "effect/lib/surge/fx_surge_sparks_place_r1.inc" /* @text 0x1A34 */
/* @text 0x1CD8 fn_33_1CD8 (size 0x30C) */
#include "effect/lib/misc/fx_streak1_place_r1.inc" /* @text 0x1FE4 */
#include "effect/lib/surge/fx_surge_streak_draw_r1.inc" /* @text 0x20AC */
/* @text 0x24AC fn_33_24AC (size 0x570) */
/* @text 0x2A1C fn_33_2A1C (size 0x7E4) */
#include "effect/lib/prim/fx_pulses4_step_r1.inc" /* @text 0x3200 */
#include "effect/lib/surge/fx_surge_pulses_draw_r1.inc" /* @text 0x33A8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r2.inc" /* @text 0x30 */

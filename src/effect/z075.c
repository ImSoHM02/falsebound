/*
 * Effect module z075. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x16C _unresolved (size 0x420) */
#include "effect/lib/init/fx_dual128_init.inc" /* @text 0x58C */
/* @text 0x904 fn_23_904 (size 0x560) */
/* @text 0xE64 fn_23_E64 (size 0x684) */
/* @text 0x14E8 fn_23_14E8 (size 0x598) */
/* @text 0x1A80 fn_23_1A80 (size 0x260) */
/* @text 0x1CE0 fn_23_1CE0 (size 0x438) */
/* @text 0x2118 fn_23_2118 (size 0x474) */
/* @text 0x258C fn_23_258C (size 0x72C) */
/* @text 0x2CB8 fn_23_2CB8 (size 0x204) */
/* @text 0x2EBC fn_23_2EBC (size 0x408) */
/* @text 0x32C4 fn_23_32C4 (size 0x244) */
#include "effect/lib/funnel/fx_swarm128f_draw_r2.inc" /* @text 0x3508 */
/* @text 0x3934 fn_23_3934 (size 0x688) */
/* @text 0x3FBC fn_23_3FBC (size 0x35C) */
#include "effect/lib/funnel/fx_swarm40_draw_r4.inc" /* @text 0x4318 */
/* @text 0x482C fn_23_482C (size 0x2C0) */
#include "effect/lib/funnel/fx_swarm40_draw_r3.inc" /* @text 0x4AEC */
/* @text 0x5000 fn_23_5000 (size 0x274) */
#include "effect/lib/funnel/fx_swarm128f_draw_r3.inc" /* @text 0x5274 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x56A0 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x58D0 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x5A78 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x5E10 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x5F8C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_n_r2.inc" /* @text 0x40 */

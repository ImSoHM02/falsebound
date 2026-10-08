/*
 * Effect module z150. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x17C _unresolved (size 0x420) */
#include "effect/lib/init/fx_dual128_init.inc" /* @text 0x59C */
/* @text 0x914 fn_32_914 (size 0x560) */
/* @text 0xE74 fn_32_E74 (size 0x598) */
/* @text 0x140C fn_32_140C (size 0x260) */
/* @text 0x166C fn_32_166C (size 0x438) */
/* @text 0x1AA4 fn_32_1AA4 (size 0x474) */
/* @text 0x1F18 fn_32_1F18 (size 0x72C) */
/* @text 0x2644 fn_32_2644 (size 0x204) */
/* @text 0x2848 fn_32_2848 (size 0x408) */
/* @text 0x2C50 fn_32_2C50 (size 0x244) */
#include "effect/lib/funnel/fx_swarm128f_draw_r2.inc" /* @text 0x2E94 */
/* @text 0x32C0 fn_32_32C0 (size 0x684) */
/* @text 0x3944 fn_32_3944 (size 0x688) */
/* @text 0x3FCC fn_32_3FCC (size 0x35C) */
#include "effect/lib/funnel/fx_swarm40_draw_r4.inc" /* @text 0x4328 */
/* @text 0x483C fn_32_483C (size 0x2C0) */
#include "effect/lib/funnel/fx_swarm40_draw_r3.inc" /* @text 0x4AFC */
/* @text 0x5010 fn_32_5010 (size 0x274) */
#include "effect/lib/funnel/fx_swarm128f_draw_r3.inc" /* @text 0x5284 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x56B0 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x58E0 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x5A88 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x5E20 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x5F9C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_n2_r3.inc" /* @text 0x40 */

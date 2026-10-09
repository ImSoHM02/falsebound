/*
 * Effect module z111. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved (size 0x3B8) */
/* @text 0x528 fn_28_528 (size 0x378) */
/* @text 0x8A0 fn_28_8A0 (size 0x658) */
/* @text 0xEF8 fn_28_EF8 (size 0x6FC) */
/* @text 0x15F4 fn_28_15F4 (size 0x30C) */
/* @text 0x1900 fn_28_1900 (size 0x3A4) */
#include "effect/lib/ring/fx_motes128d_place_r1.inc" /* @text 0x1CA4 */
#include "effect/lib/orb/fx_orbs256_draw_n4.inc" /* @text 0x1E98 */
/* @text 0x2240 fn_28_2240 (size 0x1A4) */
#include "effect/lib/orb/fx_orbs_draw_a_r2.inc" /* @text 0x23E4 */
/* @text 0x26E8 fn_28_26E8 (size 0x294) */
#include "effect/lib/ring/fx_motes256_place.inc" /* @text 0x297C */
#include "effect/lib/orb/fx_orbs256_draw.inc" /* @text 0x2B94 */
#include "effect/lib/part/fx_swarm256_place.inc" /* @text 0x2F3C */
#include "effect/lib/orb/fx_orbs_draw_a_r1.inc" /* @text 0x30D8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r4.inc" /* @text 0x30 */

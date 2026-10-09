/*
 * Effect module b031. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_dual128_init_p2.inc" /* @text 0x3CC */
/* @text 0x74C fn_81_74C (size 0x548) */
/* @text 0xC94 fn_81_C94 (size 0x448) */
#include "effect/lib/ring/fx_motes128f_place.inc" /* @text 0x10DC */
/* @text 0x1410 fn_81_1410 (size 0x4B4) */
/* @text 0x18C4 fn_81_18C4 (size 0x444) */
/* @text 0x1D08 fn_81_1D08 (size 0x868) */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2570 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x27A0 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2948 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2CE0 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2E5C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x39C) */

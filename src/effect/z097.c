/*
 * Effect module z097. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x350) */
/* @text 0x4B0 fn_26_4B0 (size 0x380) */
/* @text 0x830 fn_26_830 (size 0x5F8) */
/* @text 0xE28 fn_26_E28 (size 0x64C) */
/* @text 0x1474 fn_26_1474 (size 0x334) */
/* @text 0x17A8 fn_26_17A8 (size 0x3BC) */
/* @text 0x1B64 fn_26_1B64 (size 0x49C) */
/* @text 0x2000 fn_26_2000 (size 0x570) */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2570 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x27A0 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2948 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2CE0 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2E5C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_r1.inc" /* @text 0x30 */

#define FXCT_NAME fn_26_30
#define FXCT_FIRST 0x5C
#include "effect/lib/init/fx_collect_targets_k.inc"

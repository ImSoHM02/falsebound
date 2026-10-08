/*
 * Effect module z071. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x370) */
/* @text 0x4D0 fn_22_4D0 (size 0x380) */
/* @text 0x850 fn_22_850 (size 0x5F0) */
/* @text 0xE40 fn_22_E40 (size 0x64C) */
/* @text 0x148C fn_22_148C (size 0x334) */
/* @text 0x17C0 fn_22_17C0 (size 0x4B4) */
/* @text 0x1C74 fn_22_1C74 (size 0x53C) */
/* @text 0x21B0 fn_22_21B0 (size 0x9A8) */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2B58 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2D88 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2F30 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x32C8 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x3444 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_r1.inc" /* @text 0x30 */

#define FXCT_NAME fn_22_30
#define FXCT_FIRST 0x5C
#include "effect/lib/init/fx_collect_targets_k.inc"

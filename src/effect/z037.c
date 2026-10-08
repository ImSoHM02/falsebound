/*
 * Effect module z037. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x370) */
#include "effect/lib/init/fx_dual128_init_p8.inc" /* @text 0x4D0 */
/* @text 0x848 fn_13_848 (size 0x5F8) */
/* @text 0xE40 fn_13_E40 (size 0x64C) */
/* @text 0x148C fn_13_148C (size 0x340) */
/* @text 0x17CC fn_13_17CC (size 0x4B4) */
/* @text 0x1C80 fn_13_1C80 (size 0x53C) */
/* @text 0x21BC fn_13_21BC (size 0x9A8) */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2B64 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2D94 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2F3C */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x32D4 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x3450 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

/*
 * Effect module z048. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x370) */
#include "effect/lib/init/fx_dual128_init_p15.inc" /* @text 0x4D0 */
/* @text 0x83C fn_17_83C (size 0x5F8) */
/* @text 0xE34 fn_17_E34 (size 0x64C) */
#include "effect/lib/path2/fx_path2_place_a.inc" /* @text 0x1480 */
#include "effect/lib/path2/fx_path2_draw_a.inc" /* @text 0x17C0 */
#include "effect/lib/path2/fx_path2_place_bc.inc" /* @text 0x1C74 */
#include "effect/lib/path2/fx_path2_draw_bc.inc" /* @text 0x21B0 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2B58 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2D88 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2F30 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x32C8 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x3444 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

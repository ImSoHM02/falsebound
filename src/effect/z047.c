/*
 * Effect module z047. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved (size 0x3C0) */
#include "effect/lib/init/fx_dual128_init_p1.inc" /* @text 0x530 */
/* @text 0x8B0 fn_16_8B0 (size 0x5F0) */
/* @text 0xEA0 fn_16_EA0 (size 0x64C) */
#include "effect/lib/path3/fx_path3_place_a.inc" /* @text 0x14EC */
#include "effect/lib/path3/fx_path3_draw_a.inc" /* @text 0x1820 */
#include "effect/lib/path3/fx_path3_place_bc.inc" /* @text 0x1CD4 */
#include "effect/lib/path3/fx_path3_draw_bc.inc" /* @text 0x2210 */
#include "effect/lib/orb/fx_orbs_step_r1.inc" /* @text 0x2BB8 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2DE8 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2F90 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x3328 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x34A4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r3.inc" /* @text 0x30 */

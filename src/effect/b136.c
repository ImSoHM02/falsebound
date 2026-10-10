/*
 * Effect module b136. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_grid_init_p6_n1.inc" /* @text 0x358 */
#include "effect/lib/init/fx_motes256_init_p1_n2.inc" /* @text 0x914 */
/* @text 0xB34 fn_137_B34 (size 0x580) */
/* @text 0x10B4 fn_137_10B4 (size 0x3A8) */
/* @text 0x145C fn_137_145C (size 0x3C0) */
#include "effect/lib/grid/fx_grid24_place_r2.inc" /* @text 0x181C */
/* @text 0x1CB0 fn_137_1CB0 (size 0x4F0) */
#include "effect/lib/ring/fx_motes256_step.inc" /* @text 0x21A0 */
#include "effect/lib/ring/fx_motes256b_place.inc" /* @text 0x2788 */
#include "effect/lib/part/fx_part_draw_r1.inc" /* @text 0x2A14 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x328) */

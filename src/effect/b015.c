/*
 * Effect module b015. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x450 fn_65_450 (size 0x554) */
#include "effect/lib/init/fx_motes256_init_p1_n1.inc" /* @text 0x9A4 */
/* @text 0xBC0 fn_65_BC0 (size 0x4A0) */
/* @text 0x1060 fn_65_1060 (size 0x458) */
#include "effect/lib/sprite/fx_sprites64_draw_r1.inc" /* @text 0x14B8 */
#include "effect/lib/grid/fx_grid24_place_r1.inc" /* @text 0x185C */
#include "effect/lib/grid/fx_grid24_draw_r1.inc" /* @text 0x1CF0 */
#include "effect/lib/ring/fx_motes256_step.inc" /* @text 0x21A8 */
#include "effect/lib/ring/fx_motes256b_place.inc" /* @text 0x2790 */
#include "effect/lib/part/fx_part_draw_r1.inc" /* @text 0x2A1C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x420) */

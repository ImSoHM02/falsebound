/*
 * Effect module z039. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x190 _unresolved (size 0x41C) */
/* @text 0x5AC fn_14_5AC (size 0x554) */
#include "effect/lib/init/fx_motes256_init_p1_n1.inc" /* @text 0xB00 */
/* @text 0xD1C fn_14_D1C (size 0x4BC) */
/* @text 0x11D8 fn_14_11D8 (size 0x458) */
#include "effect/lib/sprite/fx_sprites64_draw_r2.inc" /* @text 0x1630 */
/* @text 0x19D4 fn_14_19D4 (size 0x45C) */
/* @text 0x1E30 fn_14_1E30 (size 0x4FC) */
#include "effect/lib/ring/fx_motes256_step.inc" /* @text 0x232C */
#include "effect/lib/ring/fx_motes256b_place.inc" /* @text 0x2914 */
#include "effect/lib/part/fx_part_draw_r1.inc" /* @text 0x2BA0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 fn_14_30 (size 0x160) */

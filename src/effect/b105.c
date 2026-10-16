/*
 * Effect module b105. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb7.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x404 fn_113_404 (size 0x324) */
#include "effect/lib/b7/fx_b7_part_init_b105.inc" /* @text 0x728 */
/* @text 0x944 fn_113_944 (size 0x2E0) */
/* @text 0xC24 fn_113_C24 (size 0x50C) */
/* @text 0x1130 fn_113_1130 (size 0x178) */
/* @text 0x12A8 fn_113_12A8 (size 0x3A0) */
/* @text 0x1648 fn_113_1648 (size 0x348) */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x1990 */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x1A94 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x1E8C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3D4) */

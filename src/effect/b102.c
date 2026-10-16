/*
 * Effect module b102. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x358 fn_112_358 (size 0x5C8) */
/* @text 0x920 fn_112_920 (size 0x978) */
#include "effect/lib/grid/fx_grid24_place_n1.inc" /* @text 0x1298 */
/* @text 0x1734 fn_112_1734 (size 0x558) */
/* @text 0x1C8C fn_112_1C8C (size 0x2CC) */
/* @text 0x1F58 fn_112_1F58 (size 0x378) */
#include "effect/lib/volley/fx_volley_trail_place_r3.inc" /* @text 0x22D0 */
/* @text 0x2530 fn_112_2530 (size 0x378) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x328) */

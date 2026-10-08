/*
 * Effect module b075. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x7FC */
/* @text 0x1A0C fn_201_1A0C (size 0x6EC) */
/* @text 0x20F8 fn_201_20F8 (size 0x82C) */
/* @text 0x2924 fn_201_2924 (size 0x578) */
/* @text 0x2E9C fn_201_2E9C (size 0x61C) */
/* @text 0x34B8 fn_201_34B8 (size 0x51C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x7CC) */

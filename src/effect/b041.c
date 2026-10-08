/*
 * Effect module b041. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xD70 */
/* @text 0x1F80 fn_173_1F80 (size 0x6EC) */
/* @text 0x266C fn_173_266C (size 0x6E0) */
/* @text 0x2D4C fn_173_2D4C (size 0x82C) */
/* @text 0x3578 fn_173_3578 (size 0x578) */
/* @text 0x3AF0 fn_173_3AF0 (size 0x61C) */
/* @text 0x410C fn_173_410C (size 0x7FC) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xD40) */

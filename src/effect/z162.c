/*
 * Effect module z162. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

/* @text 0x7E0 fn_167_7E0 (size 0x3A4) */
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0xB84 */
/* @text 0x1278 fn_167_1278 (size 0x65C) */
/* @text 0x18D4 fn_167_18D4 (size 0x620) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0x7AC) */

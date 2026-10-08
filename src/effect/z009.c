/*
 * Effect module z009. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved (size 0x3E4) */
/* @text 0x554 fn_8_554 (size 0x750) */
/* @text 0xCA4 fn_8_CA4 (size 0x5E8) */
/* @text 0x128C fn_8_128C (size 0x3CC) */
/* @text 0x1658 fn_8_1658 (size 0x6E0) */
/* @text 0x1D38 fn_8_1D38 (size 0x428) */
/* @text 0x2160 fn_8_2160 (size 0x50C) */
/* @text 0x266C fn_8_266C (size 0x210) */
/* @text 0x287C fn_8_287C (size 0x544) */
/* @text 0x2DC0 fn_8_2DC0 (size 0x1D0) */
/* @text 0x2F90 fn_8_2F90 (size 0x33C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r5.inc" /* @text 0x30 */

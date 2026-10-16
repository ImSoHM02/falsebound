/*
 * Effect module b045. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_motes256_init_p4.inc" /* @text 0x3B8 */
/* @text 0x5D8 fn_92_5D8 (size 0x4E0) */
/* @text 0xAB8 fn_92_AB8 (size 0x400) */
/* @text 0xEB8 fn_92_EB8 (size 0x38C) */
/* @text 0x1244 fn_92_1244 (size 0x3D0) */
/* @text 0x1614 fn_92_1614 (size 0x504) */
/* @text 0x1B18 fn_92_1B18 (size 0x51C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x388) */

/*
 * Effect module z298. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x168 _unresolved (size 0x39C) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x504 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x6A0 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x900 */
/* @text 0xC7C fn_49_C7C (size 0x35C) */
/* @text 0xFD8 fn_49_FD8 (size 0x3B8) */
/* @text 0x1390 fn_49_1390 (size 0x1B4) */
/* @text 0x1544 fn_49_1544 (size 0x430) */
/* @text 0x1974 fn_49_1974 (size 0x22C) */
/* @text 0x1BA0 fn_49_1BA0 (size 0x2D8) */
/* @text 0x1E78 fn_49_1E78 (size 0x158) */
/* @text 0x1FD0 fn_49_1FD0 (size 0x378) */
/* @text 0x2348 fn_49_2348 (size 0x258) */
/* @text 0x25A0 fn_49_25A0 (size 0x40C) */
/* @text 0x29AC fn_49_29AC (size 0x240) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */

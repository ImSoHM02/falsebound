/*
 * Effect module b178. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x484 */
/* @text 0x6E4 fn_161_6E4 (size 0x8E0) */
/* @text 0xFC4 fn_161_FC4 (size 0x49C) */
/* @text 0x1460 fn_161_1460 (size 0x3FC) */
#include "effect/lib/funnel/fx_orbit64_draw_n1.inc" /* @text 0x185C */
/* @text 0x1C0C fn_161_1C0C (size 0x218) */
/* @text 0x1E24 fn_161_1E24 (size 0x314) */
/* @text 0x2138 fn_161_2138 (size 0xF8) */
/* @text 0x2230 fn_161_2230 (size 0x31C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg.inc" /* @text 0x4 */
/* @text 0x28 _unresolved (size 0x45C) */

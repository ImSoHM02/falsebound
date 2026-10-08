/*
 * Effect module b122. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3FC fn_124_3FC (size 0x42C) */
/* @text 0x828 fn_124_828 (size 0x5D8) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE00 */
/* @text 0x1060 fn_124_1060 (size 0x4A4) */
#include "effect/lib/ring/fx_motes128_place.inc" /* @text 0x1504 */
/* @text 0x1870 fn_124_1870 (size 0x578) */
#include "effect/lib/ring/fx_motes48_place.inc" /* @text 0x1DE8 */
/* @text 0x2064 fn_124_2064 (size 0x50C) */
/* @text 0x2570 fn_124_2570 (size 0x498) */
/* @text 0x2A08 fn_124_2A08 (size 0x3E8) */
/* @text 0x2DF0 fn_124_2DF0 (size 0x564) */
#include "effect/lib/ring/fx_rings6_place.inc" /* @text 0x3354 */
/* @text 0x35AC fn_124_35AC (size 0x500) */
#include "effect/lib/part/fx_swarm96_place.inc" /* @text 0x3AAC */
#include "effect/lib/ring/fx_strips96_draw.inc" /* @text 0x3C94 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
/* @text 0x4 _epilog (size 0x44) */
/* @text 0x48 _unresolved (size 0x3B4) */

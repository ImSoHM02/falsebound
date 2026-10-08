/*
 * Effect module b004. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x404 fn_55_404 (size 0x424) */
/* @text 0x828 fn_55_828 (size 0x5C8) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xDF0 */
/* @text 0x1050 fn_55_1050 (size 0x4A4) */
#include "effect/lib/ring/fx_motes128_place.inc" /* @text 0x14F4 */
/* @text 0x1860 fn_55_1860 (size 0x578) */
#include "effect/lib/ring/fx_motes48_place.inc" /* @text 0x1DD8 */
/* @text 0x2054 fn_55_2054 (size 0x50C) */
/* @text 0x2560 fn_55_2560 (size 0x498) */
/* @text 0x29F8 fn_55_29F8 (size 0x3E8) */
/* @text 0x2DE0 fn_55_2DE0 (size 0x564) */
#include "effect/lib/ring/fx_rings6_place.inc" /* @text 0x3344 */
/* @text 0x359C fn_55_359C (size 0x500) */
#include "effect/lib/part/fx_swarm96_place.inc" /* @text 0x3A9C */
#include "effect/lib/ring/fx_strips96_draw.inc" /* @text 0x3C84 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x3C4) */

/*
 * Effect module b088. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x4A4 fn_102_4A4 (size 0x42C) */
/* @text 0x8D0 fn_102_8D0 (size 0x5D8) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xEA8 */
/* @text 0x1108 fn_102_1108 (size 0x4A4) */
#include "effect/lib/ring/fx_motes128_place.inc" /* @text 0x15AC */
/* @text 0x1918 fn_102_1918 (size 0x578) */
#include "effect/lib/ring/fx_motes48_place.inc" /* @text 0x1E90 */
/* @text 0x210C fn_102_210C (size 0x50C) */
/* @text 0x2618 fn_102_2618 (size 0x498) */
/* @text 0x2AB0 fn_102_2AB0 (size 0x3E8) */
/* @text 0x2E98 fn_102_2E98 (size 0x564) */
#include "effect/lib/ring/fx_rings6_place.inc" /* @text 0x33FC */
/* @text 0x3654 fn_102_3654 (size 0x500) */
#include "effect/lib/part/fx_swarm96_place.inc" /* @text 0x3B54 */
#include "effect/lib/ring/fx_strips96_draw.inc" /* @text 0x3D3C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* @text 0x48 _unresolved (size 0x45C) */

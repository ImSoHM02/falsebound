/*
 * Effect module b005. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3EC fn_56_3EC (size 0x424) */
/* @text 0x810 fn_56_810 (size 0x5CC) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xDDC */
/* @text 0x103C fn_56_103C (size 0x4A4) */
#include "effect/lib/ring/fx_motes128_place.inc" /* @text 0x14E0 */
/* @text 0x184C fn_56_184C (size 0x578) */
#include "effect/lib/ring/fx_motes48_place.inc" /* @text 0x1DC4 */
/* @text 0x2040 fn_56_2040 (size 0x50C) */
/* @text 0x254C fn_56_254C (size 0x498) */
/* @text 0x29E4 fn_56_29E4 (size 0x3E8) */
/* @text 0x2DCC fn_56_2DCC (size 0x564) */
#include "effect/lib/ring/fx_rings6_place.inc" /* @text 0x3330 */
/* @text 0x3588 fn_56_3588 (size 0x500) */
#include "effect/lib/part/fx_swarm96_place.inc" /* @text 0x3A88 */
#include "effect/lib/ring/fx_strips96_draw.inc" /* @text 0x3C70 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x3AC) */

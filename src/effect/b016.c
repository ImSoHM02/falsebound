/*
 * Effect module b016. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3FC fn_66_3FC (size 0x42C) */
/* @text 0x828 fn_66_828 (size 0x5D4) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xDFC */
/* @text 0x105C fn_66_105C (size 0x4A4) */
#include "effect/lib/ring/fx_motes128_place.inc" /* @text 0x1500 */
/* @text 0x186C fn_66_186C (size 0x578) */
#include "effect/lib/ring/fx_motes48_place.inc" /* @text 0x1DE4 */
/* @text 0x2060 fn_66_2060 (size 0x50C) */
/* @text 0x256C fn_66_256C (size 0x498) */
/* @text 0x2A04 fn_66_2A04 (size 0x3E8) */
/* @text 0x2DEC fn_66_2DEC (size 0x564) */
#include "effect/lib/ring/fx_rings6_place.inc" /* @text 0x3350 */
/* @text 0x35A8 fn_66_35A8 (size 0x500) */
#include "effect/lib/part/fx_swarm96_place.inc" /* @text 0x3AA8 */
#include "effect/lib/ring/fx_strips96_draw.inc" /* @text 0x3C90 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* @text 0x48 _unresolved (size 0x3B4) */

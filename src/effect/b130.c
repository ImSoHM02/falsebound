/*
 * Effect module b130. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x600 fn_132_600 (size 0x1E8) */
/* @text 0x7E8 fn_132_7E8 (size 0x7B0) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF98 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1134 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x13C8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1628 */
/* @text 0x19A4 fn_132_19A4 (size 0xB9C) */
#include "effect/lib/funnel/fx_funnel_rings2_r2.inc" /* @text 0x2540 */
/* @text 0x276C fn_132_276C (size 0x48C) */
#include "effect/lib/ring/fx_lattice9_place.inc" /* @text 0x2BF8 */
#include "effect/lib/funnel/fx_fnband_draw_n1.inc" /* @text 0x2DC4 */
#include "effect/lib/funnel/fx_funnel_line_r2.inc" /* @text 0x3354 */
#include "effect/lib/funnel/fx_fnline_draw_n1.inc" /* @text 0x35AC */
#include "effect/lib/ring/fx_shells2_place_r1.inc" /* @text 0x38F8 */
/* @text 0x3B28 fn_132_3B28 (size 0x3CC) */
#include "effect/lib/funnel/fx_funnel_lattice_r2.inc" /* @text 0x3EF4 */
#include "effect/lib/funnel/fx_lattice5_draw_r3.inc" /* @text 0x4114 */
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x4440 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x5D0) */

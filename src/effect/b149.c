/*
 * Effect module b149. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x5E0 fn_145_5E0 (size 0x1E8) */
/* @text 0x7C8 fn_145_7C8 (size 0x7A8) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF70 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x110C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x13A0 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1600 */
/* @text 0x197C fn_145_197C (size 0xB9C) */
#include "effect/lib/funnel/fx_funnel_rings2_r2.inc" /* @text 0x2518 */
/* @text 0x2744 fn_145_2744 (size 0x48C) */
#include "effect/lib/ring/fx_lattice9_place.inc" /* @text 0x2BD0 */
/* @text 0x2D9C fn_145_2D9C (size 0x590) */
#include "effect/lib/funnel/fx_funnel_line_r2.inc" /* @text 0x332C */
#include "effect/lib/funnel/fx_fnline_draw_n1.inc" /* @text 0x3584 */
#include "effect/lib/ring/fx_shells2_place_r1.inc" /* @text 0x38D0 */
#include "effect/lib/funnel/fx_fnhelix_draw_n3_r1.inc" /* @text 0x3B00 */
#include "effect/lib/funnel/fx_funnel_lattice_r2.inc" /* @text 0x3ECC */
#include "effect/lib/funnel/fx_lattice5_draw_r3.inc" /* @text 0x40EC */
/* @text 0x4418 fn_145_4418 (size 0x84C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x5B0) */

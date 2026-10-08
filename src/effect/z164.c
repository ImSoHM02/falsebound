/*
 * Effect module z164. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x1B4 _unresolved (size 0x488) */
/* @text 0x63C fn_36_63C (size 0x620) */
/* @text 0xC5C fn_36_C5C (size 0x490) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10EC */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1288 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x151C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x177C */
/* @text 0x1AF8 fn_36_1AF8 (size 0xA74) */
#include "effect/lib/ring/fx_rings2_place.inc" /* @text 0x256C */
/* @text 0x2798 fn_36_2798 (size 0x41C) */
#include "effect/lib/funnel/fx_grid9_place.inc" /* @text 0x2BB4 */
#include "effect/lib/funnel/fx_fnband_draw_r1.inc" /* @text 0x2D80 */
#include "effect/lib/prim/fx_line9_place.inc" /* @text 0x332C */
#include "effect/lib/funnel/fx_fnline_draw_n3.inc" /* @text 0x3584 */
#include "effect/lib/funnel/fx_funnel_helix2_r1.inc" /* @text 0x3908 */
#include "effect/lib/funnel/fx_fnhelix_draw_r1.inc" /* @text 0x3B18 */
#include "effect/lib/ring/fx_lattice5_place.inc" /* @text 0x3EB8 */
#include "effect/lib/ring/fx_bands5_draw.inc" /* @text 0x40D8 */
/* @text 0x4404 fn_36_4404 (size 0x630) */
/* @text 0x4A34 fn_36_4A34 (size 0x388) */
/* @text 0x4DBC fn_36_4DBC (size 0x314) */
/* @text 0x50D0 fn_36_50D0 (size 0x2F8) */
/* @text 0x53C8 fn_36_53C8 (size 0x4F0) */
/* @text 0x58B8 fn_36_58B8 (size 0x388) */
/* @text 0x5C40 fn_36_5C40 (size 0x3B4) */
/* @text 0x5FF4 fn_36_5FF4 (size 0x278) */
/* @text 0x626C fn_36_626C (size 0x330) */
/* @text 0x659C fn_36_659C (size 0x1F8) */
/* @text 0x6794 fn_36_6794 (size 0x198) */
/* @text 0x692C fn_36_692C (size 0x1D0) */
/* @text 0x6AFC fn_36_6AFC (size 0x2F8) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
/* @text 0x38 fn_36_38 (size 0x17C) */

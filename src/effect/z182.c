/*
 * Effect module z182. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x1B4 _unresolved (size 0x488) */
/* @text 0x63C fn_39_63C (size 0x620) */
/* @text 0xC5C fn_39_C5C (size 0x444) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10A0 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x123C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x14D0 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1730 */
/* @text 0x1AAC fn_39_1AAC (size 0xA74) */
#include "effect/lib/ring/fx_rings2_place.inc" /* @text 0x2520 */
/* @text 0x274C fn_39_274C (size 0x41C) */
#include "effect/lib/funnel/fx_grid9_place.inc" /* @text 0x2B68 */
#include "effect/lib/funnel/fx_fnband_draw_r1.inc" /* @text 0x2D34 */
#include "effect/lib/prim/fx_line9_place.inc" /* @text 0x32E0 */
#include "effect/lib/funnel/fx_fnline_draw_n3.inc" /* @text 0x3538 */
#include "effect/lib/funnel/fx_funnel_helix2_r1.inc" /* @text 0x38BC */
#include "effect/lib/funnel/fx_fnhelix_draw_r1.inc" /* @text 0x3ACC */
#include "effect/lib/ring/fx_lattice5_place.inc" /* @text 0x3E6C */
#include "effect/lib/ring/fx_bands5_draw.inc" /* @text 0x408C */
/* @text 0x43B8 fn_39_43B8 (size 0x630) */
/* @text 0x49E8 fn_39_49E8 (size 0x388) */
/* @text 0x4D70 fn_39_4D70 (size 0x314) */
/* @text 0x5084 fn_39_5084 (size 0x2E4) */
/* @text 0x5368 fn_39_5368 (size 0x4F0) */
/* @text 0x5858 fn_39_5858 (size 0x388) */
/* @text 0x5BE0 fn_39_5BE0 (size 0x3B4) */
/* @text 0x5F94 fn_39_5F94 (size 0x27C) */
/* @text 0x6210 fn_39_6210 (size 0x330) */
/* @text 0x6540 fn_39_6540 (size 0x1F8) */
/* @text 0x6738 fn_39_6738 (size 0x198) */
/* @text 0x68D0 fn_39_68D0 (size 0x1D0) */
/* @text 0x6AA0 fn_39_6AA0 (size 0x2F8) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
/* @text 0x38 fn_39_38 (size 0x17C) */

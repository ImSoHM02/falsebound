/*
 * Effect module z163. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x168 _unresolved (size 0x5A0) */
/* @text 0x708 fn_35_708 (size 0x924) */
#include "effect/lib/misc/fx_init_tex23.inc" /* @text 0x102C */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10E4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1280 */
/* @text 0x14E0 fn_35_14E0 (size 0x3D4) */
/* @text 0x18B4 fn_35_18B4 (size 0xD60) */
/* @text 0x2614 fn_35_2614 (size 0x394) */
/* @text 0x29A8 fn_35_29A8 (size 0x3CC) */
#include "effect/lib/ring/fx_rings2x2b_place_n1.inc" /* @text 0x2D74 */
/* @text 0x2F34 fn_35_2F34 (size 0x4D8) */
/* @text 0x340C fn_35_340C (size 0x428) */
/* @text 0x3834 fn_35_3834 (size 0x594) */
#include "effect/lib/orb/fx_helix64b_place_n1.inc" /* @text 0x3DC8 */
#include "effect/lib/orb/fx_helix64b_draw_r5.inc" /* @text 0x401C */
#include "effect/lib/wave/fx_wave_shape_n1.inc" /* @text 0x4330 */
#include "effect/lib/ring/fx_halo33_draw_r7.inc" /* @text 0x44F4 */
/* @text 0x4800 fn_35_4800 (size 0x464) */
#include "effect/lib/trail/fx_streams80_draw_r2.inc" /* @text 0x4C64 */
/* @text 0x5004 fn_35_5004 (size 0x280) */
/* @text 0x5284 fn_35_5284 (size 0x4B8) */
/* @text 0x573C fn_35_573C (size 0x11C) */
/* @text 0x5858 fn_35_5858 (size 0x3C8) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */

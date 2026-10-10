/*
 * Effect module z181. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x168 _unresolved (size 0x5A0) */
/* @text 0x708 fn_38_708 (size 0x920) */
#include "effect/lib/misc/fx_init_tex23.inc" /* @text 0x1028 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10E0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x127C */
/* @text 0x14DC fn_38_14DC (size 0x3D4) */
/* @text 0x18B0 fn_38_18B0 (size 0xD60) */
/* @text 0x2610 fn_38_2610 (size 0x394) */
/* @text 0x29A4 fn_38_29A4 (size 0x3CC) */
#include "effect/lib/ring/fx_rings2x2b_place_n1.inc" /* @text 0x2D70 */
/* @text 0x2F30 fn_38_2F30 (size 0x4D8) */
/* @text 0x3408 fn_38_3408 (size 0x428) */
/* @text 0x3830 fn_38_3830 (size 0x594) */
#include "effect/lib/orb/fx_helix64b_place_n1.inc" /* @text 0x3DC4 */
#include "effect/lib/orb/fx_helix64b_draw_r5.inc" /* @text 0x4018 */
#include "effect/lib/wave/fx_wave_shape_n1.inc" /* @text 0x432C */
#include "effect/lib/ring/fx_halo33_draw_r7.inc" /* @text 0x44F0 */
/* @text 0x47FC fn_38_47FC (size 0x464) */
#include "effect/lib/trail/fx_streams80_draw_r2.inc" /* @text 0x4C60 */
/* @text 0x5000 fn_38_5000 (size 0x280) */
/* @text 0x5280 fn_38_5280 (size 0x4B8) */
/* @text 0x5738 fn_38_5738 (size 0x11C) */
/* @text 0x5854 fn_38_5854 (size 0x3C8) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */

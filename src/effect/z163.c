/*
 * Effect module z163. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxslf.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x168 _unresolved (size 0x5A0): after fx_collect_targets_v below */
/* @text 0x708 fn_35_708: fx_slf_init, after _unresolved below */
#include "effect/lib/slf/fx_slf_init_dead.inc"
#include "effect/lib/misc/fx_init_tex23.inc" /* @text 0x102C */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x10E4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1280 */
#include "effect/lib/prim/fx_quad_screen_uvc.inc" /* @text 0x14E0 */
#include "effect/lib/slf/fx_slf_update.inc" /* @text 0x18B4 */
#include "effect/lib/slf/fx_orbit64e_place_slf.inc" /* @text 0x2614 */
#include "effect/lib/slf/fx_orbit64e_draw_slf.inc" /* @text 0x29A8 */
#include "effect/lib/ring/fx_rings2x2b_place_n1.inc" /* @text 0x2D74 */
#include "effect/lib/slf/fx_rings2x2_draw_slf.inc" /* @text 0x2F34 */
#include "effect/lib/slf/fx_strands40_place_slf.inc" /* @text 0x340C */
#include "effect/lib/slf/fx_streams40_draw_slf.inc" /* @text 0x3834 */
#include "effect/lib/orb/fx_helix64b_place_n1.inc" /* @text 0x3DC8 */
#include "effect/lib/orb/fx_helix64b_draw_r5.inc" /* @text 0x401C */
#include "effect/lib/wave/fx_wave_shape_n1.inc" /* @text 0x4330 */
#include "effect/lib/ring/fx_halo33_draw_r7.inc" /* @text 0x44F4 */
#include "effect/lib/slf/fx_streams48_place_slf.inc" /* @text 0x4800 */
#include "effect/lib/trail/fx_streams80_draw_r2.inc" /* @text 0x4C64 */
#include "effect/lib/slf/fx_discs10_place_slf.inc" /* @text 0x5004 */
#include "effect/lib/slf/fx_discs10_draw_slf.inc" /* @text 0x5284 */
#include "effect/lib/slf/fx_slf_disc_dead.inc"
#include "effect/lib/slf/fx_slf_halo_place.inc" /* @text 0x573C */
#include "effect/lib/slf/fx_slf_halo_draw.inc" /* @text 0x5858 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif

/* The start is defined after _unresolved; declared here so that it goes into .init with the entry points. */
static s32 fx_slf_init(FxSlfCtl* ctl, s32 cmd, FxSlfWork* w);

#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */
#include "effect/lib/slf/slf_unresolved.inc" /* @text 0x168 */
#include "effect/lib/slf/fx_slf_init.inc" /* @text 0x708 */

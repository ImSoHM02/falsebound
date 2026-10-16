/*
 * Effect module z132. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x17C _unresolved (size 0x458) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x5D4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x770 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x9D0 */
/* @text 0xD4C fn_30_D4C (size 0x904) */
/* @text 0x1650 fn_30_1650 (size 0x1010) */
#include "effect/lib/orb/fx_disc_tables_place_r2.inc" /* @text 0x2660 */
#include "effect/lib/mb/fx_mb_draw_r3.inc" /* @text 0x293C */
#include "effect/lib/orb/fx_model8_mtx_r6.inc" /* @text 0x2ED4 */
#include "effect/lib/funnel/fx_fnscreen_draw_r3.inc" /* @text 0x31FC */
#include "effect/lib/funnel/fx_orbit64b_place_r4.inc" /* @text 0x3564 */
/* @text 0x39B8 fn_30_39B8 (size 0x39C) */
#include "effect/lib/ring/fx_band2b_place_r1.inc" /* @text 0x3D54 */
#include "effect/lib/ring/fx_disc_draw_r2.inc" /* @text 0x3EA4 */
/* @text 0x4228 fn_30_4228 (size 0x434) */
/* @text 0x465C fn_30_465C (size 0x5A8) */
/* @text 0x4C04 fn_30_4C04 (size 0x3FC) */
/* @text 0x5000 fn_30_5000 (size 0x914) */
#include "effect/lib/funnel/fx_orbit64c_place_r3.inc" /* @text 0x5914 */
/* @text 0x5D08 fn_30_5D08 (size 0x3E0) */
/* @text 0x60E8 fn_30_60E8 (size 0x420) */
/* @text 0x6508 fn_30_6508 (size 0x59C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_n2.inc" /* @text 0x40 */

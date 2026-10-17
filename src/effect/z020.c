/*
 * Effect module z020. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x2EC _unresolved (size 0x694) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x980 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xB1C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xD7C */
/* @text 0x10F8 fn_10_10F8 (size 0xC64) */
/* @text 0x1D5C fn_10_1D5C (size 0x2FC) */
/* @text 0x2058 fn_10_2058 (size 0x1074) */
/* @text 0x30CC fn_10_30CC (size 0x2A8) */
/* @text 0x3374 fn_10_3374 (size 0x560) */
#include "effect/lib/orb/fx_model8_mtx_r5.inc" /* @text 0x38D4 */
#include "effect/lib/orb/fx_model8_draw_z020.inc" /* @text 0x3BFC */
/* @text 0x3F38 fn_10_3F38 (size 0x3CC) */
#include "effect/lib/scr80/fx_scr80_orbit_draw_z020.inc" /* @text 0x4304 */
#include "effect/lib/ring/fx_rings2_pair_place.inc" /* @text 0x46A0 */
/* @text 0x47FC fn_10_47FC (size 0x43C) */
/* @text 0x4C38 fn_10_4C38 (size 0x2D0) */
/* @text 0x4F08 fn_10_4F08 (size 0x6EC) */
/* @text 0x55F4 fn_10_55F4 (size 0x74C) */
#include "effect/lib/scr80/fx_scr80_swarm_place_z020a.inc" /* @text 0x5D40 */
/* @text 0x602C fn_10_602C (size 0x464) */
#include "effect/lib/ring/fx_sphere32_place_r2.inc" /* @text 0x6490 */
#include "effect/lib/ch125/fx_ch125_rays_draw_z020.inc" /* @text 0x6684 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* @text 0x48 fn_10_48 (size 0x2A4) */

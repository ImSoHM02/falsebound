/*
 * Effect module b023. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x400 fn_73_400 (size 0x92C) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xD2C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xEC8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1128 */
/* @text 0x14A4 fn_73_14A4 (size 0xCEC) */
#include "effect/lib/orb/fx_disc_tables_place_r1.inc" /* @text 0x2190 */
#include "effect/lib/scr/fx_scrgrid_draw_r1.inc" /* @text 0x246C */
#include "effect/lib/orb/fx_model8_mtx_r2.inc" /* @text 0x2A14 */
#include "effect/lib/orb/fx_model8_draw_r1.inc" /* @text 0x2D3C */
/* @text 0x30AC fn_73_30AC (size 0x210) */
#include "effect/lib/orb/fx_orbs256_draw_n2.inc" /* @text 0x32BC */
#include "effect/lib/scr9/fx_scr9_place_r1.inc" /* @text 0x366C */
/* @text 0x3990 fn_73_3990 (size 0x240) */
/* @text 0x3BD0 fn_73_3BD0 (size 0x3A8) */
#include "effect/lib/funnel/fx_orbit64b_place_r1.inc" /* @text 0x3F78 */
#include "effect/lib/funnel/fx_orbit64b_draw_r1.inc" /* @text 0x43CC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3D0) */

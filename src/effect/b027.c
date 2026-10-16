/*
 * Effect module b027. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxscr80.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/scr80/fx_scr80_init_p1.inc" /* @text 0x4E4 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF14 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x10B0 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1310 */
#include "effect/lib/scr80/fx_scr80_step.inc" /* @text 0x168C */
#include "effect/lib/orb/fx_disc_tables_place.inc" /* @text 0x22C8 */
#include "effect/lib/mb/fx_mb_draw_r2.inc" /* @text 0x25A4 */
#include "effect/lib/orb/fx_model8_mtx_r3.inc" /* @text 0x2B3C */
#include "effect/lib/funnel/fx_fnscreen_draw_r2.inc" /* @text 0x2E64 */
#include "effect/lib/part/fx_swarm128_place_r1.inc" /* @text 0x31CC */
#include "effect/lib/part/fx_swarm128_draw_r2.inc" /* @text 0x3414 */
#include "effect/lib/funnel/fx_orbit64b_place_r2.inc" /* @text 0x3840 */
#include "effect/lib/scr80/fx_scr80_orbit_draw.inc" /* @text 0x3C94 */
#include "effect/lib/orb/fx_helix64_place.inc" /* @text 0x4030 */
#include "effect/lib/scr80/fx_scr80_helix_draw.inc" /* @text 0x423C */
#include "effect/lib/wave/fx_wave_pair.inc" /* @text 0x4534 */
#include "effect/lib/ring/fx_disc_draw.inc" /* @text 0x4684 */
#include "effect/lib/scr80/fx_scr80_swarm_place.inc" /* @text 0x4A08 */
#include "effect/lib/sprite/fx_sparks128_draw.inc" /* @text 0x4CBC */
/* @text 0x4FC8 fn_77_4FC8 (size 0x420) */
/* @text 0x53E8 fn_77_53E8 (size 0x2B0) */
/* @text 0x5698 fn_77_5698 (size 0x3CC) */
/* @text 0x5A64 fn_77_5A64 (size 0x6E0) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
/* @text 0x38 _unresolved (size 0x4AC) */

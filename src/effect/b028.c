/*
 * Effect module b028. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x43C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x5D8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x838 */
/* @text 0xBB4 fn_78_BB4 (size 0xA28) */
/* @text 0x15DC fn_78_15DC (size 0xC3C) */
#include "effect/lib/orb/fx_disc_tables_place.inc" /* @text 0x2218 */
#include "effect/lib/mb/fx_mb_draw_r2.inc" /* @text 0x24F4 */
#include "effect/lib/orb/fx_model8_mtx_r3.inc" /* @text 0x2A8C */
#include "effect/lib/funnel/fx_fnscreen_draw_r2.inc" /* @text 0x2DB4 */
#include "effect/lib/part/fx_swarm128_place_r1.inc" /* @text 0x311C */
#include "effect/lib/part/fx_swarm128_draw_r2.inc" /* @text 0x3364 */
#include "effect/lib/funnel/fx_orbit64b_place_r2.inc" /* @text 0x3790 */
/* @text 0x3BE4 fn_78_3BE4 (size 0x39C) */
#include "effect/lib/orb/fx_helix64_place.inc" /* @text 0x3F80 */
/* @text 0x418C fn_78_418C (size 0x2F8) */
#include "effect/lib/wave/fx_wave_pair.inc" /* @text 0x4484 */
#include "effect/lib/ring/fx_disc_draw.inc" /* @text 0x45D4 */
/* @text 0x4958 fn_78_4958 (size 0x2B4) */
#include "effect/lib/sprite/fx_sparks128_draw.inc" /* @text 0x4C0C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x40C) */

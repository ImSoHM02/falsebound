/*
 * Effect module z069. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x384) */
#include "effect/lib/init/fx_ten_init.inc" /* @text 0x4E4 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x6DC */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0x878 */
/* @text 0xC00 fn_21_C00 (size 0x810) */
/* @text 0x1410 fn_21_1410 (size 0x9E4) */
/* @text 0x1DF4 fn_21_1DF4 (size 0x490) */
/* @text 0x2284 fn_21_2284 (size 0x668) */
/* @text 0x28EC fn_21_28EC (size 0x2E8) */
/* @text 0x2BD4 fn_21_2BD4 (size 0x350) */
#include "effect/lib/ring/fx_cyls16_place_r1.inc" /* @text 0x2F24 */
/* @text 0x31C4 fn_21_31C4 (size 0x284) */
#include "effect/lib/ring/fx_pairs160_place_r2.inc" /* @text 0x3448 */
/* @text 0x35F8 fn_21_35F8 (size 0x500) */
#include "effect/lib/orb/fx_orbrings16_place_z069.inc" /* @text 0x3AF8 */
#include "effect/lib/orb/fx_orbs100_draw_r1.inc" /* @text 0x3DC4 */
/* @text 0x410C fn_21_410C (size 0x378) */
/* @text 0x4484 fn_21_4484 (size 0x48C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

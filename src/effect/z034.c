/*
 * Effect module z034. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxslf.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x170 _unresolved (size 0x3DC) */
/* @text 0x54C fn_12_54C (size 0x94C) */
#include "effect/lib/init/fx_fade_init_p1.inc" /* @text 0xE98 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF38 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x10D4 */
#include "effect/lib/prim/fx_quad_screen_uvc.inc" /* @text 0x1334 */
/* @text 0x1708 fn_12_1708 (size 0xAB4) */
/* @text 0x21BC fn_12_21BC (size 0x300) */
#include "effect/lib/ring/fx_chain_draw_r2.inc" /* @text 0x24BC */
/* @text 0x2B04 fn_12_2B04 (size 0x294) */
/* @text 0x2D98 fn_12_2D98 (size 0x3D4) */
/* @text 0x316C fn_12_316C (size 0x210) */
/* @text 0x337C fn_12_337C (size 0x708) */
#include "effect/lib/ring/fx_grid4x96_place_r2.inc" /* @text 0x3A84 */
#include "effect/lib/ring/fx_grid4x96_draw_r2.inc" /* @text 0x3C90 */
/* @text 0x40F8 fn_12_40F8 (size 0x188) */
/* @text 0x4280 fn_12_4280 (size 0x108) */
/* @text 0x4388 fn_12_4388 (size 0x36C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r1.inc" /* @text 0x30 */

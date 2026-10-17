/*
 * Effect module z042. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x474) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x5D4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x770 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xAEC */
/* @text 0xE74 fn_15_E74 (size 0x5C0) */
/* @text 0x1434 fn_15_1434 (size 0x6B0) */
/* @text 0x1AE4 fn_15_1AE4 (size 0x774) */
/* @text 0x2258 fn_15_2258 (size 0x61C) */
/* @text 0x2874 fn_15_2874 (size 0x1D4) */
/* @text 0x2A48 fn_15_2A48 (size 0x6EC) */
/* @text 0x3134 fn_15_3134 (size 0x23C) */
/* @text 0x3370 fn_15_3370 (size 0x3FC) */
/* @text 0x376C fn_15_376C (size 0x18C) */
/* @text 0x38F8 fn_15_38F8 (size 0x35C) */
/* @text 0x3C54 fn_15_3C54 (size 0x44C) */
#include "effect/lib/vz/fx_vz069_water_draw_z042.inc" /* @text 0x40A0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

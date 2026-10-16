/*
 * Effect module b010. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb7.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3E8 fn_61_3E8 (size 0x21C) */
/* @text 0x604 fn_61_604 (size 0x314) */
/* @text 0x918 fn_61_918 (size 0x500) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE18 */
#include "effect/lib/b7/fx_b7_a_update.inc" /* @text 0x1078 */
#include "effect/lib/b7/fx_b7_disc_place.inc" /* @text 0x15B8 */
#include "effect/lib/b7/fx_b7_disc_draw.inc" /* @text 0x1804 */
#include "effect/lib/b7/fx_b7_rings_place.inc" /* @text 0x1C10 */
#include "effect/lib/b7/fx_b7_rings_draw.inc" /* @text 0x20F0 */
#include "effect/lib/b7/fx_b7_band_place.inc" /* @text 0x2864 */
#include "effect/lib/b7/fx_b7_band_draw.inc" /* @text 0x2AB8 */
/* @text 0x2EE8 fn_61_2EE8 (size 0x3E8) */
/* @text 0x32D0 fn_61_32D0 (size 0x464) */
/* @text 0x3734 fn_61_3734 (size 0x5A8) */
/* @text 0x3CDC fn_61_3CDC (size 0x318) */
/* @text 0x3FF4 fn_61_3FF4 (size 0x574) */
/* @text 0x4568 fn_61_4568 (size 0x2F8) */
/* @text 0x4860 fn_61_4860 (size 0x33C) */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4B9C */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4CA0 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x5098 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x3A8) */

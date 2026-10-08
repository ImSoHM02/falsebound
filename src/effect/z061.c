/*
 * Effect module z061. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x3AC) */
/* @text 0x50C fn_18_50C (size 0x1F8) */
#include "effect/lib/line/fx_line_quads.inc" /* @text 0x704 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xB08 */
/* @text 0xD68 fn_18_D68 (size 0x854) */
/* @text 0x15BC fn_18_15BC (size 0xC64) */
/* @text 0x2220 fn_18_2220 (size 0x318) */
/* @text 0x2538 fn_18_2538 (size 0x470) */
/* @text 0x29A8 fn_18_29A8 (size 0x22C) */
/* @text 0x2BD4 fn_18_2BD4 (size 0x430) */
/* @text 0x3004 fn_18_3004 (size 0x2C8) */
/* @text 0x32CC fn_18_32CC (size 0x33C) */
/* @text 0x3608 fn_18_3608 (size 0x2D8) */
/* @text 0x38E0 fn_18_38E0 (size 0x368) */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x3C48 */
/* @text 0x3D5C fn_18_3D5C (size 0x3E4) */
/* @text 0x4140 fn_18_4140 (size 0x1EC) */
/* @text 0x432C fn_18_432C (size 0x314) */
/* @text 0x4640 fn_18_4640 (size 0x1C4) */
/* @text 0x4804 fn_18_4804 (size 0x30C) */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x4B10 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4CA8 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4E64 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 fn_18_30 (size 0x130) */

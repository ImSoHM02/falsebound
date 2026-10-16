/*
 * Effect module b017. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x448 fn_67_448 (size 0x1FC) */

#define FXTI_NAME fn_67_448
#define FXTI_SPREAD 0x4B00
#define FXTI_BASE 0x400
#define FXTI_SPEED 0x14
#define FXTI_RADIUS 32.0f
#define FXTI_WIDTH 0.8f
#define FXTI_K32C 0.3f
#define FXTI_STEP 0xB00
#define FXTI_COL_A0 0xFF
#define FXTI_COL_A1 0x80
#define FXTI_COL_A2 0x40
#define FXTI_COL_B0 0x80
#define FXTI_COL_B1 0x20
#define FXTI_COL_B2 0x10
#include "effect/lib/trail/fx_trail_init.inc"

/* @text 0x644 fn_67_644 (size 0x324) */
/* @text 0x968 fn_67_968 (size 0x234) */
#include "effect/lib/line/fx_line_quads.inc" /* @text 0xB9C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xFA0 */
/* @text 0x1200 fn_67_1200 (size 0xB68) */
/* @text 0x1D68 fn_67_1D68 (size 0x140) */
/* @text 0x1EA8 fn_67_1EA8 (size 0x41C) */
/* @text 0x22C4 fn_67_22C4 (size 0x170) */
#include "effect/lib/rite/fx_rite_b_draw_r1.inc" /* @text 0x2434 */
/* @text 0x283C fn_67_283C (size 0x230) */
#include "effect/lib/rite/fx_rite_w_draw_r1.inc" /* @text 0x2A6C */
#include "effect/lib/ring/fx_halo33_place_r1.inc" /* @text 0x2DD0 */
#include "effect/lib/ring/fx_halo33_draw_n4.inc" /* @text 0x2F94 */
/* @text 0x3298 fn_67_3298 (size 0x194) */
#include "effect/lib/trail/fx_trails_place_r1.inc" /* @text 0x342C */
/* @text 0x35E8 fn_67_35E8 (size 0x574) */
/* @text 0x3B5C fn_67_3B5C (size 0x458) */
/* @text 0x3FB4 fn_67_3FB4 (size 0x1C0) */
/* @text 0x4174 fn_67_4174 (size 0x598) */
/* @text 0x470C fn_67_470C (size 0x228) */
/* @text 0x4934 fn_67_4934 (size 0x5C8) */
/* @text 0x4EFC fn_67_4EFC (size 0x234) */
/* @text 0x5130 fn_67_5130 (size 0x4BC) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x418) */

/*
 * Effect module b128. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x548 fn_130_548 (size 0x664) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xBAC */
/* @text 0xE0C fn_130_E0C (size 0x970) */
/* @text 0x177C fn_130_177C (size 0x2D0) */
/* @text 0x1A4C fn_130_1A4C (size 0x554) */
/* @text 0x1FA0 fn_130_1FA0 (size 0x260) */
/* @text 0x2200 fn_130_2200 (size 0x364) */
/* @text 0x2564 fn_130_2564 (size 0x218) */
#include "effect/lib/ring/fx_pairs128_draw_r8.inc" /* @text 0x277C */
#include "effect/lib/ring/fx_motes96_place_r1.inc" /* @text 0x2B44 */
#include "effect/lib/orb/fx_orbs3_draw_r3.inc" /* @text 0x2D64 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x508) */

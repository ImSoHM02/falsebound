/*
 * Effect module b022. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x388 fn_72_388 (size 0x1F8) */

#define FXTI_NAME fn_72_388
#define FXTI_SPREAD 0x5000
#define FXTI_BASE 0x200
#define FXTI_SPEED 0x28
#define FXTI_RADIUS 24.0f
#define FXTI_WIDTH 0.8f
#define FXTI_K32C 0.3f
#define FXTI_STEP 0x400
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x60
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x60
#define FXTI_COL_B2 0x80
#include "effect/lib/trail/fx_trail_init_b022.inc"

/* @text 0x580 fn_72_580 (size 0x7CC) */
#include "effect/lib/line/fx_line_quads.inc" /* @text 0xD4C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1150 */
/* @text 0x13B0 fn_72_13B0 (size 0x9B0) */
/* @text 0x1D60 fn_72_1D60 (size 0x1B0) */
#include "effect/lib/rite/fx_rite_u_draw_r1.inc" /* @text 0x1F10 */
/* @text 0x24A4 fn_72_24A4 (size 0x27C) */
/* @text 0x2720 fn_72_2720 (size 0x588) */
/* @text 0x2CA8 fn_72_2CA8 (size 0x270) */
/* @text 0x2F18 fn_72_2F18 (size 0x45C) */
/* @text 0x3374 fn_72_3374 (size 0x264) */
/* @text 0x35D8 fn_72_35D8 (size 0x330) */
/* @text 0x3908 fn_72_3908 (size 0x1C4) */
/* @text 0x3ACC fn_72_3ACC (size 0x39C) */
/* @text 0x3E68 fn_72_3E68 (size 0x24C) */
#include "effect/lib/funnel/fx_lattice5_draw_r2.inc" /* @text 0x40B4 */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x43E0 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4578 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4734 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x358) */

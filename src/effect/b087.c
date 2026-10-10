/*
 * Effect module b087. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/rite/fx_rite_init.inc" /* @text 0x410 */
/* @text 0x910 fn_101_910 (size 0x1F8) */

#define FXTI_NAME fn_101_910
#define FXTI_SPREAD 0x5800
#define FXTI_BASE 0x100
#define FXTI_SPEED 0x64
#define FXTI_RADIUS 32.0f
#define FXTI_WIDTH 0.8f
#define FXTI_K32C 0.3f
#define FXTI_STEP 0x600
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x40
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x40
#define FXTI_COL_B2 0x80
#include "effect/lib/trail/fx_trail_init.inc"

#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0xB08 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD9C */
#include "effect/lib/rite/fx_rite_update.inc" /* @text 0xFFC */
#include "effect/lib/rite/fx_rite_u_place.inc" /* @text 0x1CF4 */
#include "effect/lib/rite/fx_rite_u_draw.inc" /* @text 0x1E54 */
#include "effect/lib/rite/fx_rite_l_place.inc" /* @text 0x23E8 */
#include "effect/lib/rite/fx_rite_l_draw.inc" /* @text 0x2590 */
#include "effect/lib/rite/fx_rite_b_place.inc" /* @text 0x28F4 */
#include "effect/lib/rite/fx_rite_b_draw.inc" /* @text 0x2AF8 */
#include "effect/lib/rite/fx_rite_v_place.inc" /* @text 0x2F00 */
#include "effect/lib/rite/fx_rite_v_draw.inc" /* @text 0x30D8 */
#include "effect/lib/rite/fx_rite_w_place.inc" /* @text 0x3470 */
#include "effect/lib/rite/fx_rite_w_draw.inc" /* @text 0x3698 */
#include "effect/lib/rite/fx_rite_h_place.inc" /* @text 0x39FC */
#include "effect/lib/rite/fx_rite_h_draw.inc" /* @text 0x3C48 */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3F88 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4120 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x42DC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3E0) */

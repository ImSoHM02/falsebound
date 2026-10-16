/*
 * Effect module b152. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3EC fn_148_3EC (size 0x1F8) */

#define FXTI_NAME fn_148_3EC
#define FXTI_SPREAD 0x5800
#define FXTI_BASE 0x200
#define FXTI_SPEED 0x50
#define FXTI_RADIUS 16.0f
#define FXTI_WIDTH 0.4f
#define FXTI_K32C 0.2f
#define FXTI_STEP 0x600
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x40
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x40
#define FXTI_COL_B2 0x80
#include "effect/lib/trail/fx_trail_init.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x5E4 */
/* @text 0x844 fn_148_844 (size 0x984) */
/* @text 0x11C8 fn_148_11C8 (size 0xA04) */
/* @text 0x1BCC fn_148_1BCC (size 0x154) */
/* @text 0x1D20 fn_148_1D20 (size 0x5C8) */
/* @text 0x22E8 fn_148_22E8 (size 0x124) */
/* @text 0x240C fn_148_240C (size 0x20C) */
/* @text 0x2618 fn_148_2618 (size 0x50C) */
#include "effect/lib/rite/fx_rite_v_place_r1.inc" /* @text 0x2B24 */
/* @text 0x2CFC fn_148_2CFC (size 0x3B0) */
/* @text 0x30AC fn_148_30AC (size 0x1D8) */
/* @text 0x3284 fn_148_3284 (size 0x364) */
#include "effect/lib/funnel/fx_funnel_lattice_r3.inc" /* @text 0x35E8 */
/* @text 0x3808 fn_148_3808 (size 0x350) */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3B58 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x3CF0 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x3EAC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3BC) */

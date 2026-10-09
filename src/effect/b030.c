/*
 * Effect module b030. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/wave/fx_wave_init_b_p4.inc" /* @text 0x464 */
/* @text 0xBE0 fn_80_BE0 (size 0x1F8) */

#define FXTI_NAME fn_80_BE0
#define FXTI_SPREAD 0x5000
#define FXTI_BASE 0x400
#define FXTI_SPEED 0x50
#define FXTI_RADIUS 16.0f
#define FXTI_WIDTH 0.4f
#define FXTI_K32C 0.1f
#define FXTI_STEP 0x400
#define FXTI_COL_A0 0x80
#define FXTI_COL_A1 0x40
#define FXTI_COL_A2 0x60
#define FXTI_COL_B0 0x80
#define FXTI_COL_B1 0x40
#define FXTI_COL_B2 0x60
#include "effect/lib/trail/fx_trail_init.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xDD8 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11DC */
#include "effect/lib/wave/fx_wave_update.inc" /* @text 0x143C */
#include "effect/lib/wave/fx_wave_rings16_pts.inc" /* @text 0x203C */
#include "effect/lib/wave/fx_wave_rings16_draw.inc" /* @text 0x2348 */
#include "effect/lib/wave/fx_wave_rings16.inc" /* @text 0x279C */
#include "effect/lib/wave/fx_wave_discs_draw.inc" /* @text 0x29C8 */
#include "effect/lib/wave/fx_wave_fields.inc" /* @text 0x2DF0 */
#include "effect/lib/wave/fx_wave_fields_draw.inc" /* @text 0x30B8 */
#include "effect/lib/wave/fx_wave_helices.inc" /* @text 0x33EC */
#include "effect/lib/wave/fx_wave_helices_draw.inc" /* @text 0x36C4 */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x3A20 */
#include "effect/lib/wave/fx_wave_table_draw.inc" /* @text 0x3B34 */
#include "effect/lib/wave/fx_wave_ring.inc" /* @text 0x3F18 */
#include "effect/lib/wave/fx_wave_ring_draw.inc" /* @text 0x40F4 */
#include "effect/lib/wave/fx_wave_shape.inc" /* @text 0x4408 */
#include "effect/lib/wave/fx_wave_shape_draw.inc" /* @text 0x45CC */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x48D8 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A70 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4C2C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x434) */

#define WRU_INIT fx_wave_init_b_p4
#define WRU_TEX0 0x36
#define WRU_TEX1 0x50
#define WRU_SRC_END 0x6e
#define WRU_TR_START 0x12
#define WRU_WV_START 0x12
#define WRU_TR_END 0x28
#define WRU_S1 0x2c
#define WRU_S2 0x2c
#define WRU_S3 0x3a
#define WRU_S3_LT 0x3
#define WRU_END 0x64
#include "effect/lib/wave/wr_unresolved_q.inc"

/*
 * Effect module b158. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The library wave start, uncalled: its literals open the pool (this module's own start follows _unresolved). */
#include "effect/lib/wave/fx_wave_init_lib.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xDF0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11F4 */
#include "effect/lib/wave/fx_wave_update.inc" /* @text 0x1454 */
#include "effect/lib/wave/fx_wave_rings16_pts.inc" /* @text 0x2054 */
#include "effect/lib/wave/fx_wave_rings16_draw.inc" /* @text 0x2360 */
#include "effect/lib/wave/fx_wave_rings16.inc" /* @text 0x27B4 */
#include "effect/lib/wave/fx_wave_discs_draw.inc" /* @text 0x29E0 */
#include "effect/lib/wave/fx_wave_fields.inc" /* @text 0x2E08 */
#include "effect/lib/wave/fx_wave_fields_draw.inc" /* @text 0x30D0 */
#include "effect/lib/wave/fx_wave_helices.inc" /* @text 0x3404 */
#include "effect/lib/wave/fx_wave_helices_draw.inc" /* @text 0x36DC */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x3A38 */
#include "effect/lib/wave/fx_wave_table_draw.inc" /* @text 0x3B4C */
#include "effect/lib/wave/fx_wave_ring.inc" /* @text 0x3F30 */
#include "effect/lib/wave/fx_wave_ring_draw.inc" /* @text 0x410C */
#include "effect/lib/wave/fx_wave_shape.inc" /* @text 0x4420 */
#include "effect/lib/wave/fx_wave_shape_draw.inc" /* @text 0x45E4 */
#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x48F0 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A88 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4C44 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x434) */

/* The module's own starts (fx_wave_init_b_p8 at @text 0x464, fx_trail_init_b158 at @text 0xBF4) are compiled after _unresolved:
 * their new literals end the pool. */
#define FXTI_NAME fx_trail_init_b158
#define FXTI_SPREAD 0x5000
#define FXTI_BASE 0x300
#define FXTI_SPEED 0x32
#define FXTI_RADIUS 24.0f
#define FXTI_WIDTH 0.4f
#define FXTI_K32C 0.1f
#define FXTI_STEP 0x400
#define FXTI_COL_A0 0x60
#define FXTI_COL_A1 0x40
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x60
#define FXTI_COL_B1 0x20
#define FXTI_COL_B2 0x80
static s32 fx_wave_init_b_p8(FxWaveCtl* ctl, s32 unused, FxWaveWork* w);
static s32 FXTI_NAME(void* unused0, s32 unused1, FxTrailWork* w);

#define WRU_INIT fx_wave_init_b_p8
#define WRU_TEX0 0x36
#define WRU_TEX1 0x45
#define WRU_SRC_END 0x8c
#define WRU_CALLS_IN_IF 
#define WRU_TR_START 0x14
#define WRU_WV_START 0x14
#define WRU_TR_END 0x23
#define WRU_S1 0x30
#define WRU_S2 0x30
#define WRU_S3 0x30
#define WRU_S3_LT 0x4
#define WRU_END 0x62
#define WRU_PT_COUNT 3
#include "effect/lib/wave/wr_unresolved_q.inc"

#include "effect/lib/wave/fx_wave_init_b_p8.inc"
#include "effect/lib/trail/fx_trail_init.inc"

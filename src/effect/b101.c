/*
 * Effect module b101. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The library wave start, uncalled: its literals open the pool (this module's own start follows _unresolved). */
#include "effect/lib/wave/fx_wave_init_lib.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xD84 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1188 */
#include "effect/lib/wave/fx_wave_update.inc" /* @text 0x13E8 */
#include "effect/lib/wave/fx_wave_rings16_pts.inc" /* @text 0x1FE8 */
#include "effect/lib/wave/fx_wave_rings16_draw.inc" /* @text 0x22F4 */
#include "effect/lib/wave/fx_wave_rings16.inc" /* @text 0x2748 */
#include "effect/lib/wave/fx_wave_discs_draw.inc" /* @text 0x2974 */
#include "effect/lib/wave/fx_wave_fields.inc" /* @text 0x2D9C */
#include "effect/lib/wave/fx_wave_fields_draw.inc" /* @text 0x3064 */
#include "effect/lib/wave/fx_wave_helices.inc" /* @text 0x3398 */
#include "effect/lib/wave/fx_wave_helices_draw.inc" /* @text 0x3670 */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x39CC */
#include "effect/lib/wave/fx_wave_table_draw.inc" /* @text 0x3AE0 */
#include "effect/lib/wave/fx_wave_ring.inc" /* @text 0x3EC4 */
#include "effect/lib/wave/fx_wave_ring_draw.inc" /* @text 0x40A0 */
#include "effect/lib/wave/fx_wave_shape.inc" /* @text 0x43B4 */
#include "effect/lib/wave/fx_wave_shape_draw.inc" /* @text 0x4578 */
#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x4884 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A1C */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4BD8 */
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
/* @text 0x30 _unresolved (size 0x3E0) */

/* The module's own starts (fx_wave_init_b_p6 at @text 0x410, fx_trail_init_b101 at @text 0xB90) are compiled after _unresolved:
 * their new literals end the pool. */
#define FXTI_NAME fx_trail_init_b101
#define FXTI_SPREAD 0x5000
#define FXTI_BASE 0x400
#define FXTI_SPEED 0x50
#define FXTI_RADIUS 24.0f
#define FXTI_WIDTH 0.4f
#define FXTI_K32C 0.1f
#define FXTI_STEP 0x400
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x80
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0
#define FXTI_COL_B1 0x80
#define FXTI_COL_B2 0x40
static s32 fx_wave_init_b_p6(FxWaveCtl* ctl, s32 unused, FxWaveWork* w);
static s32 FXTI_NAME(void* unused0, s32 unused1, FxTrailWork* w);

#define WRU_INIT fx_wave_init_b_p6
#define WRU_TEX 0x5c
#define WRU_SRC_END 0x6e
#define WRU_TR_START 0x12
#define WRU_WV_START 0x12
#define WRU_TR_END 0x28
#define WRU_S1 0x2c
#define WRU_S2 0x2c
#define WRU_S3 0x50
#define WRU_S3_LT 0x3
#define WRU_END 0x6e
#include "effect/lib/wave/wr_unresolved.inc"

#include "effect/lib/wave/fx_wave_init_b_p6.inc"
#include "effect/lib/trail/fx_trail_init.inc"

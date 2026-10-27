/*
 * Effect module b029. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The library wave start, uncalled: its literals open the pool (this module's own start follows _unresolved). */
#include "effect/lib/wave/fx_wave_init_lib.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xD98 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x119C */
#include "effect/lib/wave/fx_wave_update.inc" /* @text 0x13FC */
#include "effect/lib/wave/fx_wave_rings16_pts.inc" /* @text 0x1FFC */
#include "effect/lib/wave/fx_wave_rings16_draw.inc" /* @text 0x2308 */
#include "effect/lib/wave/fx_wave_rings16.inc" /* @text 0x275C */
#include "effect/lib/wave/fx_wave_discs_draw.inc" /* @text 0x2988 */
#include "effect/lib/wave/fx_wave_fields.inc" /* @text 0x2DB0 */
#include "effect/lib/wave/fx_wave_fields_draw.inc" /* @text 0x3078 */
#include "effect/lib/wave/fx_wave_helices.inc" /* @text 0x33AC */
#include "effect/lib/wave/fx_wave_helices_draw.inc" /* @text 0x3684 */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x39E0 */
#include "effect/lib/wave/fx_wave_table_draw.inc" /* @text 0x3AF4 */
#include "effect/lib/wave/fx_wave_ring.inc" /* @text 0x3ED8 */
#include "effect/lib/wave/fx_wave_ring_draw.inc" /* @text 0x40B4 */
#include "effect/lib/wave/fx_wave_shape.inc" /* @text 0x43C8 */
#include "effect/lib/wave/fx_wave_shape_draw.inc" /* @text 0x458C */
#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x4898 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A30 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4BEC */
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

/* The module's own starts (fx_wave_init_b_p3 at @text 0x410, fx_trail_init_b029 at @text 0xB9C) are compiled after _unresolved:
 * their new literals end the pool. */
#define FXTI_NAME fx_trail_init_b029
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
static s32 fx_wave_init_b_p3(FxWaveCtl* ctl, s32 unused, FxWaveWork* w);
static s32 FXTI_NAME(void* unused0, s32 unused1, FxTrailWork* w);

#define WRU_INIT fx_wave_init_b_p3
#define WRU_TEX 0x22
#define WRU_SRC_END 0x8c
#define WRU_TR_START 0x0
#define WRU_WV_START 0x0
#define WRU_TR_END 0x23
#define WRU_S1 0x46
#define WRU_S2 0x46
#define WRU_S3 0x61
#define WRU_S3_LT 0x4
#define WRU_END 0x8c
#include "effect/lib/wave/wr_unresolved.inc"

#include "effect/lib/wave/fx_wave_init_b_p3.inc"
#include "effect/lib/trail/fx_trail_init.inc"

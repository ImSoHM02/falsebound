/*
 * Effect module b021. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The library wave start, uncalled: its literals open the pool (this module's own start follows _unresolved). */
#include "effect/lib/wave/fx_wave_init_lib.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0xD88 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x118C */
#include "effect/lib/wave/fx_wave_update.inc" /* @text 0x13EC */
#include "effect/lib/wave/fx_wave_rings16_pts.inc" /* @text 0x1FEC */
#include "effect/lib/wave/fx_wave_rings16_draw.inc" /* @text 0x22F8 */
#include "effect/lib/wave/fx_wave_rings16.inc" /* @text 0x274C */
#include "effect/lib/wave/fx_wave_discs_draw.inc" /* @text 0x2978 */
#include "effect/lib/wave/fx_wave_fields.inc" /* @text 0x2DA0 */
#include "effect/lib/wave/fx_wave_fields_draw.inc" /* @text 0x3068 */
#include "effect/lib/wave/fx_wave_helices.inc" /* @text 0x339C */
#include "effect/lib/wave/fx_wave_helices_draw.inc" /* @text 0x3674 */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x39D0 */
#include "effect/lib/wave/fx_wave_table_draw.inc" /* @text 0x3AE4 */
#include "effect/lib/wave/fx_wave_ring.inc" /* @text 0x3EC8 */
#include "effect/lib/wave/fx_wave_ring_draw.inc" /* @text 0x40A4 */
#include "effect/lib/wave/fx_wave_shape.inc" /* @text 0x43B8 */
#include "effect/lib/wave/fx_wave_shape_draw.inc" /* @text 0x457C */
#include "effect/lib/trail/fx_trail_init_lib.inc"
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x4888 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A20 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4BDC */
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

/* The module's own starts (fx_wave_init_b_p1 at @text 0x410, fx_trail_init_b021 at @text 0xB88) are compiled after _unresolved:
 * their new literals end the pool. */
#define FXTI_NAME fx_trail_init_b021
#define FXTI_SPREAD 0x4C00
#define FXTI_BASE 0x200
#define FXTI_SPEED 0x1E
#define FXTI_RADIUS 24.0f
#define FXTI_WIDTH 0.5f
#define FXTI_K32C 0.2f
#define FXTI_STEP 0x300
#define FXTI_COL_A0 0x70
#define FXTI_COL_A1 0x80
#define FXTI_COL_A2 0x75
#define FXTI_COL_B0 0x30
#define FXTI_COL_B1 0x80
#define FXTI_COL_B2 0x40
#define FXTI_ALPHA 0x80
static s32 fx_wave_init_b_p1(FxWaveCtl* ctl, s32 unused, FxWaveWork* w);
static s32 FXTI_NAME(void* unused0, s32 unused1, FxTrailWork* w);

#define WRU_INIT fx_wave_init_b_p1
#define WRU_TEX 0x6f
#define WRU_SRC_END 0x50
#define WRU_TR_START 0x0
#define WRU_WV_START 0xa
#define WRU_TR_END 0x32
#define WRU_S1 0x3c
#define WRU_S2 0x3c
#define WRU_S3 0x4c
#define WRU_S3_LT 0x3
#define WRU_END 0x7a
#include "effect/lib/wave/wr_unresolved.inc"

#include "effect/lib/wave/fx_wave_init_b_p1.inc"
#include "effect/lib/trail/fx_trail_init.inc"

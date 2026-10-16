/*
 * Effect module z061. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxwz061.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x3AC) */
/* @text 0x50C fn_18_50C (size 0x1F8) */

#define FXTI_NAME fn_18_50C
#define FXTI_SPREAD 0x5800
#define FXTI_BASE 0x300
#define FXTI_SPEED 0x3C
#define FXTI_RADIUS 24.0f
#define FXTI_WIDTH 0.4f
#define FXTI_K32C 0.1f
#define FXTI_STEP 0x600
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x40
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x40
#define FXTI_COL_B2 0x80
#include "effect/lib/trail/fx_trail_init.inc"

#include "effect/lib/line/fx_line_quads.inc" /* @text 0x704 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xB08 */
#include "effect/lib/wave/fx_wave_init_z061.inc" /* @text 0xD68 */
#include "effect/lib/wave/fx_wave_update_z061.inc" /* @text 0x15BC */
#include "effect/lib/wave/fx_wave_rings16_pts_z061.inc" /* @text 0x2220 */
#include "effect/lib/wave/fx_wave_rings16_draw_z061.inc" /* @text 0x2538 */
#include "effect/lib/wave/fx_wave_rings16_r1.inc" /* @text 0x29A8 */
#include "effect/lib/wave/fx_wave_discs_draw_z061.inc" /* @text 0x2BD4 */
#include "effect/lib/wave/fx_wave_fields_r1.inc" /* @text 0x3004 */
#include "effect/lib/wave/fx_wave_fields_draw_z061.inc" /* @text 0x32CC */
#include "effect/lib/wave/fx_wave_helices_r1.inc" /* @text 0x3608 */
#include "effect/lib/wave/fx_wave_helices_draw_z061.inc" /* @text 0x38E0 */
/* Work area of the wave table in this module (fields at this module's offsets; see wave/fx_wave_table_v.inc). */
typedef struct FxWaveTblWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x9e0 - 0x24];
    /* 0x9e0 */ Vec center2;
    /* 0x9ec */ f32 radius0;
    /* 0x9f0 */ f32 radius1;
    /* 0x9f4 */ u8 padr[0xa08 - 0x9f4];
    /* 0xa08 */ s32 phase;
    /* 0xa0c */ f32 amp;
} FxWaveTblWork;

typedef struct FxWaveTblScratch {
    /* 0x0000 */ u8 pad0[0x57b8];
    /* 0x57b8 */ f32 sin_tab[2][17];
    /* 0x5840 */ f32 cos_tab[2][17];
} FxWaveTblScratch;

#include "effect/lib/wave/fx_wave_table_v.inc" /* @text 0x3C48 */
#include "effect/lib/wave/fx_wave_table_draw_r1.inc" /* @text 0x3D5C */
#include "effect/lib/wave/fx_wave_ring_z061.inc" /* @text 0x4140 */
#include "effect/lib/wave/fx_wave_ring_draw_r1.inc" /* @text 0x432C */
#include "effect/lib/ring/fx_halo33_place_r4.inc" /* @text 0x4640 */
#include "effect/lib/ring/fx_halo33_draw_r5.inc" /* @text 0x4804 */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x4B10 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4CA8 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4E64 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_n_z061.inc" /* @text 0x30 */

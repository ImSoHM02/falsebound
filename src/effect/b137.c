/*
 * Effect module b137. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb7.h>
#include <effect/lib/fxwb137.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/arc/fx_arc_init_b137.inc" /* @text 0x410 */
#include "effect/lib/wave/fx_wave_init_b137.inc" /* @text 0x7F8 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xF2C */
#include "effect/lib/line/fx_line_quads3.inc" /* @text 0x118C */
/* @text 0x1530 fn_138_1530 (size 0xC30) */
#include "effect/lib/wave/fx_wave_twist12_b137.inc" /* @text 0x2160 */
#include "effect/lib/arc/fx_arc_draw_b137.inc" /* @text 0x2584 */
#include "effect/lib/wave/fx_wave_rings12_b137.inc" /* @text 0x2D0C */
#include "effect/lib/b7/fx_b7_disc_draw_b137.inc" /* @text 0x2EE4 */
#include "effect/lib/wave/fx_wave_fields_b137.inc" /* @text 0x32F4 */
#include "effect/lib/wave/fx_wave_fields_draw_r1.inc" /* @text 0x35EC */
#include "effect/lib/wave/fx_wave_helices_b137.inc" /* @text 0x3920 */
#include "effect/lib/rite/fx_rite_w_draw_b137.inc" /* @text 0x3C10 */
/* Work area of the wave table in this module (fields at this module's offsets; see wave/fx_wave_table_v.inc). */
typedef struct FxWaveTblWork {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x660 - 0x24];
    /* 0x660 */ Vec center2;
    /* 0x66c */ f32 radius0;
    /* 0x670 */ f32 radius1;
    /* 0x674 */ u8 padr[0x688 - 0x674];
    /* 0x688 */ s32 phase;
    /* 0x68c */ f32 amp;
} FxWaveTblWork;

typedef struct FxWaveTblScratch {
    /* 0x0000 */ u8 pad0[0x418c];
    /* 0x418c */ f32 sin_tab[2][17];
    /* 0x4214 */ f32 cos_tab[2][17];
} FxWaveTblScratch;

#include "effect/lib/wave/fx_wave_table_v.inc" /* @text 0x3F74 */
#include "effect/lib/wave/fx_wave_table_draw_b137.inc" /* @text 0x4088 */
#include "effect/lib/wave/fx_wave_ring_r1.inc" /* @text 0x4458 */
#include "effect/lib/wave/fx_wave_ring_draw_r2.inc" /* @text 0x4634 */
#include "effect/lib/ring/fx_halo33_place_r3.inc" /* @text 0x4948 */
#include "effect/lib/ring/fx_halo33_draw_r4.inc" /* @text 0x4B0C */
#include "effect/lib/arc/fx_arc_step.inc" /* @text 0x4E18 */
#include "effect/lib/arc/fx_arc_place.inc" /* @text 0x5404 */
#include "effect/lib/arc/fx_arc_draw.inc" /* @text 0x569C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3E0) */

/*
 * Effect module b034. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/scr/fx_scrmesh_init_lib.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xDB0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xF4C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x11AC */
#include "effect/lib/scr/fx_scrmesh_step.inc" /* @text 0x1528 */
#include "effect/lib/orb/fx_disc_tables_place.inc" /* @text 0x20B0 */
#include "effect/lib/scr/fx_scrgrid_draw.inc" /* @text 0x238C */
#include "effect/lib/orb/fx_model8_mtx.inc" /* @text 0x2934 */
#include "effect/lib/orb/fx_model8_draw.inc" /* @text 0x2C5C */
#include "effect/lib/part/fx_swarm128_place.inc" /* @text 0x2FCC */
#include "effect/lib/part/fx_swarm128_draw.inc" /* @text 0x3214 */
/* b009's screen ribbon place, uncalled (the linker strips it): its 10, -320, 240 and 0.03125 stay in the pool. */
#include "effect/lib/scr9/fx_scr9_place.inc"
#include "effect/lib/funnel/fx_orbit64b_place.inc" /* @text 0x3640 */
#include "effect/lib/funnel/fx_orbit64b_draw.inc" /* @text 0x3A94 */
#include "effect/lib/orb/fx_helix64_place.inc" /* @text 0x3E50 */
#include "effect/lib/orb/fx_helix64_draw.inc" /* @text 0x405C */
#include "effect/lib/wave/fx_wave_pair.inc" /* @text 0x4370 */
#include "effect/lib/scr/fx_scrband_draw.inc" /* @text 0x44C0 */
#include "effect/lib/part/fx_swarm128b_place.inc" /* @text 0x4880 */
#include "effect/lib/part/fx_swarm128_draw_r3.inc" /* @text 0x4AEC */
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
/* @text 0x30 _unresolved (size 0x3D8) */

#define BM_TOP FxScrMeshTop
#define BM_INIT fx_scrmesh_init_p4
#define BM_STEP fx_scrmesh_step
#define BM_LOCALS
#define BM_START 0
#define BM_JOINTS fx_set_target_joints3(0x64, 0x64, 0x64, 1);
#define BM_SRCSUB battle_model_attach_pos(t1, 0, &w->ctl.p2); \
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
#define BM_POS battle_model_attach_pos(t0, 0, &b->sel[0]); \
    battle_model_attach_pos(t0, 1, &b->sel[1]); \
    if (w->ctl.frame < 0x26) { \
        battle_model_attach_pos(t0, 2, &w->ctl.src); \
    }
#define BM_STAGES \
    if (w->ctl.frame >= 0x14 && b->stage < 1) { b->stage = 1; } \
    if (w->ctl.frame >= 0x1E && b->stage < 2) { b->stage = 2; } \
    if (w->ctl.frame >= 0x26 && b->stage < 4) { b->stage = 4; } \
    if (w->ctl.frame >= 0x50 && b->flag_a == 0) { b->flag_a = 1; } \
    if (w->ctl.frame >= 0x82 && b->stage < 0xFFFF) { b->stage = 0xFFFF; } \
    if (w->ctl.frame >= 0xAA && b->stage < 0x10000) { b->stage = 0x10000; w->ctl.running = 0; }
/* The module's own start (at 0x408) is compiled after _unresolved: its literals end the pool. */
static s32 fx_scrmesh_init_p4(void* unused0, s32 unused1, FxScrMeshTop* w);
#include "effect/lib/funnel/beam_unresolved.inc"
#include "effect/lib/scr/fx_scrmesh_init_p4.inc" /* @text 0x408 */

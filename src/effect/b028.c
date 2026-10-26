/*
 * Effect module b028. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxscr80.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x43C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x5D8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x838 */
#include "effect/lib/scr80/fx_scr80_init.inc" /* @text 0xBB4 */
#include "effect/lib/scr80/fx_scr80_step.inc" /* @text 0x15DC */
#include "effect/lib/orb/fx_disc_tables_place.inc" /* @text 0x2218 */
#include "effect/lib/mb/fx_mb_draw_r2.inc" /* @text 0x24F4 */
#include "effect/lib/orb/fx_model8_mtx_r3.inc" /* @text 0x2A8C */
#include "effect/lib/funnel/fx_fnscreen_draw_r2.inc" /* @text 0x2DB4 */
#include "effect/lib/part/fx_swarm128_place_r1.inc" /* @text 0x311C */
#include "effect/lib/part/fx_swarm128_draw_r2.inc" /* @text 0x3364 */
/* b009's screen ribbon place, uncalled (the linker strips it): its 10, -320, 240 and 0.03125 stay in the pool. */
#include "effect/lib/scr9/fx_scr9_place.inc"
#include "effect/lib/funnel/fx_orbit64b_place_r2.inc" /* @text 0x3790 */
#include "effect/lib/scr80/fx_scr80_orbit_draw.inc" /* @text 0x3BE4 */
#include "effect/lib/orb/fx_helix64_place.inc" /* @text 0x3F80 */
#include "effect/lib/scr80/fx_scr80_helix_draw.inc" /* @text 0x418C */
#include "effect/lib/wave/fx_wave_pair.inc" /* @text 0x4484 */
#include "effect/lib/ring/fx_disc_draw.inc" /* @text 0x45D4 */
#include "effect/lib/scr80/fx_scr80_swarm_place.inc" /* @text 0x4958 */
#include "effect/lib/sprite/fx_sparks128_draw.inc" /* @text 0x4C0C */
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
/*
 * The effect function of b028: the beam template (funnel/beam_unresolved.inc) with the scr80 work area. The source is the
 * middle of attachment points 0x50 and 0x32 of the first target, 12 units higher, until frame 0x38; the step runs from
 * frame 0xA, stage 1 from 0x28, 2 from 0x29, 4 from 0x40, the trail points stop restarting at 0x41, the fade-out starts
 * at 0xB4 and the effect is over at 0xDC.
 */
#define BM_TOP FxScr80Top
#define BM_INIT fx_scr80_init
#define BM_STEP fx_scr80_step
#define BM_START 0xA
/* Three points, two used: the frame keeps all 36 bytes (temps at 0x38, not 0x30). */
#define BM_LOCALS Vec pt[3];
#define BM_JOINTS fx_set_target_joints2(0x50, 0x32, 1);
#define BM_SRCSUB battle_model_attach_pos(t1, 0, &w->ctl.p2); \
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
#define BM_POS battle_model_attach_pos(t0, 0, &b->sel[0]); \
    battle_model_attach_pos(t0, 1, &b->sel[1]); \
    if (w->ctl.frame < 0x38) { \
        battle_model_attach_pos(t0, 0, &pt[0]); \
        battle_model_attach_pos(t0, 1, &pt[1]); \
        PSVECAdd(&pt[0], &pt[1], &w->ctl.src); \
        w->ctl.src.x = w->ctl.src.x / 2.0f; \
        w->ctl.src.y = w->ctl.src.y / 2.0f; \
        w->ctl.src.z = w->ctl.src.z / 2.0f; \
        w->ctl.src.y += 12.0f; \
    }
#define BM_STAGES \
    if (w->ctl.frame >= 0x28 && b->stage < 1) { b->stage = 1; } \
    if (w->ctl.frame >= 0x29 && b->stage < 2) { b->stage = 2; } \
    if (w->ctl.frame >= 0x40 && b->stage < 4) { b->stage = 4; } \
    if (w->ctl.frame >= 0x41 && b->flag_a == 0) { b->flag_a = 1; } \
    if (w->ctl.frame >= 0xB4 && b->stage < 0xFFFF) { b->stage = 0xFFFF; } \
    if (w->ctl.frame >= 0xDC && b->stage < 0x10000) { b->stage = 0x10000; w->ctl.running = 0; }
#include "effect/lib/funnel/beam_unresolved.inc"

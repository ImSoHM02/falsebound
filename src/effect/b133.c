/*
 * Effect module b133. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC70 */
/* The beam start as an uncalled library copy (b008/b134): its literals sit here in the pool; the module's own start
 * (fx_beam_init_p1, compiled into .init after _unresolved) reuses them and adds its own at the pool's end. */
#define fx_beam_init fx_beam_init_lib
#include "effect/lib/funnel/fx_beam_init.inc"
#undef fx_beam_init
#include "effect/lib/funnel/fx_beam_step.inc" /* @text 0xED0 */
#include "effect/lib/funnel/fx_orbit64c_place.inc" /* @text 0x1D34 */
#include "effect/lib/funnel/fx_orbit64c_draw.inc" /* @text 0x2128 */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x24AC */
#include "effect/lib/ring/fx_band2_draw.inc" /* @text 0x266C */
#include "effect/lib/funnel/fx_strands32_place.inc" /* @text 0x2A8C */
#include "effect/lib/funnel/fx_strands32_draw.inc" /* @text 0x2E38 */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x3374 */
#include "effect/lib/orb/fx_helix64b_draw.inc" /* @text 0x35C8 */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x38DC */
#include "effect/lib/ring/fx_halo33_draw.inc" /* @text 0x3AA0 */
#include "effect/lib/funnel/fx_orbit64d_place.inc" /* @text 0x3DAC */
#include "effect/lib/funnel/fx_orbit64d_draw.inc" /* @text 0x41C0 */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x4544 */
#include "effect/lib/ring/fx_discs16_draw.inc" /* @text 0x47E4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x4C8) */

#define BM_INIT fx_beam_init_p1
#define BM_STEP fx_beam_step
#define BM_START 0xA
#define BM_LOCALS Vec q3; Vec q2; Vec q1; Vec q0;
#define BM_JOINTS t0 = effect_get_arg_c(); t1 = effect_get_arg_b(); battle_model_set_attach_joint(t0, 0, 0x2B); battle_model_set_attach_joint(t0, 1, 0x27); battle_model_set_attach_joint(t0, 2, 0x2D); battle_model_set_attach_joint(t0, 3, 0x2A); battle_model_set_attach_joint(t1, 0, 1);
#define BM_SRCSUB     battle_model_attach_pos(t0, 0, &w->ctl.src);     battle_model_attach_pos(t1, 0, &w->ctl.p2);     battle_model_attach_pos(t0, 0, &q0);     battle_model_attach_pos(t0, 1, &q1);     battle_model_attach_pos(t0, 2, &q2);     battle_model_attach_pos(t0, 3, &q3);     PSVECAdd(&q0, &q1, &q1);     PSVECAdd(&q2, &q3, &q3);     PSVECAdd(&q1, &q3, &q0);     q0.x = q0.x * 0.25f;     q0.y = q0.y * 0.25f;     q0.z = q0.z * 0.25f;     w->ctl.src = q0;     PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
#define BM_POS b->p24c = w->ctl.src;
#define BM_STAGES \
    if (w->ctl.frame >= 0xA && b->stage < 1) { b->stage = 1; } \
    if (w->ctl.frame >= 0xF && b->stage < 2) { b->stage = 2; } \
    if (w->ctl.frame >= 0x32 && b->stage < 3) { b->stage = 3; } \
    if (w->ctl.frame >= 0x37 && b->stage < 4) { b->stage = 4; } \
    if (w->ctl.frame >= 0x44 && b->stage < 5) { b->stage = 5; } \
    if (w->ctl.frame >= 0x52 && b->stage < 0xFFFE) { b->stage = 0xFFFE; } \
    if (w->ctl.frame >= 0x5A && b->stage < 0xFFFF) { b->stage = 0xFFFF; } \
    if (w->ctl.frame >= 0x6E && b->stage < 0x10000) { b->stage = 0x10000; w->ctl.running = 0; }
/* The module's own start (at 0x4F8, in .init) is compiled after _unresolved: its literals end the pool. */
static s32 fx_beam_init_p1(FxWaveCtl* ctl, s32 unused, FxBeamTop* w);
#include "effect/lib/funnel/beam_unresolved.inc"
#include "effect/lib/funnel/fx_beam_init_p1.inc" /* @text 0x4F8 */

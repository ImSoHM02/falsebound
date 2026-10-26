/*
 * Effect module b156. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xB74 */
/* The beam start as an uncalled library copy (b008/b134): its literals sit here in the pool; the module's own start
 * (fx_beam_init_p2, compiled into .init after _unresolved) reuses them and adds its own at the pool's end. */
#define fx_beam_init fx_beam_init_lib
#include "effect/lib/funnel/fx_beam_init.inc"
#undef fx_beam_init
#include "effect/lib/funnel/fx_beam_step.inc" /* @text 0xDD4 */
#include "effect/lib/funnel/fx_orbit64c_place.inc" /* @text 0x1C38 */
#include "effect/lib/funnel/fx_orbit64c_draw.inc" /* @text 0x202C */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x23B0 */
#include "effect/lib/ring/fx_band2_draw.inc" /* @text 0x2570 */
#include "effect/lib/funnel/fx_strands32_place.inc" /* @text 0x2990 */
#include "effect/lib/funnel/fx_strands32_draw.inc" /* @text 0x2D3C */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x3278 */
#include "effect/lib/orb/fx_helix64b_draw.inc" /* @text 0x34CC */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x37E0 */
#include "effect/lib/ring/fx_halo33_draw.inc" /* @text 0x39A4 */
#include "effect/lib/funnel/fx_orbit64d_place.inc" /* @text 0x3CB0 */
#include "effect/lib/funnel/fx_orbit64d_draw.inc" /* @text 0x40C4 */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x4448 */
#include "effect/lib/ring/fx_discs16_draw.inc" /* @text 0x46E8 */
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

#define BM_INIT fx_beam_init_p2
#define BM_INIT_LAST
#define BM_STEP fx_beam_step
#define BM_START 0xA
#define BM_JOINTS fx_set_target_joints3(1, 1, 1, 1);
#define BM_LOCALS
#define BM_POS battle_model_attach_pos(t0, 2, &b->p24c);
#define BM_STAGES \
    if (w->ctl.frame >= 0xA && b->stage < 1) { b->stage = 1; } \
    if (w->ctl.frame >= 0x2E && b->stage < 3) { b->stage = 3; } \
    if (w->ctl.frame >= 0x31 && b->stage < 4) { b->stage = 4; } \
    if (w->ctl.frame >= 0x3E && b->stage < 5) { b->stage = 5; } \
    if (w->ctl.frame >= 0x6E && b->stage < 0xFFFE) { b->stage = 0xFFFE; } \
    if (w->ctl.frame >= 0x78 && b->stage < 0xFFFF) { b->stage = 0xFFFF; } \
    if (w->ctl.frame >= 0x8C && b->stage < 0x10000) { b->stage = 0x10000; w->ctl.running = 0; }
/* The module's own start (at 0x408, in .init) is compiled after _unresolved: its literals end the pool. */
static s32 fx_beam_init_p2(FxWaveCtl* ctl, s32 unused, FxBeamTop* w);
#include "effect/lib/funnel/beam_unresolved.inc"
#include "effect/lib/funnel/fx_beam_init_p2.inc" /* @text 0x408 */

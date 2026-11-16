/* Effect module b008: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x460 */
#include "effect/lib/funnel/fx_beam_init.inc" /* @text 0x6C0 */
#include "effect/lib/funnel/fx_beam_step.inc" /* @text 0xE3C */
#include "effect/lib/funnel/fx_orbit64c_place.inc" /* @text 0x1CA0 */
#include "effect/lib/funnel/fx_orbit64c_draw.inc" /* @text 0x2094 */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x2418 */
#include "effect/lib/ring/fx_band2_draw.inc" /* @text 0x25D8 */
#include "effect/lib/funnel/fx_strands32_place.inc" /* @text 0x29F8 */
#include "effect/lib/funnel/fx_strands32_draw.inc" /* @text 0x2DA4 */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x32E0 */
#include "effect/lib/orb/fx_helix64b_draw.inc" /* @text 0x3534 */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x3848 */
#include "effect/lib/ring/fx_halo33_draw.inc" /* @text 0x3A0C */
#include "effect/lib/funnel/fx_orbit64d_place.inc" /* @text 0x3D18 */
#include "effect/lib/funnel/fx_orbit64d_draw.inc" /* @text 0x412C */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x44B0 */
#include "effect/lib/ring/fx_discs16_draw.inc" /* @text 0x4750 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x430) */

#define BM_INIT fx_beam_init
#define BM_STEP fx_beam_step
#define BM_LOCALS Vec pt[3];
#define BM_JOINTS fx_set_target_joints3(0x5F, 0x5F, 1, 1);
#define BM_POS battle_model_attach_pos(t0, 0, &pt[0]); \
    battle_model_attach_pos(t0, 1, &pt[1]); \
    PSVECAdd(&pt[0], &pt[1], &w->ctl.src); \
    w->ctl.src.x = w->ctl.src.x / 2.0f; \
    w->ctl.src.y = w->ctl.src.y / 2.0f; \
    w->ctl.src.z = w->ctl.src.z / 2.0f; \
    battle_model_attach_pos(t0, 2, &b->orbit64d_center);
#define BM_STAGES \
    if (w->ctl.frame >= 0 && b->stage < 1) { b->stage = 1; } \
    if (w->ctl.frame >= 0x41 && b->stage < 3) { b->stage = 3; } \
    if (w->ctl.frame >= 0x44 && b->stage < 4) { b->stage = 4; } \
    if (w->ctl.frame >= 0x50 && b->stage < 5) { b->stage = 5; } \
    if (w->ctl.frame >= 0x82 && b->stage < FX_STAGE_CLOSE) { b->stage = FX_STAGE_CLOSE; } \
    if (w->ctl.frame >= 0x8C && b->stage < FX_STAGE_END) { b->stage = FX_STAGE_END; } \
    if (w->ctl.frame >= 0xA0 && b->stage < FX_STAGE_DONE) { b->stage = FX_STAGE_DONE; w->ctl.running = 0; }
#include "effect/lib/funnel/beam_unresolved.inc"

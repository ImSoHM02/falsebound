/*
 * Effect module b008. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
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
    battle_model_attach_pos(t0, 2, &b->p24c);
#define BM_STAGES \
    if (w->ctl.frame >= 0 && b->stage < 1) { b->stage = 1; } \
    if (w->ctl.frame >= 0x41 && b->stage < 3) { b->stage = 3; } \
    if (w->ctl.frame >= 0x44 && b->stage < 4) { b->stage = 4; } \
    if (w->ctl.frame >= 0x50 && b->stage < 5) { b->stage = 5; } \
    if (w->ctl.frame >= 0x82 && b->stage < 0xFFFE) { b->stage = 0xFFFE; } \
    if (w->ctl.frame >= 0x8C && b->stage < 0xFFFF) { b->stage = 0xFFFF; } \
    if (w->ctl.frame >= 0xA0 && b->stage < 0x10000) { b->stage = 0x10000; w->ctl.running = 0; }
#include "effect/lib/funnel/beam_unresolved.inc"

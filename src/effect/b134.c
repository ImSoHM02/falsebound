/*
 * Effect module b134. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x480 */
#include "effect/lib/funnel/fx_beam_init.inc" /* @text 0x6E0 */
#include "effect/lib/funnel/fx_beam_step.inc" /* @text 0xE5C */
#include "effect/lib/funnel/fx_orbit64c_place.inc" /* @text 0x1CC0 */
#include "effect/lib/funnel/fx_orbit64c_draw.inc" /* @text 0x20B4 */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x2438 */
#include "effect/lib/ring/fx_band2_draw.inc" /* @text 0x25F8 */
#include "effect/lib/funnel/fx_strands32_place.inc" /* @text 0x2A18 */
#include "effect/lib/funnel/fx_strands32_draw.inc" /* @text 0x2DC4 */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x3300 */
#include "effect/lib/orb/fx_helix64b_draw.inc" /* @text 0x3554 */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x3868 */
#include "effect/lib/ring/fx_halo33_draw.inc" /* @text 0x3A2C */
#include "effect/lib/funnel/fx_orbit64d_place.inc" /* @text 0x3D38 */
#include "effect/lib/funnel/fx_orbit64d_draw.inc" /* @text 0x414C */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x44D0 */
#include "effect/lib/ring/fx_discs16_draw.inc" /* @text 0x4770 */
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
/* @text 0x30 _unresolved (size 0x450) */

#define BM_INIT fx_beam_init
#define BM_STEP fx_beam_step
#define BM_START 0xA
#define BM_LOCALS Vec pt[3];
#define BM_POS battle_model_attach_pos(t0, 0, &pt[0]);     battle_model_attach_pos(t0, 1, &pt[1]);     PSVECAdd(&pt[0], &pt[1], &w->ctl.src);     w->ctl.src.x = w->ctl.src.x / 2.0f;     w->ctl.src.y = w->ctl.src.y / 2.0f;     w->ctl.src.z = w->ctl.src.z / 2.0f;     battle_model_attach_pos(t0, 2, &b->p24c);
#define BM_JOINTS fx_set_target_joints3(0x41, 0x42, 1, 1);
#define BM_STAGES     if (w->ctl.frame >= 0xA && b->stage < 1) { b->stage = 1; }     if (w->ctl.frame >= 0xA && b->stage < 2) { b->stage = 2; }     if (w->ctl.frame >= 0x16 && b->stage < 3) { b->stage = 3; }     if (w->ctl.frame >= 0x19 && b->stage < 4) { b->stage = 4; }     if (w->ctl.frame >= 0x26 && b->stage < 5) { b->stage = 5; }     if (w->ctl.frame >= 0x46 && b->stage < 0xFFFE) { b->stage = 0xFFFE; }     if (w->ctl.frame >= 0x50 && b->stage < 0xFFFF) { b->stage = 0xFFFF; }     if (w->ctl.frame >= 0x64 && b->stage < 0x10000) { b->stage = 0x10000; w->ctl.running = 0; }
#include "effect/lib/funnel/beam_unresolved.inc"

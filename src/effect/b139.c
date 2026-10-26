/*
 * Effect module b139. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The grid library's start state: not called, the linker strips it; its literals stay at this place in the pool. */
#define fx_grid_init_p6 fx_grid_init_lib
#include "effect/lib/init/fx_grid_init_p6.inc"
#undef fx_grid_init_p6
#include "effect/lib/grid/fx_grid_step.inc" /* @text 0xD38 */
#include "effect/lib/ring/fx_motes64_place.inc" /* @text 0x12B8 */
#include "effect/lib/sprite/fx_sprites64_draw.inc" /* @text 0x1648 */
#include "effect/lib/grid/fx_grid24_place.inc" /* @text 0x19EC */
#include "effect/lib/grid/fx_grid24_draw.inc" /* @text 0x1E80 */
/* The orb library's start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p3 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p3.inc"
#undef fx_dual128_init_p3
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2338 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2568 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2710 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2AA8 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2C24 */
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
/* @text 0x30 _unresolved (size 0x3D4) */

/* The module's own inits are defined after _unresolved (declared here, after the .init pragma). */
static s32 fx_grid_init_p4(FxWaveCtl* ctl, s32 unused, FxGridInitWork* w);
static s32 fx_dual128_init_p10(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);

#define GRU_GRID_INIT fx_grid_init_p4
#define GRU_ORB_INIT fx_dual128_init_p10
#define GRU_TEX 0
#define GRU_O_START 0
#define GRU_G_START 0x30
#define GRU_O_END 0x1E
#define GRU_G_END 0x87
#define GRU_END 0xC8
#define GRU_JOINTS fx_set_target_joints3(0x3F, 0x3D, 0x3E, 1);
#define GRU_LOCALS Vec pt[3];
#define GRU_POS battle_model_attach_pos(t0, 0, &pt[0]);     battle_model_attach_pos(t0, 1, &pt[1]);     battle_model_attach_pos(t0, 2, &pt[2]);     PSVECAdd(&pt[0], &pt[1], &w->ctl.src);     PSVECAdd(&pt[2], &w->ctl.src, &w->ctl.src);     w->ctl.src.x = w->ctl.src.x / 3.0f;     w->ctl.src.y = w->ctl.src.y / 3.0f;     w->ctl.src.z = w->ctl.src.z / 3.0f;
#include "effect/lib/grid/gr_unresolved.inc"

#include "effect/lib/init/fx_grid_init_p4.inc" /* @text 0x404 */
#include "effect/lib/init/fx_dual128_init_p10.inc" /* @text 0x9C4 */

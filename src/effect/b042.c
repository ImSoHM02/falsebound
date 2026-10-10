/*
 * Effect module b042. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_grid_init_p2.inc" /* @text 0x3E0 */
#include "effect/lib/init/fx_dual128_init_p5.inc" /* @text 0x9A4 */
#include "effect/lib/grid/fx_grid_step.inc" /* @text 0xD1C */
#include "effect/lib/ring/fx_motes64_place.inc" /* @text 0x129C */
#include "effect/lib/sprite/fx_sprites64_draw.inc" /* @text 0x162C */
#include "effect/lib/grid/fx_grid24_place.inc" /* @text 0x19D0 */
#include "effect/lib/grid/fx_grid24_draw.inc" /* @text 0x1E64 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x231C */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x254C */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x26F4 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2A8C */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2C08 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3B0) */

#define GRU_GRID_INIT fx_grid_init_p2
#define GRU_ORB_INIT fx_dual128_init_p5
#define GRU_TEX 0
#define GRU_O_START 0x1E
#define GRU_G_START 0x55
#define GRU_O_END 0x3C
#define GRU_G_END 0xDC
#define GRU_END 0x118
#define GRU_TEXS fn_800ACEB0(t0, 0, 0x40); fn_800ACEB0(t0, 1, 0x41);
#define GRU_LOCALS Vec p1; Vec p0;
#define GRU_POS fn_800ACE40(t0, 0, &p0);     fn_800ACE40(t0, 1, &p1);     PSVECAdd(&p0, &p1, &w->ctl.src);     w->ctl.src.x = w->ctl.src.x * 0.5f;     w->ctl.src.y = w->ctl.src.y * 0.5f;     w->ctl.src.z = w->ctl.src.z * 0.5f;     w->ctl.src.y = w->ctl.src.y + 2.0f;
#include "effect/lib/grid/gr_unresolved.inc"

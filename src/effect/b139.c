/*
 * Effect module b139. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_grid_init_p4.inc" /* @text 0x404 */
#include "effect/lib/init/fx_dual128_init_p10.inc" /* @text 0x9C4 */
#include "effect/lib/grid/fx_grid_step.inc" /* @text 0xD38 */
#include "effect/lib/ring/fx_motes64_place.inc" /* @text 0x12B8 */
#include "effect/lib/sprite/fx_sprites64_draw.inc" /* @text 0x1648 */
#include "effect/lib/grid/fx_grid24_place.inc" /* @text 0x19EC */
#include "effect/lib/grid/fx_grid24_draw.inc" /* @text 0x1E80 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2338 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2568 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2710 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2AA8 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x2C24 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3D4) */

#define GRU_GRID_INIT fx_grid_init_p4
#define GRU_ORB_INIT fx_dual128_init_p10
#define GRU_TEX 0
#define GRU_O_START 0
#define GRU_G_START 0x30
#define GRU_O_END 0x1E
#define GRU_G_END 0x87
#define GRU_END 0xC8
#define GRU_TEXS fn_800ACEB0(t0, 0, 0x3F); fn_800ACEB0(t0, 1, 0x3D); fn_800ACEB0(t0, 2, 0x3E);
#define GRU_LOCALS Vec p2; Vec p1; Vec p0;
#define GRU_POS fn_800ACE40(t0, 0, &p0);     fn_800ACE40(t0, 1, &p1);     fn_800ACE40(t0, 2, &p2);     PSVECAdd(&p0, &p1, &w->ctl.src);     PSVECAdd(&p2, &w->ctl.src, &w->ctl.src);     w->ctl.src.x = w->ctl.src.x / 3.0f;     w->ctl.src.y = w->ctl.src.y / 3.0f;     w->ctl.src.z = w->ctl.src.z / 3.0f;
#include "effect/lib/grid/gr_unresolved.inc"

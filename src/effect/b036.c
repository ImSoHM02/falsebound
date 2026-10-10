/*
 * Effect module b036. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_grid_init_p6.inc" /* @text 0x34C */
#include "effect/lib/init/fx_motes256_init_p1.inc" /* @text 0x908 */
#include "effect/lib/grid/fx_grid_step.inc" /* @text 0xB24 */
#include "effect/lib/ring/fx_motes64_place.inc" /* @text 0x10A4 */
#include "effect/lib/sprite/fx_sprites64_draw.inc" /* @text 0x1434 */
#include "effect/lib/grid/fx_grid24_place.inc" /* @text 0x17D8 */
#include "effect/lib/grid/fx_grid24_draw.inc" /* @text 0x1C6C */
#include "effect/lib/ring/fx_motes256_step.inc" /* @text 0x2124 */
#include "effect/lib/ring/fx_motes256b_place.inc" /* @text 0x270C */
#include "effect/lib/part/fx_part_draw_r1.inc" /* @text 0x2998 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x31C) */

#define GM_GRID_INIT fx_grid_init_p6
#define GM_MOTES_INIT fx_motes256_init_p1
#define GM_INIT_RUNNING
#define GM_TEX 4
#define GM_MSTEP if (w->ctl.done == 0) { fx_motes256_step(&w->ctl, cmd, (FxMotes256bWork*)m); }
#define GM_MEND if (w->ctl.frame >= 0x14 && m->w1210 < 0xFFFF) { m->w1210 = 0xFFFF; }
#define GM_SWITCH if (w->ctl.frame >= 0x23) { w->ctl.done = 1; }
#define GM_G_END 0x64
#include "effect/lib/grid/gm_unresolved.inc"

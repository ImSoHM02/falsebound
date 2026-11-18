/* Effect module z257 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x520) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x874 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA10 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xC70 */
#include "effect/lib/orbit_sphere/fx_osb_init.inc" /* @text 0xFEC */
#include "effect/lib/orbit_sphere/fx_osb_update.inc" /* @text 0x14D4 */
#include "effect/lib/funnel/fx_orbit24_place.inc" /* @text 0x18CC */
#include "effect/lib/funnel/fx_orbit64_draw_r3.inc" /* @text 0x1C68 */
#include "effect/lib/ring/fx_band2b_place_r3.inc" /* @text 0x2024 */
#include "effect/lib/screen_mesh/fx_scrband2_draw.inc" /* @text 0x2188 */
#include "effect/lib/funnel/fx_orbit16_place.inc" /* @text 0x2574 */
#include "effect/lib/funnel/fx_orbit16_draw.inc" /* @text 0x2968 */
#include "effect/lib/funnel/fx_sphere13_place.inc" /* @text 0x3178 */
#include "effect/lib/funnel/fx_sphere13_draw.inc" /* @text 0x3360 */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw_n1.inc" /* @text 0x37CC */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

/* The module's own start (at 0x680) is compiled after _unresolved: its literals 18 and 0.05 end the pool. */
#include <effect/lib/fxten.h>
static s32 fx_ten_init_p1(void* unused0, s32 unused1, FxTenWork* w);
#include "effect/lib/orbit_sphere/osb_unresolved.inc"
#include "effect/lib/init/fx_ten_init_p1.inc" /* @text 0x680 */

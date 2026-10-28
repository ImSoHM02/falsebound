/*
 * Effect module z121. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvz.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x384) */
/* @text 0x4E4 fx_ten_init (below) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x6DC */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0x878 */
#include "effect/lib/vz/fx_vz121_init.inc" /* @text 0xC00 */
#include "effect/lib/vz/fx_vz121_update.inc" /* @text 0x14A0 */
#include "effect/lib/vz/fx_vz121_band_place.inc" /* @text 0x1DCC */
#include "effect/lib/vz/fx_vz121_band_draw.inc" /* @text 0x224C */
#include "effect/lib/vz/fx_vz121_rings_place.inc" /* @text 0x2AA4 */
#include "effect/lib/vz/fx_vz121_rings_draw.inc" /* @text 0x2D70 */
#include "effect/lib/ring/fx_cyls16_place_r2.inc" /* @text 0x30C0 */
#include "effect/lib/vz/fx_vz121_cyls_draw.inc" /* @text 0x3360 */
#include "effect/lib/ring/fx_pairs160_place_r3.inc" /* @text 0x3614 */
#include "effect/lib/vz/fx_vz121_pairs_draw.inc" /* @text 0x37C4 */
#include "effect/lib/orb/fx_orbrings16_place_z069_r2.inc" /* @text 0x3C9C */
#include "effect/lib/orb/fx_orbs100_draw_r2.inc" /* @text 0x3F68 */
/* The flare part's start and draw, stripped by the linker: their literals 14, -10, 5, 320, 240, -320, -240 sit
 * here in the pool (uncalled real library body; the start values through the b048 stand-in). */
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc"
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
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

/* The module's own start (at 0x4E4) is compiled after _unresolved: its literals 80, 50, 0.05 end the pool. */
#include <effect/lib/fxten.h>
static s32 fx_ten_init(void* unused0, s32 unused1, FxTenWork* w);

#define VZU_WORK FxVz121Work
#define VZU_INIT fx_vz121_init
#define VZU_UPDATE fx_vz121_update
#include "effect/lib/vz/vz_unresolved.inc"

#include "effect/lib/init/fx_ten_init.inc" /* @text 0x4E4 */

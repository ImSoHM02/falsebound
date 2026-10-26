/*
 * Effect module b026. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The spire start as an uncalled library copy (b040's start): its literals open the pool; the module's own start
 * (compiled into .init after _unresolved) reuses them and adds its own at the pool's end. */
#define fx_spire_init_p2 fx_spire_init_lib
#include "effect/lib/spire/fx_spire_init_p2.inc"
#undef fx_spire_init_p2
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x9B4 */
#include "effect/lib/spire/fx_spire_update.inc" /* @text 0xC14 */
#include "effect/lib/ring/fx_motes128c_place.inc" /* @text 0x1B50 */
#include "effect/lib/spire/fx_spire_sprites_draw.inc" /* @text 0x1D54 */
#include "effect/lib/misc/fx_copy_params.inc" /* @text 0x1F68 */
#include "effect/lib/spire/fx_spire_tip_draw.inc" /* @text 0x1FAC */
#include "effect/lib/funnel/fx_orbit64c_place_r1.inc" /* @text 0x2300 */
#include "effect/lib/funnel/fx_orbit64c_draw_r2.inc" /* @text 0x26F4 */
#include "effect/lib/ring/fx_rings2x2_place.inc" /* @text 0x2A78 */
#include "effect/lib/spire/fx_spire_rings_draw.inc" /* @text 0x2C38 */
#include "effect/lib/spire/fx_spire_bolts_place.inc" /* @text 0x30A4 */
#include "effect/lib/spire/fx_spire_bolts_draw.inc" /* @text 0x3478 */
#include "effect/lib/orb/fx_helix64b_place_r2.inc" /* @text 0x38C4 */
#include "effect/lib/orb/fx_helix64b_draw_r2.inc" /* @text 0x3B18 */
#include "effect/lib/ring/fx_disc33_place.inc" /* @text 0x3E2C */
#include "effect/lib/ring/fx_halo33_draw_r2.inc" /* @text 0x3FF0 */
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
#define SPIRE_INIT fx_spire_init_p1
#define SPIRE_UPD fx_spire_update
#define SPIRE_T_S2 0x1E
#define SPIRE_T_S3 0x31
#define SPIRE_T_S4 0x44
#define SPIRE_T_S5 0x4B
#define SPIRE_T_FADE 0x96
#define SPIRE_T_OVER 0xB4
#define SPIRE_T_END 0x12C
/* The module's own start (at 0x3F8, in .init) is compiled after _unresolved: its literals end the pool. */
static s32 fx_spire_init_p1(FxWaveCtl* ctl, s32 unused, FxSpire* w);
#include "effect/lib/spire/spire_unresolved.inc"
#include "effect/lib/spire/fx_spire_init_p1.inc" /* @text 0x3F8 */

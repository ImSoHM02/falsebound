/*
 * Effect module b073. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/rib/fx_rib_init_dead.inc"
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xCEC */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xE88 */
#include "effect/lib/rib/fx_rib_step.inc" /* @text 0x1204 */
#include "effect/lib/rib/fx_rib_place.inc" /* @text 0x1854 */
#include "effect/lib/rib/fx_rib_draw.inc" /* @text 0x1BEC */
#include "effect/lib/ring/fx_motes128d_place_n1.inc" /* @text 0x2264 */
#include "effect/lib/orb/fx_orbs256_draw_n1.inc" /* @text 0x2470 */
#include "effect/lib/orb/fx_orbs_step.inc" /* @text 0x2820 */
#include "effect/lib/orb/fx_orbs_place_b.inc" /* @text 0x2A50 */
#include "effect/lib/orb/fx_orbs_draw.inc" /* @text 0x2BF8 */
#include "effect/lib/orb/fx_orbs_place_a.inc" /* @text 0x2F90 */
#include "effect/lib/orb/fx_orbs_draw_a.inc" /* @text 0x310C */
/* The orb pair's library start state: not called (stripped), its literals stay. */
#define fx_dual128_init_p1 fx_dual128_init_lib
#include "effect/lib/init/fx_dual128_init_p1.inc"
#undef fx_dual128_init_p1
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x358) */

/* The two starts are defined after _unresolved. */
static s32 fx_dual128_init_p14(FxWaveCtl* ctl, s32 unused, FxDual128Work* w);
static s32 fx_rib_init(void* unused0, s32 unused1, FxRibTop* w);

#define RIB_INIT fx_rib_init
#define RIB_STEP fx_rib_step
#define ORB_INIT fx_dual128_init_p14
#define RIB_TEX 0x3C
#define RIB_ORB_START 0
#define RIB_START 0x25
#define RIB_ORB_END 0x14
#define RIB_S5 0x40
#define RIB_END 0x50
#include "effect/lib/rib/rib_unresolved.inc"

#include "effect/lib/init/fx_dual128_init_p14.inc" /* @text 0x398 */
#include "effect/lib/rib/fx_rib_init.inc" /* @text 0x708 */

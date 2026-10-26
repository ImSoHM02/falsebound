/*
 * Effect module b100. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/streams/fx_streams_init.inc" /* @text 0x40C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC70 */
#include "effect/lib/streams/fx_streams_update.inc" /* @text 0xED0 */
#include "effect/lib/funnel/fx_orbit64c_place_r2.inc" /* @text 0x1EAC */
#include "effect/lib/funnel/fx_orbit64c_draw_r3.inc" /* @text 0x22A0 */
#include "effect/lib/ring/fx_band2c_place.inc" /* @text 0x2624 */
#include "effect/lib/ring/fx_band2_draw_r1.inc" /* @text 0x27E4 */
#include "effect/lib/streams/fx_streams32_place.inc" /* @text 0x2C04 */
#include "effect/lib/streams/fx_streams32_draw.inc" /* @text 0x302C */
#include "effect/lib/ring/fx_sphere64_place.inc" /* @text 0x3580 */
#include "effect/lib/orb/fx_helix64b_draw_r3.inc" /* @text 0x37D4 */
#include "effect/lib/ring/fx_halo33b_place.inc" /* @text 0x3AE8 */
#include "effect/lib/ring/fx_halo33_draw_r3.inc" /* @text 0x3CAC */
#include "effect/lib/streams/fx_streams80_place.inc" /* @text 0x3FB8 */
#include "effect/lib/trail/fx_streams80_draw.inc" /* @text 0x441C */
#include "effect/lib/ring/fx_rings16x2_place.inc" /* @text 0x47BC */
#include "effect/lib/ring/fx_discs16_draw_r1.inc" /* @text 0x4A5C */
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
/* @text 0x30 _unresolved */

#define STR_INIT fx_streams_init
#define STR_TEX 0x59
#define STR_T3 0x26
#define STR_T4 0x28
#define STR_T5 0x41
#define STR_TA 0x64
#define STR_TB 0x87
#define STR_TEND 0xAA
#include "effect/lib/streams/streams_unresolved.inc"

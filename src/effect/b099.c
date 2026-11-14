/* Effect module b099: see effect/effect.h and docs/effect-lib.md. Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/streams/fx_streams_init_p1.inc" /* @text 0x40C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC54 */
#include "effect/lib/streams/fx_streams_update.inc" /* @text 0xEB4 */
#include "effect/lib/funnel/fx_orbit64c_place_r2.inc" /* @text 0x1E90 */
#include "effect/lib/funnel/fx_orbit64c_draw_r3.inc" /* @text 0x2284 */
#include "effect/lib/ring/fx_band2c_place.inc" /* @text 0x2608 */
#include "effect/lib/ring/fx_band2_draw_r1.inc" /* @text 0x27C8 */
#include "effect/lib/streams/fx_streams32_place.inc" /* @text 0x2BE8 */
#include "effect/lib/streams/fx_streams32_draw.inc" /* @text 0x3010 */
#include "effect/lib/ring/fx_sphere64_place.inc" /* @text 0x3564 */
#include "effect/lib/orb/fx_helix64b_draw_r3.inc" /* @text 0x37B8 */
#include "effect/lib/ring/fx_halo33b_place.inc" /* @text 0x3ACC */
#include "effect/lib/ring/fx_halo33_draw_r3.inc" /* @text 0x3C90 */
#include "effect/lib/streams/fx_streams80_place.inc" /* @text 0x3F9C */
#include "effect/lib/trail/fx_streams80_draw.inc" /* @text 0x4400 */
#include "effect/lib/ring/fx_rings16x2_place.inc" /* @text 0x47A0 */
#include "effect/lib/ring/fx_discs16_draw_r1.inc" /* @text 0x4A40 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved */

#define STR_INIT fx_streams_init_p1
#define STR_TEX 0x22
#define STR_T3 0x30
#define STR_T4 0x32
#define STR_T5 0x4B
#define STR_TA 0x78
#define STR_TB 0x9B
#define STR_TEND 0xBE
#include "effect/lib/streams/streams_unresolved.inc"

/*
 * Effect module b018. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x458 fn_68_458 (size 0x77C) */
/* @text 0xBD4 fn_68_BD4 (size 0x1F8) */
#include "effect/lib/line/fx_line_quads.inc" /* @text 0xDCC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x11D0 */
#include "effect/lib/wave/fx_wave_update.inc" /* @text 0x1430 */
#include "effect/lib/wave/fx_wave_rings16_pts.inc" /* @text 0x2030 */
#include "effect/lib/wave/fx_wave_rings16_draw.inc" /* @text 0x233C */
#include "effect/lib/wave/fx_wave_rings16.inc" /* @text 0x2790 */
#include "effect/lib/wave/fx_wave_discs_draw.inc" /* @text 0x29BC */
#include "effect/lib/wave/fx_wave_fields.inc" /* @text 0x2DE4 */
#include "effect/lib/wave/fx_wave_fields_draw.inc" /* @text 0x30AC */
#include "effect/lib/wave/fx_wave_helices.inc" /* @text 0x33E0 */
#include "effect/lib/wave/fx_wave_helices_draw.inc" /* @text 0x36B8 */
#include "effect/lib/wave/fx_wave_table.inc" /* @text 0x3A14 */
#include "effect/lib/wave/fx_wave_table_draw.inc" /* @text 0x3B28 */
#include "effect/lib/wave/fx_wave_ring.inc" /* @text 0x3F0C */
#include "effect/lib/wave/fx_wave_ring_draw.inc" /* @text 0x40E8 */
#include "effect/lib/wave/fx_wave_shape.inc" /* @text 0x43FC */
#include "effect/lib/wave/fx_wave_shape_draw.inc" /* @text 0x45C0 */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x48CC */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4A64 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4C20 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x428) */

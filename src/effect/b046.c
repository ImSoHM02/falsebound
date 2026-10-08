/*
 * Effect module b046. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x39C fn_93_39C (size 0x4F4) */
/* @text 0x890 fn_93_890 (size 0x1FC) */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0xA8C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD20 */
#include "effect/lib/rite/fx_rite_update.inc" /* @text 0xF80 */
#include "effect/lib/rite/fx_rite_u_place.inc" /* @text 0x1C78 */
#include "effect/lib/rite/fx_rite_u_draw.inc" /* @text 0x1DD8 */
#include "effect/lib/rite/fx_rite_l_place.inc" /* @text 0x236C */
#include "effect/lib/rite/fx_rite_l_draw.inc" /* @text 0x2514 */
#include "effect/lib/rite/fx_rite_b_place.inc" /* @text 0x2878 */
#include "effect/lib/rite/fx_rite_b_draw.inc" /* @text 0x2A7C */
#include "effect/lib/rite/fx_rite_v_place.inc" /* @text 0x2E84 */
#include "effect/lib/rite/fx_rite_v_draw.inc" /* @text 0x305C */
#include "effect/lib/rite/fx_rite_w_place.inc" /* @text 0x33F4 */
#include "effect/lib/rite/fx_rite_w_draw.inc" /* @text 0x361C */
#include "effect/lib/rite/fx_rite_h_place.inc" /* @text 0x3980 */
#include "effect/lib/rite/fx_rite_h_draw.inc" /* @text 0x3BCC */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3F0C */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x40A4 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4260 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x36C) */

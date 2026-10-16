/*
 * Effect module b159. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb159.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x13F4 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2604 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2C6C */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x31E0 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x3844 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3F30 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x475C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4CD4 */
#include "effect/lib/strip/fx_strips_step_b159.inc" /* @text 0x52F0 */
#include "effect/lib/strip/fx_b159_bridges_step.inc" /* @text 0x58F8 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x5E5C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x13C4) */

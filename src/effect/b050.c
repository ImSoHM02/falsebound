/*
 * Effect module b050. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xE48 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2058 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x26C0 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2C34 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x3298 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x3984 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x41B0 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4728 */
#include "effect/lib/debris/fx_spinquads_step.inc" /* @text 0x4D44 */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x52F4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_empty.inc" /* @text 0x4 */
/* @text 0x8 _unresolved (size 0xE40) */

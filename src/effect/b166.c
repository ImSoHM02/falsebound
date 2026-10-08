/*
 * Effect module b166. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/prim/fx_blur_step.inc" /* @text 0xE90 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1584 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x1DB0 */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2328 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x2944 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2DEC */
#include "effect/lib/ring/fx_coils_step.inc" /* @text 0x3360 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xE60) */

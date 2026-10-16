/*
 * Effect module b161. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxrkt.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x102C */
#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x1858 */
#include "effect/lib/rkt/fx_rkt_hprisms_step.inc" /* @text 0x1E5C */
#include "effect/lib/rkt/fx_rkt_rings_step.inc" /* @text 0x2518 */
#include "effect/lib/rkt/fx_rkt_beams_step.inc" /* @text 0x2BB4 */
#include "effect/lib/beam/fx_beams2_step.inc" /* @text 0x3110 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x3730 */
#include "effect/lib/prim/fx_screenglow_step.inc" /* @text 0x3BD8 */
#include "effect/lib/prim/fx_blur_step.inc" /* @text 0x4234 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xFFC) */

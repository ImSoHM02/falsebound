/*
 * Effect module z175. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxrkt.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x186C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x1ED4 */
#include "effect/lib/burst/fx_burst_step_z175.inc" /* @text 0x2448 */
#include "effect/lib/rkt/fx_rkt_tubes_step.inc" /* @text 0x2AAC */
#include "effect/lib/rkt/fx_rkt_sparks_step.inc" /* @text 0x316C */
#include "effect/lib/rkt/fx_rkt_hprisms_step.inc" /* @text 0x34E0 */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x3B9C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x4044 */
#include "effect/lib/debris/fx_halos_step.inc" /* @text 0x4660 */
#include "effect/lib/rkt/fx_rkt_flakes_step.inc" /* @text 0x4C54 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x505C */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x5888 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x183C) */

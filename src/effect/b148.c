/*
 * Effect module b148. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xEAC */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x20BC */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2724 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2C98 */
#include "effect/lib/spline/fx_splines_step.inc" /* @text 0x32FC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x39E8 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x4214 */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x478C */
#include "effect/lib/tail/fx_tails_step.inc" /* @text 0x4F5C */
#include "effect/lib/strip/fx_strips_step.inc" /* @text 0x5758 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xE7C) */

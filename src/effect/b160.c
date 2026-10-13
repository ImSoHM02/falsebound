/*
 * Effect module b160. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x122C */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x243C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x2AA4 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x3018 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x367C */
#include "effect/lib/debris/fx_motes_step.inc" /* @text 0x3EA8 */
/* @text 0x4678 fn_229_4678 (size 0x990) */
#include "effect/lib/bolt/fx_bolts_step.inc" /* @text 0x5008 */
/* @text 0x5A40 fn_229_5A40 (size 0x94C) */
#include "effect/lib/ring/fx_rcoils_step.inc" /* @text 0x638C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x11FC) */

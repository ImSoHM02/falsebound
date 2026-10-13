/*
 * Effect module z276. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/orb64/fx_orbs64_init.inc" /* @text 0x5CC */
#include "effect/lib/orb64/fx_orbs64_update.inc" /* @text 0xA90 */
#include "effect/lib/orb64/fx_orbs64_place_a.inc" /* @text 0xF54 */
#include "effect/lib/orb64/fx_orbs64_draw_a.inc" /* @text 0x11E8 */
#include "effect/lib/orb64/fx_orbs64_place_b.inc" /* @text 0x1720 */
#include "effect/lib/orb64/fx_orbs64_draw_b.inc" /* @text 0x19AC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */
/* @text 0x168 _unresolved */

#include "effect/lib/orb64/orb64_unresolved.inc"
#include "effect/lib/misc/fx_init_tex23.inc" /* @text 0x514 */

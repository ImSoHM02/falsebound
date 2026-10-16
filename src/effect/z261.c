/*
 * Effect module z261. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxsup.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/dual256/fx_dual256_init_z261.inc" /* @text 0x4C0 */
#include "effect/lib/sup/fx_sup_init.inc" /* @text 0x838 */
#include "effect/lib/sup/fx_sup_update.inc" /* @text 0xFCC */
#include "effect/lib/sup/fx_sup_disc_place.inc" /* @text 0x1640 */
#include "effect/lib/sup/fx_sup_disc_draw.inc" /* @text 0x17C0 */
#include "effect/lib/sup/fx_sup_rings_place.inc" /* @text 0x1AE4 */
#include "effect/lib/sup/fx_sup_rings_draw.inc" /* @text 0x1CAC */
#include "effect/lib/sup/fx_sup_dome_place.inc" /* @text 0x1F64 */
#include "effect/lib/sup/fx_sup_dome_draw.inc" /* @text 0x20F4 */
#include "effect/lib/sup/fx_sup_motes_place.inc" /* @text 0x25E4 */
#include "effect/lib/sup/fx_sup_motes_draw.inc" /* @text 0x28A4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_r3.inc" /* @text 0x30 */

/* @text 0x160 _unresolved */

#define SUP_WORK FxSupWork
#define SUP_INIT fx_sup_init
#define SUP_UPDATE fx_sup_update
#define SUP_CLOUD_INIT fx_dual256_init_z261
#define SUP_CLOSE 0xFFFE
#define SUP_T_END 0x96
#include "effect/lib/sup/sup_unresolved.inc"

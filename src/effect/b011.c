/*
 * Effect module b011. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb7.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/b7/fx_b7_part_init.inc" /* @text 0x420 */
/* @text 0x640 fn_62_640 (size 0x310) */
#include "effect/lib/b7/fx_b7_a_init.inc" /* @text 0x950 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE50 */
#include "effect/lib/b7/fx_b7_a_update.inc" /* @text 0x10B0 */
#include "effect/lib/b7/fx_b7_disc_place.inc" /* @text 0x15F0 */
#include "effect/lib/b7/fx_b7_disc_draw.inc" /* @text 0x183C */
#include "effect/lib/b7/fx_b7_rings_place.inc" /* @text 0x1C48 */
#include "effect/lib/b7/fx_b7_rings_draw.inc" /* @text 0x2128 */
#include "effect/lib/b7/fx_b7_band_place.inc" /* @text 0x289C */
#include "effect/lib/b7/fx_b7_band_draw.inc" /* @text 0x2AF0 */
#include "effect/lib/b7/fx_b7_b_step.inc" /* @text 0x2F20 */
#include "effect/lib/b7/fx_b7_sprites_place.inc" /* @text 0x3308 */
#include "effect/lib/b7/fx_b7_sprites_draw.inc" /* @text 0x376C */
#include "effect/lib/b7/fx_b7_rings5_place.inc" /* @text 0x3D14 */
#include "effect/lib/b7/fx_b7_rings5_draw.inc" /* @text 0x402C */
#include "effect/lib/b7/fx_b7_pairs_place.inc" /* @text 0x45A0 */
#include "effect/lib/b7/fx_b7_pairs_draw.inc" /* @text 0x4898 */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4BD4 */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4CD8 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x50D0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x3E0) */

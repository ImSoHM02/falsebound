/*
 * Effect module b007. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxb7.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x450 fn_58_450 (size 0x220) */
#include "effect/lib/b7/fx_b7_b_init.inc" /* @text 0x670 */
#include "effect/lib/b7/fx_b7_a_init.inc" /* @text 0x998 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE98 */
#include "effect/lib/b7/fx_b7_a_update.inc" /* @text 0x10F8 */
#include "effect/lib/b7/fx_b7_disc_place.inc" /* @text 0x1638 */
#include "effect/lib/b7/fx_b7_disc_draw.inc" /* @text 0x1884 */
#include "effect/lib/b7/fx_b7_rings_place.inc" /* @text 0x1C90 */
#include "effect/lib/b7/fx_b7_rings_draw.inc" /* @text 0x2170 */
#include "effect/lib/b7/fx_b7_band_place.inc" /* @text 0x28E4 */
#include "effect/lib/b7/fx_b7_band_draw.inc" /* @text 0x2B38 */
#include "effect/lib/b7/fx_b7_b_step.inc" /* @text 0x2F68 */
#include "effect/lib/b7/fx_b7_sprites_place.inc" /* @text 0x3350 */
#include "effect/lib/b7/fx_b7_sprites_draw.inc" /* @text 0x37B4 */
#include "effect/lib/b7/fx_b7_rings5_place.inc" /* @text 0x3D5C */
#include "effect/lib/b7/fx_b7_rings5_draw.inc" /* @text 0x4074 */
#include "effect/lib/b7/fx_b7_pairs_place.inc" /* @text 0x45E8 */
#include "effect/lib/b7/fx_b7_pairs_draw.inc" /* @text 0x48E0 */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4C1C */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4D20 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x5118 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
/* @text 0x4 _epilog (size 0x44) */
/* @text 0x48 _unresolved (size 0x408) */

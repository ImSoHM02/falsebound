/*
 * Effect module z121. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvz.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x384) */
#include "effect/lib/init/fx_ten_init.inc" /* @text 0x4E4 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x6DC */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0x878 */
/* @text 0xC00 fn_29_C00 (size 0x8A0) */
/* @text 0x14A0 fn_29_14A0 (size 0x92C) */
#include "effect/lib/vz/fx_vz121_band_place.inc" /* @text 0x1DCC */
/* @text 0x224C fn_29_224C (size 0x858) */
/* @text 0x2AA4 fn_29_2AA4 (size 0x2CC) */
/* @text 0x2D70 fn_29_2D70 (size 0x350) */
#include "effect/lib/ring/fx_cyls16_place_r2.inc" /* @text 0x30C0 */
/* @text 0x3360 fn_29_3360 (size 0x2B4) */
#include "effect/lib/ring/fx_pairs160_place_r3.inc" /* @text 0x3614 */
/* @text 0x37C4 fn_29_37C4 (size 0x4D8) */
#include "effect/lib/orb/fx_orbrings16_place_z069_r2.inc" /* @text 0x3C9C */
#include "effect/lib/orb/fx_orbs100_draw_r2.inc" /* @text 0x3F68 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

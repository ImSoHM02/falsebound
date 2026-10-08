/*
 * Effect module b134. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x480 */
/* @text 0x6E0 fn_135_6E0 (size 0x77C) */
/* @text 0xE5C fn_135_E5C (size 0xE64) */
/* @text 0x1CC0 fn_135_1CC0 (size 0x3F4) */
/* @text 0x20B4 fn_135_20B4 (size 0x384) */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x2438 */
/* @text 0x25F8 fn_135_25F8 (size 0x420) */
/* @text 0x2A18 fn_135_2A18 (size 0x3AC) */
/* @text 0x2DC4 fn_135_2DC4 (size 0x53C) */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x3300 */
/* @text 0x3554 fn_135_3554 (size 0x314) */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x3868 */
/* @text 0x3A2C fn_135_3A2C (size 0x30C) */
/* @text 0x3D38 fn_135_3D38 (size 0x414) */
/* @text 0x414C fn_135_414C (size 0x384) */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x44D0 */
/* @text 0x4770 fn_135_4770 (size 0x424) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x450) */

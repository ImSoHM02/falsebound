/*
 * Effect module b156. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x408 fn_150_408 (size 0x76C) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xB74 */
/* @text 0xDD4 fn_150_DD4 (size 0xE64) */
/* @text 0x1C38 fn_150_1C38 (size 0x3F4) */
/* @text 0x202C fn_150_202C (size 0x384) */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x23B0 */
/* @text 0x2570 fn_150_2570 (size 0x420) */
/* @text 0x2990 fn_150_2990 (size 0x3AC) */
/* @text 0x2D3C fn_150_2D3C (size 0x53C) */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x3278 */
/* @text 0x34CC fn_150_34CC (size 0x314) */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x37E0 */
/* @text 0x39A4 fn_150_39A4 (size 0x30C) */
/* @text 0x3CB0 fn_150_3CB0 (size 0x414) */
/* @text 0x40C4 fn_150_40C4 (size 0x384) */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x4448 */
/* @text 0x46E8 fn_150_46E8 (size 0x424) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3D8) */

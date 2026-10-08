/*
 * Effect module b133. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x4F8 fn_134_4F8 (size 0x778) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xC70 */
/* @text 0xED0 fn_134_ED0 (size 0xE64) */
/* @text 0x1D34 fn_134_1D34 (size 0x3F4) */
/* @text 0x2128 fn_134_2128 (size 0x384) */
#include "effect/lib/ring/fx_band2_place.inc" /* @text 0x24AC */
/* @text 0x266C fn_134_266C (size 0x420) */
/* @text 0x2A8C fn_134_2A8C (size 0x3AC) */
/* @text 0x2E38 fn_134_2E38 (size 0x53C) */
#include "effect/lib/orb/fx_helix64b_place.inc" /* @text 0x3374 */
/* @text 0x35C8 fn_134_35C8 (size 0x314) */
#include "effect/lib/ring/fx_halo33_place.inc" /* @text 0x38DC */
/* @text 0x3AA0 fn_134_3AA0 (size 0x30C) */
/* @text 0x3DAC fn_134_3DAC (size 0x414) */
/* @text 0x41C0 fn_134_41C0 (size 0x384) */
#include "effect/lib/ring/fx_discs16_place.inc" /* @text 0x4544 */
/* @text 0x47E4 fn_134_47E4 (size 0x424) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x4C8) */

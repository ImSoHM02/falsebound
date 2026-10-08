/*
 * Effect module b165. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xE28 */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x2038 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x26A0 */
/* @text 0x2C14 fn_231_2C14 (size 0x6EC) */
/* @text 0x3300 fn_231_3300 (size 0x82C) */
/* @text 0x3B2C fn_231_3B2C (size 0x578) */
/* @text 0x40A4 fn_231_40A4 (size 0x61C) */
/* @text 0x46C0 fn_231_46C0 (size 0x51C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0xDF8) */

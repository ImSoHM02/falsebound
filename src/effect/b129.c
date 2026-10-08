/*
 * Effect module b129. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3B4 fn_131_3B4 (size 0x604) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x9B8 */
/* @text 0xC18 fn_131_C18 (size 0xA1C) */
/* @text 0x1634 fn_131_1634 (size 0x2A4) */
#include "effect/lib/sprite/fx_sparks128_draw_r1.inc" /* @text 0x18D8 */
#include "effect/lib/misc/fx_streak1_place.inc" /* @text 0x1BE4 */
/* @text 0x1CAC fn_131_1CAC (size 0x400) */
/* @text 0x20AC fn_131_20AC (size 0x570) */
/* @text 0x261C fn_131_261C (size 0x7E0) */
#include "effect/lib/prim/fx_pulses4_step.inc" /* @text 0x2DFC */
/* @text 0x2FA4 fn_131_2FA4 (size 0x650) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* @text 0x48 _unresolved (size 0x36C) */

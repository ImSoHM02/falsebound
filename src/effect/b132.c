/*
 * Effect module b132. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3B0 fn_133_3B0 (size 0x604) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x9B4 */
/* @text 0xC14 fn_133_C14 (size 0xA1C) */
/* @text 0x1630 fn_133_1630 (size 0x2A4) */
#include "effect/lib/sprite/fx_sparks128_draw_r1.inc" /* @text 0x18D4 */
#include "effect/lib/misc/fx_streak1_place.inc" /* @text 0x1BE0 */
/* @text 0x1CA8 fn_133_1CA8 (size 0x400) */
/* @text 0x20A8 fn_133_20A8 (size 0x570) */
/* @text 0x2618 fn_133_2618 (size 0x7E0) */
#include "effect/lib/prim/fx_pulses4_step.inc" /* @text 0x2DF8 */
/* @text 0x2FA0 fn_133_2FA0 (size 0x650) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* @text 0x48 _unresolved (size 0x368) */

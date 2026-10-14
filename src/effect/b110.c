/*
 * Effect module b110. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x3D8 */
/* @text 0x638 fn_116_638 (size 0x400) */
/* @text 0xA38 fn_116_A38 (size 0x468) */
/* @text 0xEA0 fn_116_EA0 (size 0x380) */
/* @text 0x1220 fn_116_1220 (size 0x59C) */
/* @text 0x17BC fn_116_17BC (size 0x240) */
/* @text 0x19FC fn_116_19FC (size 0x570) */
#include "effect/lib/burst/fx_burst_q_init.inc" /* @text 0x1F6C */
#include "effect/lib/burst/fx_burst_q_update.inc" /* @text 0x247C */
#include "effect/lib/ring/fx_rings12_place.inc" /* @text 0x28F4 */
#include "effect/lib/burst/fx_burst_q_rings_draw.inc" /* @text 0x2B34 */
#include "effect/lib/ring/fx_pairs192_place.inc" /* @text 0x3024 */
#include "effect/lib/burst/fx_burst_q_pairs_draw.inc" /* @text 0x320C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3A8) */

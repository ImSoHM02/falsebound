/*
 * Effect module b175. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3BC fn_160_3BC (size 0x508) */
/* @text 0x8C4 fn_160_8C4 (size 0x1FC) */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0xAC0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD54 */
/* @text 0xFB4 fn_160_FB4 (size 0xCF8) */
/* @text 0x1CAC fn_160_1CAC (size 0x160) */
/* @text 0x1E0C fn_160_1E0C (size 0x594) */
/* @text 0x23A0 fn_160_23A0 (size 0x1A8) */
/* @text 0x2548 fn_160_2548 (size 0x364) */
/* @text 0x28AC fn_160_28AC (size 0x204) */
/* @text 0x2AB0 fn_160_2AB0 (size 0x408) */
/* @text 0x2EB8 fn_160_2EB8 (size 0x1D8) */
/* @text 0x3090 fn_160_3090 (size 0x398) */
/* @text 0x3428 fn_160_3428 (size 0x228) */
/* @text 0x3650 fn_160_3650 (size 0x364) */
/* @text 0x39B4 fn_160_39B4 (size 0x24C) */
/* @text 0x3C00 fn_160_3C00 (size 0x340) */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3F40 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x40D8 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4294 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x38C) */

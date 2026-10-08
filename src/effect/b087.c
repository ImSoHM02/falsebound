/*
 * Effect module b087. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x410 fn_101_410 (size 0x500) */
/* @text 0x910 fn_101_910 (size 0x1F8) */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0xB08 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD9C */
/* @text 0xFFC fn_101_FFC (size 0xCF8) */
/* @text 0x1CF4 fn_101_1CF4 (size 0x160) */
/* @text 0x1E54 fn_101_1E54 (size 0x594) */
/* @text 0x23E8 fn_101_23E8 (size 0x1A8) */
/* @text 0x2590 fn_101_2590 (size 0x364) */
/* @text 0x28F4 fn_101_28F4 (size 0x204) */
/* @text 0x2AF8 fn_101_2AF8 (size 0x408) */
/* @text 0x2F00 fn_101_2F00 (size 0x1D8) */
/* @text 0x30D8 fn_101_30D8 (size 0x398) */
/* @text 0x3470 fn_101_3470 (size 0x228) */
/* @text 0x3698 fn_101_3698 (size 0x364) */
/* @text 0x39FC fn_101_39FC (size 0x24C) */
/* @text 0x3C48 fn_101_3C48 (size 0x340) */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3F88 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4120 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x42DC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3E0) */

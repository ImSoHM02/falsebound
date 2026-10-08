/*
 * Effect module b046. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x39C fn_93_39C (size 0x4F4) */
/* @text 0x890 fn_93_890 (size 0x1FC) */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0xA8C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD20 */
/* @text 0xF80 fn_93_F80 (size 0xCF8) */
/* @text 0x1C78 fn_93_1C78 (size 0x160) */
/* @text 0x1DD8 fn_93_1DD8 (size 0x594) */
/* @text 0x236C fn_93_236C (size 0x1A8) */
/* @text 0x2514 fn_93_2514 (size 0x364) */
/* @text 0x2878 fn_93_2878 (size 0x204) */
/* @text 0x2A7C fn_93_2A7C (size 0x408) */
/* @text 0x2E84 fn_93_2E84 (size 0x1D8) */
/* @text 0x305C fn_93_305C (size 0x398) */
/* @text 0x33F4 fn_93_33F4 (size 0x228) */
/* @text 0x361C fn_93_361C (size 0x364) */
/* @text 0x3980 fn_93_3980 (size 0x24C) */
/* @text 0x3BCC fn_93_3BCC (size 0x340) */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3F0C */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x40A4 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4260 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x36C) */

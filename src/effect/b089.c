/*
 * Effect module b089. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3BC fn_103_3BC (size 0x4E8) */
/* @text 0x8A4 fn_103_8A4 (size 0x1F8) */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0xA9C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD30 */
/* @text 0xF90 fn_103_F90 (size 0xCF8) */
/* @text 0x1C88 fn_103_1C88 (size 0x160) */
/* @text 0x1DE8 fn_103_1DE8 (size 0x594) */
/* @text 0x237C fn_103_237C (size 0x1A8) */
/* @text 0x2524 fn_103_2524 (size 0x364) */
/* @text 0x2888 fn_103_2888 (size 0x204) */
/* @text 0x2A8C fn_103_2A8C (size 0x408) */
/* @text 0x2E94 fn_103_2E94 (size 0x1D8) */
/* @text 0x306C fn_103_306C (size 0x398) */
/* @text 0x3404 fn_103_3404 (size 0x228) */
/* @text 0x362C fn_103_362C (size 0x364) */
/* @text 0x3990 fn_103_3990 (size 0x24C) */
/* @text 0x3BDC fn_103_3BDC (size 0x340) */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3F1C */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x40B4 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4270 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x38C) */

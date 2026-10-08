/*
 * Effect module b121. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x39C fn_123_39C (size 0x500) */
/* @text 0x89C fn_123_89C (size 0x1F8) */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0xA94 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xD28 */
/* @text 0xF88 fn_123_F88 (size 0xCF8) */
/* @text 0x1C80 fn_123_1C80 (size 0x160) */
/* @text 0x1DE0 fn_123_1DE0 (size 0x594) */
/* @text 0x2374 fn_123_2374 (size 0x1A8) */
/* @text 0x251C fn_123_251C (size 0x364) */
/* @text 0x2880 fn_123_2880 (size 0x204) */
/* @text 0x2A84 fn_123_2A84 (size 0x408) */
/* @text 0x2E8C fn_123_2E8C (size 0x1D8) */
/* @text 0x3064 fn_123_3064 (size 0x398) */
/* @text 0x33FC fn_123_33FC (size 0x228) */
/* @text 0x3624 fn_123_3624 (size 0x364) */
/* @text 0x3988 fn_123_3988 (size 0x24C) */
/* @text 0x3BD4 fn_123_3BD4 (size 0x340) */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x3F14 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x40AC */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4268 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x36C) */

/*
 * Effect module b107. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x650 fn_115_650 (size 0x72C) */
/* @text 0xD7C fn_115_D7C (size 0xA68) */
#include "effect/lib/grid/fx_grid24_place_n2.inc" /* @text 0x17E4 */
/* @text 0x1C80 fn_115_1C80 (size 0x558) */
/* @text 0x21D8 fn_115_21D8 (size 0x2CC) */
/* @text 0x24A4 fn_115_24A4 (size 0x378) */
#include "effect/lib/volley/fx_volley_trail_place_r2.inc" /* @text 0x281C */
/* @text 0x2A7C fn_115_2A7C (size 0x378) */
/* @text 0x2DF4 fn_115_2DF4 (size 0x180) */
#include "effect/lib/sprite/fx_sparks128_draw_r3.inc" /* @text 0x2F74 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x620) */

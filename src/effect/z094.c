/*
 * Effect module z094. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxvolley.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x21C _unresolved (size 0x4C4) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x6E0 */
/* @text 0x940 fn_25_940 (size 0x65C) */
/* @text 0xF9C fn_25_F9C (size 0xB0C) */
#include "effect/lib/volley/fx_volley_place_r1.inc" /* @text 0x1AA8 */
#include "effect/lib/volley/fx_volley_disc_draw_r1.inc" /* @text 0x1D78 */
#include "effect/lib/volley/fx_volley_trail_place_r1.inc" /* @text 0x22CC */
#include "effect/lib/volley/fx_volley_trail_draw_r1.inc" /* @text 0x252C */
/* @text 0x2890 fn_25_2890 (size 0x1E4) */
/* @text 0x2A74 fn_25_2A74 (size 0x3D4) */
/* @text 0x2E48 fn_25_2E48 (size 0x20C) */
/* @text 0x3054 fn_25_3054 (size 0x708) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 fn_25_40 (size 0x1DC) */

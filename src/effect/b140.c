/*
 * Effect module b140. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x364 fn_140_364 (size 0x604) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x968 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xB04 */
/* @text 0xE8C fn_140_E8C (size 0xB24) */
/* @text 0x19B0 fn_140_19B0 (size 0x214) */
/* @text 0x1BC4 fn_140_1BC4 (size 0x7A4) */
/* @text 0x2368 fn_140_2368 (size 0x1A4) */
/* @text 0x250C fn_140_250C (size 0x40C) */
/* @text 0x2918 fn_140_2918 (size 0x244) */
/* @text 0x2B5C fn_140_2B5C (size 0x3FC) */
/* @text 0x2F58 fn_140_2F58 (size 0x198) */
/* @text 0x30F0 fn_140_30F0 (size 0x3D8) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x334) */

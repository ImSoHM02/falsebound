/*
 * Effect module b037. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x35C fn_87_35C (size 0x604) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x960 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xAFC */
/* @text 0xE84 fn_87_E84 (size 0xB24) */
/* @text 0x19A8 fn_87_19A8 (size 0x214) */
/* @text 0x1BBC fn_87_1BBC (size 0x7A4) */
/* @text 0x2360 fn_87_2360 (size 0x1A4) */
/* @text 0x2504 fn_87_2504 (size 0x40C) */
/* @text 0x2910 fn_87_2910 (size 0x244) */
/* @text 0x2B54 fn_87_2B54 (size 0x3FC) */
/* @text 0x2F50 fn_87_2F50 (size 0x198) */
/* @text 0x30E8 fn_87_30E8 (size 0x3D8) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x32C) */

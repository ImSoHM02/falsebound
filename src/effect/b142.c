/*
 * Effect module b142. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3D8 fn_142_3D8 (size 0x60C) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x9E4 */
#include "effect/lib/prim/fx_quad_screen_uv2.inc" /* @text 0xB80 */
/* @text 0xF08 fn_142_F08 (size 0xB24) */
/* @text 0x1A2C fn_142_1A2C (size 0x214) */
/* @text 0x1C40 fn_142_1C40 (size 0x7A4) */
/* @text 0x23E4 fn_142_23E4 (size 0x1A4) */
/* @text 0x2588 fn_142_2588 (size 0x40C) */
/* @text 0x2994 fn_142_2994 (size 0x244) */
/* @text 0x2BD8 fn_142_2BD8 (size 0x3FC) */
/* @text 0x2FD4 fn_142_2FD4 (size 0x198) */
/* @text 0x316C fn_142_316C (size 0x3D8) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x3A8) */

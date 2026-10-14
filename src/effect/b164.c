/*
 * Effect module b164. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x52C fn_155_52C (size 0x854) */
/* @text 0xD80 fn_155_D80 (size 0x1E0) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF60 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x10FC */
/* @text 0x1478 fn_155_1478 (size 0xA6C) */
/* @text 0x1EE4 fn_155_1EE4 (size 0x3B0) */
/* @text 0x2294 fn_155_2294 (size 0x67C) */
/* @text 0x2910 fn_155_2910 (size 0x2CC) */
/* @text 0x2BDC fn_155_2BDC (size 0x390) */
#include "effect/lib/ring/fx_cyls16_place.inc" /* @text 0x2F6C */
/* @text 0x320C fn_155_320C (size 0x2B0) */
#include "effect/lib/ring/fx_pairs160_place.inc" /* @text 0x34BC */
/* @text 0x366C fn_155_366C (size 0x538) */
/* @text 0x3BA4 fn_155_3BA4 (size 0x2E8) */
#include "effect/lib/orb/fx_orbs100_draw.inc" /* @text 0x3E8C */
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x41D4 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x4FC) */

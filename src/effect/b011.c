/*
 * Effect module b011. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x420 fn_62_420 (size 0x220) */
/* @text 0x640 fn_62_640 (size 0x310) */
/* @text 0x950 fn_62_950 (size 0x500) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE50 */
/* @text 0x10B0 fn_62_10B0 (size 0x540) */
/* @text 0x15F0 fn_62_15F0 (size 0x24C) */
/* @text 0x183C fn_62_183C (size 0x40C) */
/* @text 0x1C48 fn_62_1C48 (size 0x4E0) */
/* @text 0x2128 fn_62_2128 (size 0x774) */
/* @text 0x289C fn_62_289C (size 0x254) */
/* @text 0x2AF0 fn_62_2AF0 (size 0x430) */
/* @text 0x2F20 fn_62_2F20 (size 0x3E8) */
/* @text 0x3308 fn_62_3308 (size 0x464) */
/* @text 0x376C fn_62_376C (size 0x5A8) */
/* @text 0x3D14 fn_62_3D14 (size 0x318) */
/* @text 0x402C fn_62_402C (size 0x574) */
/* @text 0x45A0 fn_62_45A0 (size 0x2F8) */
/* @text 0x4898 fn_62_4898 (size 0x33C) */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4BD4 */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4CD8 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x50D0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x3E0) */

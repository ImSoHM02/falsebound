/*
 * Effect module b007. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x450 fn_58_450 (size 0x220) */
/* @text 0x670 fn_58_670 (size 0x328) */
/* @text 0x998 fn_58_998 (size 0x500) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE98 */
/* @text 0x10F8 fn_58_10F8 (size 0x540) */
/* @text 0x1638 fn_58_1638 (size 0x24C) */
/* @text 0x1884 fn_58_1884 (size 0x40C) */
/* @text 0x1C90 fn_58_1C90 (size 0x4E0) */
/* @text 0x2170 fn_58_2170 (size 0x774) */
/* @text 0x28E4 fn_58_28E4 (size 0x254) */
/* @text 0x2B38 fn_58_2B38 (size 0x430) */
/* @text 0x2F68 fn_58_2F68 (size 0x3E8) */
/* @text 0x3350 fn_58_3350 (size 0x464) */
/* @text 0x37B4 fn_58_37B4 (size 0x5A8) */
/* @text 0x3D5C fn_58_3D5C (size 0x318) */
/* @text 0x4074 fn_58_4074 (size 0x574) */
/* @text 0x45E8 fn_58_45E8 (size 0x2F8) */
/* @text 0x48E0 fn_58_48E0 (size 0x33C) */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4C1C */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4D20 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x5118 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
/* @text 0x4 _epilog (size 0x44) */
/* @text 0x48 _unresolved (size 0x408) */

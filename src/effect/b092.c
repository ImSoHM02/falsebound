/*
 * Effect module b092. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x40C) */
/* @text 0x43C fn_105_43C (size 0x9B0) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xDEC */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xF88 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x11E8 */
/* @text 0x1564 fn_105_1564 (size 0xB88) */
/* @text 0x20EC fn_105_20EC (size 0x2DC) */
/* @text 0x23C8 fn_105_23C8 (size 0x5A8) */
/* @text 0x2970 fn_105_2970 (size 0x328) */
/* @text 0x2C98 fn_105_2C98 (size 0x370) */
/* @text 0x3008 fn_105_3008 (size 0x248) */
/* @text 0x3250 fn_105_3250 (size 0x42C) */
/* @text 0x367C fn_105_367C (size 0x454) */
/* @text 0x3AD0 fn_105_3AD0 (size 0x3BC) */
/* @text 0x3E8C fn_105_3E8C (size 0x20C) */
/* @text 0x4098 fn_105_4098 (size 0x314) */
#include "effect/lib/wave/fx_wave_pair.inc" /* @text 0x43AC */
/* @text 0x44FC fn_105_44FC (size 0x3C0) */
/* @text 0x48BC fn_105_48BC (size 0x26C) */
/* @text 0x4B28 fn_105_4B28 (size 0x42C) */

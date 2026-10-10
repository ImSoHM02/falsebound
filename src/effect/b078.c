/*
 * Effect module b078. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_fn_init2.inc" /* @text 0x3C8 */
#include "effect/lib/funnel/fx_fn_init2b.inc" /* @text 0xC7C */
/* @text 0x1490 fn_96_1490 (size 0x858) */
/* @text 0x1CE8 fn_96_1CE8 (size 0xA6C) */
/* @text 0x2754 fn_96_2754 (size 0x3B0) */
/* @text 0x2B04 fn_96_2B04 (size 0x67C) */
/* @text 0x3180 fn_96_3180 (size 0x2CC) */
/* @text 0x344C fn_96_344C (size 0x390) */
#include "effect/lib/ring/fx_cyls16_place.inc" /* @text 0x37DC */
/* @text 0x3A7C fn_96_3A7C (size 0x2B0) */
#include "effect/lib/ring/fx_pairs160_place.inc" /* @text 0x3D2C */
/* @text 0x3EDC fn_96_3EDC (size 0x538) */
/* @text 0x4414 fn_96_4414 (size 0x2E8) */
#include "effect/lib/orb/fx_orbs100_draw.inc" /* @text 0x46FC */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x398) */

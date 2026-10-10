/*
 * Effect module b106. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/funnel/fx_fn_init2.inc" /* @text 0x3C8 */
#include "effect/lib/funnel/fx_fn_init2b.inc" /* @text 0xC7C */
/* @text 0x1490 fn_114_1490 (size 0x84C) */
/* @text 0x1CDC fn_114_1CDC (size 0xA6C) */
/* @text 0x2748 fn_114_2748 (size 0x3B0) */
/* @text 0x2AF8 fn_114_2AF8 (size 0x67C) */
/* @text 0x3174 fn_114_3174 (size 0x2CC) */
/* @text 0x3440 fn_114_3440 (size 0x390) */
#include "effect/lib/ring/fx_cyls16_place.inc" /* @text 0x37D0 */
/* @text 0x3A70 fn_114_3A70 (size 0x2B0) */
#include "effect/lib/ring/fx_pairs160_place.inc" /* @text 0x3D20 */
/* @text 0x3ED0 fn_114_3ED0 (size 0x538) */
/* @text 0x4408 fn_114_4408 (size 0x2E8) */
#include "effect/lib/orb/fx_orbs100_draw.inc" /* @text 0x46F0 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x398) */

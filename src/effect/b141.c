/*
 * Effect module b141. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x3AC fn_141_3AC (size 0x370) */
/* @text 0x71C fn_141_71C (size 0x600) */
/* @text 0xD1C fn_141_D1C (size 0x370) */
/* @text 0x108C fn_141_108C (size 0x2F4) */
/* @text 0x1380 fn_141_1380 (size 0x3A4) */
#include "effect/lib/ring/fx_motes128d_place_r2.inc" /* @text 0x1724 */
#include "effect/lib/orb/fx_orbs256_draw_n3.inc" /* @text 0x1918 */
/* @text 0x1CC0 fn_141_1CC0 (size 0x1A4) */
#include "effect/lib/orb/fx_orbs_draw_a_r4.inc" /* @text 0x1E64 */
/* @text 0x2168 fn_141_2168 (size 0x270) */
/* @text 0x23D8 fn_141_23D8 (size 0x1EC) */
#include "effect/lib/orb/fx_orbs256_draw_r1.inc" /* @text 0x25C4 */
#include "effect/lib/part/fx_swarm256_place_r1.inc" /* @text 0x296C */
#include "effect/lib/orb/fx_orbs_draw_a_r3.inc" /* @text 0x2B08 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x37C) */

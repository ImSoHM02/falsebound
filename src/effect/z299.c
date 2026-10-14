/*
 * Effect module z299. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x400) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x560 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x6FC */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x95C */
/* @text 0xCD8 fn_50_CD8 (size 0x4E8) */
/* @text 0x11C0 fn_50_11C0 (size 0x3F8) */
/* @text 0x15B8 fn_50_15B8 (size 0x39C) */
#include "effect/lib/funnel/fx_orbit64_draw_r3.inc" /* @text 0x1954 */
/* @text 0x1D10 fn_50_1D10 (size 0x164) */
/* @text 0x1E74 fn_50_1E74 (size 0x3EC) */
/* @text 0x2260 fn_50_2260 (size 0x3F4) */
/* @text 0x2654 fn_50_2654 (size 0x810) */
/* @text 0x2E64 fn_50_2E64 (size 0x1E8) */
/* @text 0x304C fn_50_304C (size 0x46C) */
#include "effect/lib/mz/fx_mz_init.inc" /* @text 0x34B8 */
#include "effect/lib/mz/fx_mz_update.inc" /* @text 0x3B00 */
#include "effect/lib/mz/fx_mz_place.inc" /* @text 0x4180 */
#include "effect/lib/mz/fx_mz_draw.inc" /* @text 0x43F8 */
#include "effect/lib/ring/fx_motes128e_place_r1.inc" /* @text 0x4990 */
#include "effect/lib/funnel/fx_swarm128f_draw_r4.inc" /* @text 0x4BD0 */
#include "effect/lib/funnel/fx_orbit64b_place_r5.inc" /* @text 0x4FF8 */
#include "effect/lib/funnel/fx_orbit64_draw_r5.inc" /* @text 0x53DC */
#include "effect/lib/ring/fx_band2b_place_r2.inc" /* @text 0x5794 */
#include "effect/lib/ring/fx_disc_draw_n1.inc" /* @text 0x58F8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

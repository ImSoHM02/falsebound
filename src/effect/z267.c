/*
 * Effect module z267. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x3E8) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x548 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x6E4 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x944 */
/* @text 0xCC0 fn_42_CC0 (size 0x68C) */
/* @text 0x134C fn_42_134C (size 0xCB8) */
#include "effect/lib/mb/fx_mb_place_r2.inc" /* @text 0x2004 */
/* @text 0x2268 fn_42_2268 (size 0x56C) */
#include "effect/lib/orb/fx_model8_mtx_r9.inc" /* @text 0x27D4 */
/* @text 0x2AB0 fn_42_2AB0 (size 0x314) */
/* @text 0x2DC4 fn_42_2DC4 (size 0x1E4) */
/* @text 0x2FA8 fn_42_2FA8 (size 0x318) */
#include "effect/lib/scr9/fx_scr9_place_r2.inc" /* @text 0x32C0 */
/* @text 0x35E4 fn_42_35E4 (size 0x460) */
/* @text 0x3A44 fn_42_3A44 (size 0x208) */
#include "effect/lib/orb/fx_helix64b_draw_n1.inc" /* @text 0x3C4C */
/* @text 0x3F60 fn_42_3F60 (size 0x1BC) */
#include "effect/lib/ring/fx_band2_draw_r2.inc" /* @text 0x411C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

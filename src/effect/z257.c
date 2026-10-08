/*
 * Effect module z257. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x520) */
#include "effect/lib/init/fx_ten_init_p1.inc" /* @text 0x680 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x874 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA10 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xC70 */
/* @text 0xFEC fn_40_FEC (size 0x4E8) */
/* @text 0x14D4 fn_40_14D4 (size 0x3F8) */
/* @text 0x18CC fn_40_18CC (size 0x39C) */
#include "effect/lib/funnel/fx_orbit64_draw_r3.inc" /* @text 0x1C68 */
/* @text 0x2024 fn_40_2024 (size 0x164) */
/* @text 0x2188 fn_40_2188 (size 0x3EC) */
/* @text 0x2574 fn_40_2574 (size 0x3F4) */
/* @text 0x2968 fn_40_2968 (size 0x810) */
/* @text 0x3178 fn_40_3178 (size 0x1E8) */
/* @text 0x3360 fn_40_3360 (size 0x46C) */
/* @text 0x37CC fn_40_37CC (size 0x854) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

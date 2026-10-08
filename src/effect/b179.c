/*
 * Effect module b179. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/init/fx_fade_init.inc" /* @text 0x3B0 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x450 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x5EC */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x84C */
/* @text 0xBC8 fn_162_BC8 (size 0xBAC) */
/* @text 0x1774 fn_162_1774 (size 0x71C) */
/* @text 0x1E90 fn_162_1E90 (size 0x368) */
/* @text 0x21F8 fn_162_21F8 (size 0x57C) */
#include "effect/lib/ring/fx_sphere32_place_r1.inc" /* @text 0x2774 */
/* @text 0x2968 fn_162_2968 (size 0x388) */
/* @text 0x2CF0 fn_162_2CF0 (size 0x218) */
/* @text 0x2F08 fn_162_2F08 (size 0x2F8) */
/* @text 0x3200 fn_162_3200 (size 0xFC) */
/* @text 0x32FC fn_162_32FC (size 0x928) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg.inc" /* @text 0x4 */
/* @text 0x28 _unresolved (size 0x388) */

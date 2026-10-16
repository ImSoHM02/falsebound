/*
 * Effect module z171. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x290 _unresolved (size 0x660) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x8F0 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA8C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xCEC */
/* @text 0x1068 fn_37_1068 (size 0xD70) */
/* @text 0x1DD8 fn_37_1DD8 (size 0x290) */
/* @text 0x2068 fn_37_2068 (size 0x102C) */
/* @text 0x3094 fn_37_3094 (size 0x2A8) */
#include "effect/lib/scr/fx_scrgrid_draw_r3.inc" /* @text 0x333C */
#include "effect/lib/orb/fx_model8_mtx_r7.inc" /* @text 0x38E4 */
#include "effect/lib/orb/fx_model8_draw_r3.inc" /* @text 0x3C0C */
/* @text 0x3F7C fn_37_3F7C (size 0x3CC) */
/* @text 0x4348 fn_37_4348 (size 0x39C) */
#include "effect/lib/ring/fx_rings2_pair_place_r1.inc" /* @text 0x46E4 */
/* @text 0x4840 fn_37_4840 (size 0x38C) */
/* @text 0x4BCC fn_37_4BCC (size 0x2D0) */
/* @text 0x4E9C fn_37_4E9C (size 0x374) */
/* @text 0x5210 fn_37_5210 (size 0x734) */
/* @text 0x5944 fn_37_5944 (size 0x2DC) */
/* @text 0x5C20 fn_37_5C20 (size 0x480) */
#include "effect/lib/ring/fx_sphere32_place_r3.inc" /* @text 0x60A0 */
/* @text 0x6294 fn_37_6294 (size 0x394) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light34.inc" /* @text 0x4 */
/* @text 0x48 fn_37_48 (size 0x248) */

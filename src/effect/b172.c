/*
 * Effect module b172. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x440 fn_158_440 (size 0x8B4) */
/* @text 0xCF4 fn_158_CF4 (size 0x814) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1508 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x16A4 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1938 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1B98 */
/* @text 0x1F14 fn_158_1F14 (size 0x420) */
/* @text 0x2334 fn_158_2334 (size 0x8E0) */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C14 */
/* @text 0x2E40 fn_158_2E40 (size 0x41C) */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x325C */
/* @text 0x3428 fn_158_3428 (size 0x5AC) */
#include "effect/lib/funnel/fx_funnel_line.inc" /* @text 0x39D4 */
/* @text 0x3C2C fn_158_3C2C (size 0x368) */
#include "effect/lib/funnel/fx_funnel_helix2.inc" /* @text 0x3F94 */
/* @text 0x41A4 fn_158_41A4 (size 0x3A0) */
#include "effect/lib/funnel/fx_funnel_lattice.inc" /* @text 0x4544 */
/* @text 0x4764 fn_158_4764 (size 0x32C) */
/* @text 0x4A90 fn_158_4A90 (size 0x640) */
/* @text 0x50D0 fn_158_50D0 (size 0x328) */
/* @text 0x53F8 fn_158_53F8 (size 0x368) */
#include "effect/lib/funnel/fx_funnel_orbs40.inc" /* @text 0x5760 */
/* @text 0x5A1C fn_158_5A1C (size 0x514) */
#include "effect/lib/funnel/fx_orbit64_place.inc" /* @text 0x5F30 */
/* @text 0x62C0 fn_158_62C0 (size 0x3BC) */
#include "effect/lib/funnel/fx_funnel_orbs.inc" /* @text 0x667C */
/* @text 0x68E0 fn_158_68E0 (size 0x42C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x410) */

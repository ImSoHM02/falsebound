/*
 * Effect module b182. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x440 fn_164_440 (size 0x8DC) */
/* @text 0xD1C fn_164_D1C (size 0x834) */
/* @text 0x1550 fn_164_1550 (size 0x41C) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x196C */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1B08 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1D9C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1FFC */
/* @text 0x2378 fn_164_2378 (size 0x8E0) */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C58 */
/* @text 0x2E84 fn_164_2E84 (size 0x41C) */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x32A0 */
/* @text 0x346C fn_164_346C (size 0x5AC) */
#include "effect/lib/funnel/fx_funnel_line.inc" /* @text 0x3A18 */
/* @text 0x3C70 fn_164_3C70 (size 0x368) */
#include "effect/lib/funnel/fx_funnel_helix2.inc" /* @text 0x3FD8 */
/* @text 0x41E8 fn_164_41E8 (size 0x3A0) */
#include "effect/lib/funnel/fx_funnel_lattice.inc" /* @text 0x4588 */
/* @text 0x47A8 fn_164_47A8 (size 0x32C) */
/* @text 0x4AD4 fn_164_4AD4 (size 0x640) */
/* @text 0x5114 fn_164_5114 (size 0x328) */
/* @text 0x543C fn_164_543C (size 0x368) */
#include "effect/lib/funnel/fx_funnel_orbs40.inc" /* @text 0x57A4 */
/* @text 0x5A60 fn_164_5A60 (size 0x514) */
#include "effect/lib/funnel/fx_orbit64_place.inc" /* @text 0x5F74 */
/* @text 0x6304 fn_164_6304 (size 0x3BC) */
#include "effect/lib/funnel/fx_funnel_orbs.inc" /* @text 0x66C0 */
/* @text 0x6924 fn_164_6924 (size 0x42C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x410) */

/*
 * Effect module b162. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x440 fn_153_440 (size 0x8E0) */
/* @text 0xD20 fn_153_D20 (size 0x824) */
/* @text 0x1544 fn_153_1544 (size 0x424) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1968 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1B04 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1D98 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1FF8 */
/* @text 0x2374 fn_153_2374 (size 0x8E0) */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C54 */
/* @text 0x2E80 fn_153_2E80 (size 0x41C) */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x329C */
/* @text 0x3468 fn_153_3468 (size 0x5AC) */
#include "effect/lib/funnel/fx_funnel_line.inc" /* @text 0x3A14 */
/* @text 0x3C6C fn_153_3C6C (size 0x368) */
#include "effect/lib/funnel/fx_funnel_helix2.inc" /* @text 0x3FD4 */
/* @text 0x41E4 fn_153_41E4 (size 0x3A0) */
#include "effect/lib/funnel/fx_funnel_lattice.inc" /* @text 0x4584 */
/* @text 0x47A4 fn_153_47A4 (size 0x32C) */
/* @text 0x4AD0 fn_153_4AD0 (size 0x640) */
/* @text 0x5110 fn_153_5110 (size 0x328) */
/* @text 0x5438 fn_153_5438 (size 0x368) */
#include "effect/lib/funnel/fx_funnel_orbs40.inc" /* @text 0x57A0 */
/* @text 0x5A5C fn_153_5A5C (size 0x514) */
#include "effect/lib/funnel/fx_orbit64_place.inc" /* @text 0x5F70 */
/* @text 0x6300 fn_153_6300 (size 0x3BC) */
#include "effect/lib/funnel/fx_funnel_orbs.inc" /* @text 0x66BC */
/* @text 0x6920 fn_153_6920 (size 0x42C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x410) */

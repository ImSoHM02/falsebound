/*
 * Effect module b181. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x440 fn_163_440 (size 0x8DC) */
/* @text 0xD1C fn_163_D1C (size 0x82C) */
/* @text 0x1548 fn_163_1548 (size 0x41C) */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x1964 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1B00 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1D94 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1FF4 */
/* @text 0x2370 fn_163_2370 (size 0x8E0) */
#include "effect/lib/funnel/fx_funnel_rings2.inc" /* @text 0x2C50 */
/* @text 0x2E7C fn_163_2E7C (size 0x41C) */
#include "effect/lib/funnel/fx_funnel_mesh.inc" /* @text 0x3298 */
/* @text 0x3464 fn_163_3464 (size 0x5AC) */
#include "effect/lib/funnel/fx_funnel_line.inc" /* @text 0x3A10 */
/* @text 0x3C68 fn_163_3C68 (size 0x368) */
#include "effect/lib/funnel/fx_funnel_helix2.inc" /* @text 0x3FD0 */
/* @text 0x41E0 fn_163_41E0 (size 0x3A0) */
#include "effect/lib/funnel/fx_funnel_lattice.inc" /* @text 0x4580 */
/* @text 0x47A0 fn_163_47A0 (size 0x32C) */
/* @text 0x4ACC fn_163_4ACC (size 0x640) */
/* @text 0x510C fn_163_510C (size 0x328) */
/* @text 0x5434 fn_163_5434 (size 0x368) */
#include "effect/lib/funnel/fx_funnel_orbs40.inc" /* @text 0x579C */
/* @text 0x5A58 fn_163_5A58 (size 0x514) */
#include "effect/lib/funnel/fx_orbit64_place.inc" /* @text 0x5F6C */
/* @text 0x62FC fn_163_62FC (size 0x3BC) */
#include "effect/lib/funnel/fx_funnel_orbs.inc" /* @text 0x66B8 */
/* @text 0x691C fn_163_691C (size 0x42C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x410) */

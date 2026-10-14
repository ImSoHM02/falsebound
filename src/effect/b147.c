/*
 * Effect module b147. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x484 */
/* @text 0x6E4 fn_144_6E4 (size 0x2DC) */
/* @text 0x9C0 fn_144_9C0 (size 0x360) */
/* @text 0xD20 fn_144_D20 (size 0x380) */
/* @text 0x10A0 fn_144_10A0 (size 0x5AC) */
/* @text 0x164C fn_144_164C (size 0x510) */
/* @text 0x1B5C fn_144_1B5C (size 0x478) */
#include "effect/lib/ring/fx_rings12_place.inc" /* @text 0x1FD4 */
/* @text 0x2214 fn_144_2214 (size 0x4F0) */
#include "effect/lib/ring/fx_pairs192_place.inc" /* @text 0x2704 */
/* @text 0x28EC fn_144_28EC (size 0x300) */
/* @text 0x2BEC fn_144_2BEC (size 0x378) */
#include "effect/lib/dual256/fx_dual256_step.inc" /* @text 0x2F64 */
#include "effect/lib/ring/fx_motes256_place.inc" /* @text 0x31F8 */
#include "effect/lib/orb/fx_orbs256_draw.inc" /* @text 0x3410 */
#include "effect/lib/part/fx_swarm256_place.inc" /* @text 0x37B8 */
#include "effect/lib/orb/fx_orbs_draw_a_r1.inc" /* @text 0x3954 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x444) */

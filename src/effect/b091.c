/*
 * Effect module b091. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x424 fn_104_424 (size 0x2DC) */
/* @text 0x700 fn_104_700 (size 0x384) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xA84 */
/* @text 0xCE4 fn_104_CE4 (size 0x360) */
/* @text 0x1044 fn_104_1044 (size 0x380) */
/* @text 0x13C4 fn_104_13C4 (size 0x5AC) */
/* @text 0x1970 fn_104_1970 (size 0x510) */
/* @text 0x1E80 fn_104_1E80 (size 0x478) */
#include "effect/lib/ring/fx_rings12_place.inc" /* @text 0x22F8 */
/* @text 0x2538 fn_104_2538 (size 0x4F0) */
#include "effect/lib/ring/fx_pairs192_place.inc" /* @text 0x2A28 */
/* @text 0x2C10 fn_104_2C10 (size 0x300) */
#include "effect/lib/dual256/fx_dual256_step.inc" /* @text 0x2F10 */
#include "effect/lib/ring/fx_motes256_place.inc" /* @text 0x31A4 */
#include "effect/lib/orb/fx_orbs256_draw.inc" /* @text 0x33BC */
#include "effect/lib/part/fx_swarm256_place.inc" /* @text 0x3764 */
#include "effect/lib/orb/fx_orbs_draw_a_r1.inc" /* @text 0x3900 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x3E4) */

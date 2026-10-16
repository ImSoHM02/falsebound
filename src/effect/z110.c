/*
 * Effect module z110. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxz110.h>
#include <effect/lib/fxslf.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x404) */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x564 */
/* @text 0x7C4 fn_27_7C4 (size 0x860) */
/* @text 0x1024 fn_27_1024 (size 0xC70) */
#include "effect/lib/slf/fx_orbit64e_place_z110.inc" /* @text 0x1C94 */
#include "effect/lib/slf/fx_orbit64e_draw_z110.inc" /* @text 0x2028 */
#include "effect/lib/ring/fx_rings2x2b_place_n2.inc" /* @text 0x23F4 */
#include "effect/lib/slf/fx_rings2x2_draw_z110.inc" /* @text 0x25B4 */
#include "effect/lib/slf/fx_strands32_place_z110.inc" /* @text 0x2A8C */
#include "effect/lib/slf/fx_streams32_draw_z110.inc" /* @text 0x2E8C */
#include "effect/lib/orb/fx_helix64b_place_n2.inc" /* @text 0x33FC */
#include "effect/lib/orb/fx_helix64b_draw_r4.inc" /* @text 0x3650 */
#include "effect/lib/wave/fx_wave_shape_n1_r1.inc" /* @text 0x3964 */
#include "effect/lib/ring/fx_halo33_draw_r6.inc" /* @text 0x3B28 */
#include "effect/lib/slf/fx_streams48_place_z110.inc" /* @text 0x3E34 */
#include "effect/lib/trail/fx_streams80_draw_r1.inc" /* @text 0x4298 */
#include "effect/lib/slf/fx_discs10_place_z110.inc" /* @text 0x4638 */
#include "effect/lib/slf/fx_discs10_draw_z110.inc" /* @text 0x48B8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets.inc" /* @text 0x30 */

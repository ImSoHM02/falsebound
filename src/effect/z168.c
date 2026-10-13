/*
 * Effect module z168. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0x1920 */
/* @text 0x2B30 fn_168_2B30 (size 0x3BC) */
/* @text 0x2EEC fn_168_2EEC (size 0x918) */
#include "effect/lib/bolt/fx_bolts_step.inc" /* @text 0x3804 */
/* @text 0x423C fn_168_423C (size 0x304) */
/* @text 0x4540 fn_168_4540 (size 0x474) */
/* @text 0x49B4 fn_168_49B4 (size 0x6B0) */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x5064 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x55DC */
#include "effect/lib/prim/fx_screenglow_step.inc" /* @text 0x5E08 */
#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x6464 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0x18EC) */

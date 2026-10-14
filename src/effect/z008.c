/*
 * Effect module z008. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

/* @text 0x191C fn_165_191C (size 0x354) */
/* @text 0x1C70 fn_165_1C70 (size 0x570) */
/* @text 0x21E0 fn_165_21E0 (size 0x610) */
/* @text 0x27F0 fn_165_27F0 (size 0x608) */
#include "effect/lib/ring/fx_loops_step.inc" /* @text 0x2DF8 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x32A0 */
/* @text 0x3814 fn_165_3814 (size 0x4BC) */
#include "effect/lib/prim/fx_flash_step.inc" /* @text 0x3CD0 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x3F50 */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x44C8 */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0x18E8) */

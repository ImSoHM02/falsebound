/*
 * Effect module b177. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x232C */
#include "effect/lib/debris/fx_kites_step.inc" /* @text 0x2B58 */
/* @text 0x315C fn_238_315C (size 0x4F4) */
/* @text 0x3650 fn_238_3650 (size 0x388) */
/* @text 0x39D8 fn_238_39D8 (size 0x82C) */
#include "effect/lib/debris/fx_tumble_step.inc" /* @text 0x4204 */
/* @text 0x47BC fn_238_47BC (size 0x4B0) */
#include "effect/lib/prim/fx_flash_step.inc" /* @text 0x4C6C */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3_cam.inc" /* @text 0x4 */
/* @text 0x34 _unresolved (size 0x22F8) */

/*
 * Effect module z278. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x168 _unresolved (size 0x3AC) */
#include "effect/lib/misc/fx_init_tex23.inc" /* @text 0x514 */
/* @text 0x5CC fn_48_5CC (size 0x4C4) */
/* @text 0xA90 fn_48_A90 (size 0x4C4) */
/* @text 0xF54 fn_48_F54 (size 0x294) */
/* @text 0x11E8 fn_48_11E8 (size 0x538) */
/* @text 0x1720 fn_48_1720 (size 0x28C) */
/* @text 0x19AC fn_48_19AC (size 0x43C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */

/*
 * Effect module z271. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x168 _unresolved (size 0x410) */
/* @text 0x578 fn_45_578 (size 0x8C0) */
#include "effect/lib/misc/fx_init_tex23_p1.inc" /* @text 0xE38 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xEF4 */
/* @text 0x1154 fn_45_1154 (size 0xD2C) */
/* @text 0x1E80 fn_45_1E80 (size 0x394) */
/* @text 0x2214 fn_45_2214 (size 0x3CC) */
/* @text 0x25E0 fn_45_25E0 (size 0x428) */
/* @text 0x2A08 fn_45_2A08 (size 0x594) */
/* @text 0x2F9C fn_45_2F9C (size 0x290) */
/* @text 0x322C fn_45_322C (size 0x4E0) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_dbg_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_v.inc" /* @text 0x38 */

/*
 * Effect module z261. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x360) */
/* @text 0x4C0 fn_41_4C0 (size 0x378) */
/* @text 0x838 fn_41_838 (size 0x794) */
/* @text 0xFCC fn_41_FCC (size 0x674) */
/* @text 0x1640 fn_41_1640 (size 0x180) */
/* @text 0x17C0 fn_41_17C0 (size 0x324) */
/* @text 0x1AE4 fn_41_1AE4 (size 0x1C8) */
/* @text 0x1CAC fn_41_1CAC (size 0x2B8) */
/* @text 0x1F64 fn_41_1F64 (size 0x190) */
/* @text 0x20F4 fn_41_20F4 (size 0x4F0) */
/* @text 0x25E4 fn_41_25E4 (size 0x2C0) */
/* @text 0x28A4 fn_41_28A4 (size 0x408) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_r3.inc" /* @text 0x30 */

#define FXCT_NAME fn_41_30
#define FXCT_FIRST 0x6F
#include "effect/lib/init/fx_collect_targets_k.inc"

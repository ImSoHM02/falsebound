/*
 * Effect module z273. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* @text 0x160 _unresolved (size 0x360) */
/* @text 0x4C0 fn_46_4C0 (size 0x378) */
/* @text 0x838 fn_46_838 (size 0x658) */
/* @text 0xE90 fn_46_E90 (size 0x5D8) */
/* @text 0x1468 fn_46_1468 (size 0x180) */
/* @text 0x15E8 fn_46_15E8 (size 0x314) */
/* @text 0x18FC fn_46_18FC (size 0x150) */
/* @text 0x1A4C fn_46_1A4C (size 0x4DC) */
/* @text 0x1F28 fn_46_1F28 (size 0x290) */
/* @text 0x21B8 fn_46_21B8 (size 0x3F4) */
/* @text 0x25AC fn_46_25AC (size 0x1D8) */
/* @text 0x2784 fn_46_2784 (size 0x3BC) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_r3.inc" /* @text 0x30 */

#define FXCT_NAME fn_46_30
#define FXCT_FIRST 0x6F
#include "effect/lib/init/fx_collect_targets_k.inc"

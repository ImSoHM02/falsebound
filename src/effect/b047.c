/*
 * Effect module b047. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/spline/fx_spline3.inc" /* @text 0xF3C */
#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x214C */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x27B4 */
#include "effect/lib/burst/fx_burst_step.inc" /* @text 0x2D28 */
/* @text 0x338C fn_175_338C (size 0x6EC) */
/* @text 0x3A78 fn_175_3A78 (size 0x82C) */
/* @text 0x42A4 fn_175_42A4 (size 0x578) */
/* @text 0x481C fn_175_481C (size 0x5F4) */
/* @text 0x4E10 fn_175_4E10 (size 0x5B0) */
/* @text 0x53C0 fn_175_53C0 (size 0x61C) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_empty.inc" /* @text 0x4 */
/* @text 0x8 _unresolved (size 0xF34) */

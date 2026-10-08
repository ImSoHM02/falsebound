/*
 * Effect module b120. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_head_a.inc"

#include "effect/lib/sprite/fx_sprites_step.inc" /* @text 0x1364 */
#include "effect/lib/ring/fx_rings_step.inc" /* @text 0x19CC */
#include "effect/lib/disc/fx_discs_step.inc" /* @text 0x1F40 */
#include "effect/lib/beam/fx_beams_step.inc" /* @text 0x276C */
#include "effect/lib/debris/fx_debris_step.inc" /* @text 0x2CE4 */
/* @text 0x3300 fn_219_3300 (size 0x6C0) */
/* @text 0x39C0 fn_219_39C0 (size 0x374) */
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x1334) */

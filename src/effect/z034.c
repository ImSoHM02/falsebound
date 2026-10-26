/*
 * Effect module z034. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#include <effect/lib/fxslf.h>
#include <effect/lib/fxkuri.h>

#include "effect/lib/pool_prefix.inc"

/* The chain library's start, uncalled (the linker drops it): its literals open the pool, as in b006/b013. */
#define fx_chain8_init_p1 fx_chain8_init_lib
#include "effect/lib/ring/fx_chain8_init_p1.inc"
#undef fx_chain8_init_p1

/* @text 0x170 _unresolved (size 0x3DC): after fx_collect_targets_2_r1 below */
/* @text 0x54C fn_12_54C: fx_kuri_init, after _unresolved below */
#include "effect/lib/init/fx_fade_init_p1.inc" /* @text 0xE98 */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF38 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x10D4 */
#include "effect/lib/prim/fx_quad_screen_uvc.inc" /* @text 0x1334 */
#include "effect/lib/kuri/fx_kuri_step.inc" /* @text 0x1708 */
#include "effect/lib/kuri/fx_kuri_chain_place.inc" /* @text 0x21BC */
#include "effect/lib/ring/fx_chain_draw_r2.inc" /* @text 0x24BC */
#include "effect/lib/kuri/fx_kuri_pairs_place.inc" /* @text 0x2B04 */
#include "effect/lib/kuri/fx_kuri_pairs_draw.inc" /* @text 0x2D98 */
#include "effect/lib/kuri/fx_kuri_motes_place.inc" /* @text 0x316C */
#include "effect/lib/kuri/fx_kuri_orbs_draw.inc" /* @text 0x337C */
#include "effect/lib/ring/fx_grid4x96_place_r2.inc" /* @text 0x3A84 */
#include "effect/lib/ring/fx_grid4x96_draw_r2.inc" /* @text 0x3C90 */
#include "effect/lib/kuri/fx_kuri_fade_update.inc" /* @text 0x40F8 */
#include "effect/lib/kuri/fx_kuri_fade_place.inc" /* @text 0x4280 */
#include "effect/lib/kuri/fx_kuri_fade_draw.inc" /* @text 0x4388 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
/* Declared after the .init pragma: a static function stays in the section current at its first declaration. */
static s32 fx_kuri_init(struct FxSlfCtl* ctl, s32 cmd, FxKuriWork* w);

#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
#include "effect/lib/init/fx_collect_targets_2_r1.inc" /* @text 0x30 */
#include "effect/lib/kuri/kuri_unresolved.inc" /* @text 0x170 */
#include "effect/lib/kuri/fx_kuri_init.inc" /* @text 0x54C */

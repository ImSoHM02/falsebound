/*
 * Effect module b130. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

/* The library copy of the funnel start at its pool place (nothing calls it; the linker strips it); the module's own
 * copy is defined after _unresolved, in .init. */
#define fx_fnfl_init_b fx_fnfl_init_b_lib
#include "effect/lib/funnel/fx_fnfl_init_b.inc"
#undef fx_fnfl_init_b
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0xF98 */
#include "effect/lib/billboard/fx_ribbon_quads.inc" /* @text 0x1134 */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x13C8 */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0x1628 */
#include "effect/lib/funnel/fx_fnfl_update.inc" /* @text 0x19A4 */
#include "effect/lib/funnel/fx_funnel_rings2_r2.inc" /* @text 0x2540 */
#include "effect/lib/funnel/fx_fnfl_rings_draw.inc" /* @text 0x276C */
#include "effect/lib/ring/fx_lattice9_place.inc" /* @text 0x2BF8 */
#include "effect/lib/funnel/fx_fnband_draw_n1.inc" /* @text 0x2DC4 */
#include "effect/lib/funnel/fx_funnel_line_r2.inc" /* @text 0x3354 */
#include "effect/lib/funnel/fx_fnline_draw_n1.inc" /* @text 0x35AC */
#include "effect/lib/ring/fx_shells2_place_r1.inc" /* @text 0x38F8 */
#include "effect/lib/funnel/fx_fnhelix_draw_n4.inc" /* @text 0x3B28 */
#include "effect/lib/funnel/fx_funnel_lattice_r2.inc" /* @text 0x3EF4 */
#include "effect/lib/funnel/fx_lattice5_draw_r3.inc" /* @text 0x4114 */
/* The funnel orbs placer: nothing calls it (the linker strips it); its literals stay in the pool. */
#include "effect/lib/funnel/fx_funnel_orbs.inc"
#include "effect/lib/flare/fx_flare_init_dead.inc"
#include "effect/lib/flare/fx_flare_draw.inc" /* @text 0x4440 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
/* @text 0x30 _unresolved (size 0x5D0) */
#define FNFL_FLINIT fx_flare_init_p6
#define FNFL_INIT fx_fnfl_init_b
#define FNFL_A0_0 0x30
#define FNFL_A0_1 0x1F
#define FNFL_A0_2 0x24
#define FNFL_B0_0 1
#define FNFL_PATH2 1
#define FNFL_S1 0x1E
#define FNFL_S2 0x32
#define FNFL_S3 0x50
#define FNFL_S4 0x8C
#define FNFL_S5 0x96
#define FNFL_S6 0xA0
#define FNFL_RUN 0xAF
#define FNFL_END 0xC3
/* The module's own flare start is defined after _unresolved (its new literals end the pool). */
static s32 fx_fnfl_init_b(FxWaveCtl* ctl, s32 unused1, FxFnFlWork* w);
static s32 fx_flare_init_p6(FxWaveCtl* ctl, s32 cmd, FxFlareWork* w);
#include "effect/lib/funnel/fnfl_unresolved.inc"
#include "effect/lib/flare/fx_flare_init_p6.inc" /* @text 0x600 */
#include "effect/lib/funnel/fx_fnfl_init_b.inc" /* @text 0x7E8 */

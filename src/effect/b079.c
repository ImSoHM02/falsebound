/*
 * Effect module b079. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/scr9/fx_scr9_init.inc" /* not called: the library start state (stripped by the linker); its literals stay in the pool */
#include "effect/lib/prim/fx_quad_texture.inc" /* @text 0x89C */
#include "effect/lib/prim/fx_quad_screen_uv.inc" /* @text 0xA38 */
#include "effect/lib/scr9/fx_scr9_step.inc" /* @text 0xDB4 */
#include "effect/lib/mb/fx_mb_place_r1.inc" /* @text 0x1668 */
#include "effect/lib/mb/fx_mb_draw_r1.inc" /* @text 0x18CC */
#include "effect/lib/orb/fx_model8_mtx_r8.inc" /* @text 0x1E1C */
#include "effect/lib/orb/fx_model8_draw_r4.inc" /* @text 0x20F8 */
#include "effect/lib/ring/fx_motes128d_place.inc" /* @text 0x23EC */
#include "effect/lib/sprite/fx_sparks128_draw_r2.inc" /* @text 0x25E0 */
#include "effect/lib/scr9/fx_scr9_place.inc" /* @text 0x28EC */
#include "effect/lib/scr9/fx_scr9_draw.inc" /* @text 0x2C10 */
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
/* @text 0x30 _unresolved (size 0x358) */
/* The module's own init is defined after _unresolved (its new literals 30 and 20 end the pool). */
static s32 fx_scr9_init_p1(void* unused0, s32 unused1, FxScr9Work* w);
#define SC9_INIT fx_scr9_init_p1
#define SC9_JOINT 0x5A
#define SC9_T_STEP 0x3A
#define SC9_T1 0x5F
#define SC9_T2 0x76
#define SC9_T3 0x96
#define SC9_T4 0xA0
#define SC9_END 0x12C
#include "effect/lib/scr9/scr9_unresolved.inc"
#include "effect/lib/scr9/fx_scr9_init_p1.inc" /* @text 0x388 */

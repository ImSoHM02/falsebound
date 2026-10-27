/*
 * Effect module b010. Protocol and naming: effect/effect.h; the shared bodies are
 * included from src/effect/lib (docs/effect-lib.md): each `@text` line stands for the
 * function at that .text offset, in address order; tools/module_bodies.py --sync turns
 * it into an #include once the body exists in the library.
 */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>
#ifdef __MWERKS__
#pragma section data_type ".rodata" ".rodata"
#endif
#include <effect/lib/fxb7.h>

#include "effect/lib/pool_prefix.inc"

#include "effect/lib/b7/fx_b7_a_dead.inc"
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE18 */
#include "effect/lib/b7/fx_b7_a_update.inc" /* @text 0x1078 */
#include "effect/lib/b7/fx_b7_disc_place.inc" /* @text 0x15B8 */
#include "effect/lib/b7/fx_b7_disc_draw.inc" /* @text 0x1804 */
#include "effect/lib/b7/fx_b7_rings_place.inc" /* @text 0x1C10 */
#include "effect/lib/b7/fx_b7_rings_draw.inc" /* @text 0x20F0 */
#include "effect/lib/b7/fx_b7_band_place.inc" /* @text 0x2864 */
#include "effect/lib/b7/fx_b7_band_draw.inc" /* @text 0x2AB8 */
/* Uncalled library copy of the part B start (b007's values: its literals 20, 0.8, 80, 2560 sit here). */
#define fx_b7_b_init fx_b7_b_init_lib
#include "effect/lib/b7/fx_b7_b_init.inc"
#undef fx_b7_b_init
#include "effect/lib/b7/fx_b7_b_step.inc" /* @text 0x2EE8 */
#include "effect/lib/b7/fx_b7_sprites_place.inc" /* @text 0x32D0 */
#include "effect/lib/b7/fx_b7_sprites_draw.inc" /* @text 0x3734 */
#include "effect/lib/b7/fx_b7_rings5_place.inc" /* @text 0x3CDC */
#include "effect/lib/b7/fx_b7_rings5_draw.inc" /* @text 0x3FF4 */
#include "effect/lib/b7/fx_b7_pairs_place.inc" /* @text 0x4568 */
#include "effect/lib/b7/fx_b7_pairs_draw.inc" /* @text 0x4860 */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4B9C */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4CA0 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x5098 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light34.inc" /* @text 0x4 */
/* @text 0x40 _unresolved (size 0x3A8) */
/* The module's starts are compiled after _unresolved (their literals end the pool). */
static s32 fx_b7_part_init_p1(FxWaveCtl* ctl, s32 unused, FxB7PartInitWork* w);
static s32 fx_b7_b_init_p1(FxWaveCtl* ctl, s32 cmd, FxB7BWork* w);
static s32 fx_b7_a_init_p1(FxWaveCtl* ctl, s32 cmd, FxB7AWork* w);
#define B7U_AINIT fx_b7_a_init_p1
#define B7U_BINIT fx_b7_b_init_p1
#define B7U_CINIT fx_b7_part_init_p1
#define B7U_JOINTS fx_set_target_joints3(0x45, 0x48, 0x47, 1)
#define B7U_CPOINTS battle_model_attach_pos(ha, 1, &c->center); battle_model_attach_pos(ha, 1, &c->pa); battle_model_attach_pos(ha, 2, &c->pb)
#define B7U_CRUN 8
#define B7U_CSTOP 0x28
#define B7U_DONE 0x8C
#define B7U_DBG 0
#define B7U_BEAMS \
    if (ctl->frame == 0x32 && a->state[0] == 0) { a->state[0] = 1; }
#include "effect/lib/b7/b7_unresolved.inc"
#include "effect/lib/b7/fx_b7_part_init_p1.inc" /* @text 0x3E8 */
#include "effect/lib/b7/fx_b7_b_init_p1.inc" /* @text 0x604 */
#include "effect/lib/b7/fx_b7_a_init_p1.inc" /* @text 0x918 */

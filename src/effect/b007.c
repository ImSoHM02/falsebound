/*
 * Effect module b007. Protocol and naming: effect/effect.h; the shared bodies are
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
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE98 */
#include "effect/lib/b7/fx_b7_a_update.inc" /* @text 0x10F8 */
#include "effect/lib/b7/fx_b7_disc_place.inc" /* @text 0x1638 */
#include "effect/lib/b7/fx_b7_disc_draw.inc" /* @text 0x1884 */
#include "effect/lib/b7/fx_b7_rings_place.inc" /* @text 0x1C90 */
#include "effect/lib/b7/fx_b7_rings_draw.inc" /* @text 0x2170 */
#include "effect/lib/b7/fx_b7_band_place.inc" /* @text 0x28E4 */
#include "effect/lib/b7/fx_b7_band_draw.inc" /* @text 0x2B38 */
/* Uncalled library copy of the part B start (its literals 20, 0.8, 80, 2560 sit here in b007, b010 and b011). */
#define fx_b7_b_init fx_b7_b_init_lib
#include "effect/lib/b7/fx_b7_b_init.inc"
#undef fx_b7_b_init
#include "effect/lib/b7/fx_b7_b_step.inc" /* @text 0x2F68 */
#include "effect/lib/b7/fx_b7_sprites_place.inc" /* @text 0x3350 */
#include "effect/lib/b7/fx_b7_sprites_draw.inc" /* @text 0x37B4 */
#include "effect/lib/b7/fx_b7_rings5_place.inc" /* @text 0x3D5C */
#include "effect/lib/b7/fx_b7_rings5_draw.inc" /* @text 0x4074 */
#include "effect/lib/b7/fx_b7_pairs_place.inc" /* @text 0x45E8 */
#include "effect/lib/b7/fx_b7_pairs_draw.inc" /* @text 0x48E0 */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4C1C */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4D20 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x5118 */
/*
 * The entry points come first in the retail .text but last in the literal pool: they are compiled into .init,
 * which the module link script (config/GYFEA4/module_init.lcf) puts in front of .text in the one code section
 * (docs/effect-lib.md, "Entry points in .init"). MWCC only.
 */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/b7/epilog_light34_dbg.inc" /* @text 0x4 */
/* @text 0x48 _unresolved (size 0x408) */
/* The module's starts are compiled after _unresolved (their literals end the pool). */
static s32 fx_b7_part_init(FxWaveCtl* ctl, s32 unused, FxB7PartInitWork* w);
static s32 fx_b7_b_init(FxWaveCtl* ctl, s32 cmd, FxB7BWork* w);
static s32 fx_b7_a_init(FxWaveCtl* ctl, s32 cmd, FxB7AWork* w);
#define B7U_AINIT fx_b7_a_init
#define B7U_BINIT fx_b7_b_init
#define B7U_CINIT fx_b7_part_init
#define B7U_JOINTS fx_set_target_joints2(0x31, 0x32, 1)
#define B7U_CPOINTS c->center = ctl->src; battle_model_attach_pos(ha, 0, &c->pb); battle_model_attach_pos(ha, 1, &c->pa)
#define B7U_CRUN 0x13
#define B7U_CSTOP 0x1E
#define B7U_DONE 0x99
#define B7U_DBG 1
#define B7U_BEAMS \
    if (ctl->frame == 0x2F && a->state[0] == 0) { a->state[0] = 1; } \
    if (ctl->frame == 0x39 && a->state[1] == 0) { a->state[1] = 1; } \
    if (ctl->frame == 0x43 && a->state[2] == 0) { a->state[2] = 1; } \
    if (ctl->frame == 0x4D && a->state[3] == 0) { a->state[3] = 1; }
#include "effect/lib/b7/b7_unresolved.inc"
#include "effect/lib/b7/fx_b7_part_init.inc" /* @text 0x450 */
#include "effect/lib/b7/fx_b7_b_init.inc" /* @text 0x670 */
#include "effect/lib/b7/fx_b7_a_init.inc" /* @text 0x998 */

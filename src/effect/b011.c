/*
 * Effect module b011. Protocol and naming: effect/effect.h; the shared bodies are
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
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0xE50 */
#include "effect/lib/b7/fx_b7_a_update.inc" /* @text 0x10B0 */
#include "effect/lib/b7/fx_b7_disc_place.inc" /* @text 0x15F0 */
#include "effect/lib/b7/fx_b7_disc_draw.inc" /* @text 0x183C */
#include "effect/lib/b7/fx_b7_rings_place.inc" /* @text 0x1C48 */
#include "effect/lib/b7/fx_b7_rings_draw.inc" /* @text 0x2128 */
#include "effect/lib/b7/fx_b7_band_place.inc" /* @text 0x289C */
#include "effect/lib/b7/fx_b7_band_draw.inc" /* @text 0x2AF0 */
/* Uncalled library copy of the part B start (b007's values: its literals 20, 0.8, 80, 2560 sit here). */
#define fx_b7_b_init fx_b7_b_init_lib
#include "effect/lib/b7/fx_b7_b_init.inc"
#undef fx_b7_b_init
#include "effect/lib/b7/fx_b7_b_step.inc" /* @text 0x2F20 */
#include "effect/lib/b7/fx_b7_sprites_place.inc" /* @text 0x3308 */
#include "effect/lib/b7/fx_b7_sprites_draw.inc" /* @text 0x376C */
#include "effect/lib/b7/fx_b7_rings5_place.inc" /* @text 0x3D14 */
#include "effect/lib/b7/fx_b7_rings5_draw.inc" /* @text 0x402C */
#include "effect/lib/b7/fx_b7_pairs_place.inc" /* @text 0x45A0 */
#include "effect/lib/b7/fx_b7_pairs_draw.inc" /* @text 0x4898 */
#include "effect/lib/part/fx_part_step.inc" /* @text 0x4BD4 */
#include "effect/lib/part/fx_part_place.inc" /* @text 0x4CD8 */
#include "effect/lib/part/fx_part_draw.inc" /* @text 0x50D0 */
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
/* @text 0x40 _unresolved (size 0x3E0) */
/* The module's starts are compiled after _unresolved (their literals end the pool). */
static s32 fx_b7_part_init(FxWaveCtl* ctl, s32 unused, FxB7PartInitWork* w);
static s32 fx_b7_b_init_p2(FxWaveCtl* ctl, s32 cmd, FxB7BWork* w);
static s32 fx_b7_a_init(FxWaveCtl* ctl, s32 cmd, FxB7AWork* w);
#define B7U_AINIT fx_b7_a_init
#define B7U_BINIT fx_b7_b_init_p2
#define B7U_CINIT fx_b7_part_init
#define B7U_JOINTS fx_set_target_joints2(0x23, 0x24, 1)
#define B7U_CPOINTS c->center = ctl->src; battle_model_attach_pos(ha, 0, &c->pb); battle_model_attach_pos(ha, 1, &c->pa)
#define B7U_CRUN 0x19
#define B7U_CSTOP 0x2D
#define B7U_DONE 0xB4
#define B7U_DBG 0
#define B7U_BEAMS \
    if (ctl->frame == 0x32 && a->state[0] == 0) { a->state[0] = 1; } \
    if (ctl->frame == 0x48 && a->state[1] == 0) { a->state[1] = 1; } \
    if (ctl->frame == 0x73 && a->state[2] == 0) { a->state[2] = 1; }
#include "effect/lib/b7/b7_unresolved.inc"
#include "effect/lib/b7/fx_b7_part_init.inc" /* @text 0x420 */
#include "effect/lib/b7/fx_b7_b_init_p2.inc" /* @text 0x640 */
#include "effect/lib/b7/fx_b7_a_init.inc" /* @text 0x950 */

/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/rel-modules.md lists the evidence). No game data is reproduced here.
 *
 * Imports from main.dol that the effect modules call and that have no header
 * of their own yet: the battle-unit wrappers (src/game/battle.c range, not
 * source-matched yet). Move these declarations to game/battle_types.h when that
 * unit is written. The other imports are declared by the headers of the units
 * they live in (game/gxstate.h, game/math.h, game/camera.h, game/model.h, ...).
 */
#ifndef EFFECT_IMPORTS_H
#define EFFECT_IMPORTS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/*
 * The first argument of every wrapper is a battle target handle (the two an
 * effect was started with are returned by effect_get_arg_c and effect_get_arg_b,
 * game/effect_module.h); each resolves the handle to a model slot with
 * battle_mask_pop / battle_mon_model_slot, and returns 0 when there is none.
 */
/* 0x800ACE40: position of attachment point `index` of the handle's model (model_get_attach_pos). */
s32 battle_model_attach_pos(s32 handle, s32 index, Vec* out);
/* 0x800ACEB0: sets the joint of attachment point `index` of the handle's model (model_set_attach_joint). */
s32 battle_model_set_attach_joint(s32 handle, s32 index, s32 value);

#endif /* EFFECT_IMPORTS_H */

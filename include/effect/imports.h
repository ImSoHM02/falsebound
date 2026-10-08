/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/rel-modules.md lists the evidence). No game data is reproduced here.
 *
 * Imports from main.dol that the effect modules call and that have no header
 * of their own yet: the battle-unit wrappers (src/game/effect.c range, not
 * source-matched yet). Move these declarations to game/battle.h when that
 * unit is written. The other imports are declared by the headers of the units
 * they live in (game/gxstate.h, game/math.h, game/camera.h, game/model.h, ...).
 */
#ifndef EFFECT_IMPORTS_H
#define EFFECT_IMPORTS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/*
 * The first argument of every wrapper is a battle target handle (the two an
 * effect was started with are returned by fn_800A8684 and fn_800A86A4,
 * game/effect_module.h); each resolves the handle to a model slot with
 * fn_800AE47C / fn_800AE52C, and returns 0 when there is none.
 */
/* 0x800ACE40: position of attachment point `index` of the handle's model (fn_8009575C). */
s32 fn_800ACE40(s32 handle, s32 index, Vec* out);
/* 0x800ACEB0: sets the joint of attachment point `index` of the handle's model (fn_80095844). */
s32 fn_800ACEB0(s32 handle, s32 index, s32 value);

/* 0x800AD120: root position of the model of the battle mask `mask` (fn_80095CF8); 0 when there is none. */
s32 fn_800AD120(s32 mask, Vec* out);
/* 0x800AD180: position of the model of `mask` seen from the battle camera's look direction; 1 when there is none. */
s32 fn_800AD180(s32 mask, Vec* out);

#endif /* EFFECT_IMPORTS_H */

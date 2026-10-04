/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Callees from game/light.c (0x800A2C24-0x800A4CB0): light slots.
 */
#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

#include <dolphin/types.h>

/* 0x800A36B0: slot 0..7 selects that light set (fn_800A367C); anything else (main passes -1) deletes all current lights and sets up the current camera's lighting. Returns 1 in the delete case. */
int fn_800A36B0(int slot);

/* 0x800A3740: slot 0..7 selects that light set; anything else (main passes -1) deletes all current lights. */
void fn_800A3740(int slot);

#endif /* GAME_LIGHT_H */

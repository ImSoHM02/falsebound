/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Callees from game/sys_init.c (0x8008F5A8-0x8008F8D4): game start-up and
 * shutdown.
 */
#ifndef GAME_SYS_INIT_H
#define GAME_SYS_INIT_H

#include <dolphin/types.h>

/* 0x8008F5A8: shuts the game down before a soft reset (main calls it right before OSResetSystem). */
void fn_8008F5A8(void);

/* 0x8008F5FC: one-time start-up, ends by switching to the title scene (scene 8). */
void game_init(void);

#endif /* GAME_SYS_INIT_H */

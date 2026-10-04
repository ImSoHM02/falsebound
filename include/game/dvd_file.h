/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Callees from game/dvd_file.c (0x80091BF4-0x80092A08): the asynchronous file
 * loader.
 */
#ifndef GAME_DVD_FILE_H
#define GAME_DVD_FILE_H

#include <dolphin/types.h>

/* 0x800923C0: kicks the loader thread once per frame (OSResumeThread on the thread at 0x801B7540); returns whether it was runnable. */
int fn_800923C0(void);

#endif /* GAME_DVD_FILE_H */

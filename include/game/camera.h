/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Callees from game/camera.c (0x80093064-0x80094AD8): camera slots and CObj wrappers.
 */
#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include <dolphin/types.h>

/* 0x8009360C: per-frame camera animation step (rate = GameSysState.frame_retraces). */
void fn_8009360C(void);

/* 0x80094440: ends the current HSD camera (HSD_CObjEndCurrent). */
void fn_80094440(void);

/* 0x80094460: makes camera slot 0 (3D) or 1 (HUD) current (HSD_CObjSetCurrent); returns 0 for an invalid slot. */
int fn_80094460(int slot);

#endif /* GAME_CAMERA_H */

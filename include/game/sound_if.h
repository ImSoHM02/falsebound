/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Callees from game/sound_if.c (0x800CA3C4-0x800CAF74): wrappers around the
 * C++ sound driver (state at 0x801C1060).
 */
#ifndef GAME_SOUND_IF_H
#define GAME_SOUND_IF_H

#include <dolphin/types.h>

/* 0x800CA3C4: un-pauses the sound driver (fn_800DAF34) if it was paused here; returns 0 if the driver is not running. */
int fn_800CA3C4(void);

/* 0x800CA43C: pauses the sound driver (fn_800DAFB0) unless it already is paused; returns 0 if the driver is not running. */
int fn_800CA43C(void);

#endif /* GAME_SOUND_IF_H */

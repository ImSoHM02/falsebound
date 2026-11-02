/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Particle system start-up (src/game/unit_800A2BA8.c).
 */
#ifndef GAME_UNIT_800A2BA8_H
#define GAME_UNIT_800A2BA8_H

#include <dolphin/types.h>

/* Clears particle_work, preallocates the HSD particle tables and hooks the JObj particle callbacks. */
void particle_init(void);

#endif /* GAME_UNIT_800A2BA8_H */

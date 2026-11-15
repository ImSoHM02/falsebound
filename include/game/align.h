/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project.
 *
 * Rounding up to a 32-byte boundary, the alignment the GameCube's DMA users
 * (CARD, DVD, GX textures) need. ROUND_UP32 rounds a pointer (through
 * uintptr_t, so it stays 64-bit safe); ALIGN32 rounds a size or a count.
 */
#ifndef GAME_ALIGN_H
#define GAME_ALIGN_H

#include <stddef.h>

#define ROUND_UP32(p) (((uintptr_t) (p) + 0x1F) & ~0x1F)
#define ALIGN32(n) (((n) + 0x1F) & ~0x1F)

#endif /* GAME_ALIGN_H */

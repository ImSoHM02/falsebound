/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The game's fast sine (src/game/unit_800A99F4.c, 0x800A99F4-0x800A9AB8) and
 * its table (src/game/sin_table.c, 0x80179280-0x8017A288).
 */
#ifndef GAME_UNIT_800A99F4_H
#define GAME_UNIT_800A99F4_H

#include <dolphin/types.h>

/*
 * Angles are signed 16-bit binary angles: 0x8000 is pi (half a turn), 0x4000
 * is pi / 2, a full turn is 0x10000 and wraps naturally in an s16.
 */
#define GAME_ANGLE_PI 0x8000
#define GAME_ANGLE_HALF_PI 0x4000

/*
 * Table of sin(i * 16 * pi / 0x8000) for i = 0..1024, one entry per 16 angle
 * units over the first quarter wave (0..0x4000, ending in 1.0). Every entry is
 * the correctly rounded single-precision value of the double-precision sine
 * (checked against all 1025 entries). The word after the last entry is zero
 * padding, kept so the object has the size of the original data range.
 */
extern const f32 lbl_80179280[1026];

/*
 * 0x800A99F4: sin(angle) for a binary angle, result in [-1, 1]. The argument
 * is narrowed to 16 bits inside the function (callers pass plain ints such as
 * angle + 0x4000 for the cosine). Linear interpolation between the table
 * entries on either side of angle / 16; the multiples of 0x4000 return exactly
 * 0 or +-1.
 */
f32 fn_800A99F4(s32 angle);

#endif /* GAME_UNIT_800A99F4_H */

/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Map scene (SCENE_MAP = 6), the large first unit of region A
 * (src/game/unit_800060C8.c, 0x800060C8-0x80026718): unit movement and
 * collision, mission script commands, battle triggers, HUD and the five
 * scene hooks (leave, update, draw, second draw, enter).
 */
#ifndef GAME_UNIT_800060C8_H
#define GAME_UNIT_800060C8_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/card.h>
#include <game/map.h>
#include <game/marshal.h>
#include <game/unit_80026718.h>

/*
 * Objects of the unit's .bss (symbols.txt names; the proposed names are g_map,
 * g_map_units, g_map_nodes and g_map_camera). They are separate objects in the
 * compiled unit, although together they make up one region.
 */
extern MapScene lbl_8018E280;
extern MapUnit lbl_80190DA8[3][MAP_UNITS_PER_SIDE]; /* [0] player units, [1] enemy units, [2] bases */
extern MapCamera lbl_80195D2C;
#define g_map lbl_8018E280
#define g_map_units lbl_80190DA8
#define g_map_camera lbl_80195D2C

/* Bits of MapUnit.flags. */
#define MAPUNIT_ACTIVE 0       /* bit 0: out on the map */
#define MAPUNIT_ENEMY 1        /* bit 1: enemy side */
#define MAPUNIT_PUSHED 18      /* bit 18 (0x40000): the unit has a push-out target this frame */

/* One entry of the work stack of the collision push-out (fn_800060C8): which unit (side, index) is being pushed. 0xFF = empty. */
typedef struct PushEntry {
    u8 side;
    u8 idx;
} PushEntry;

/* Prototypes of this unit (names are the symbols.txt names). */
int fn_800060C8(void);

/* Functions of other units. */
int fn_8001B768(Vec* pos);
int fn_800AE69C(void);

#endif /* GAME_UNIT_800060C8_H */

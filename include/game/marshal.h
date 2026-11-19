/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Marshals (army leaders) and their armies: the persistent per-marshal record,
 * the unit formation and the runtime "army slot" that the map and battle
 * scenes work with.
 *
 * Model. A side (GameData.army 0 = the player, 1 = the opponent) owns a
 * roster of monsters. Per marshal slot (0..9) it owns a MarshalRec and a
 * Formation (one marshal type and three monster ids). army_slot_build turns one
 * formation into an ArmySlot (a "unit" of one marshal and up to three monsters)
 * with all stats computed by stats_compute. Both scenes keep pointers into the
 * ArmySlot array that lives inside GameData (0x114C and 0x2398), not copies.
 */
#ifndef GAME_MARSHAL_H
#define GAME_MARSHAL_H

#include <dolphin/types.h>
#include <game/card.h>

#define MARSHAL_SLOTS 10      /* formations / marshal records per side */
#define ARMY_SLOTS 8          /* runtime ArmySlots per side */
#define ARMY_MONSTERS 3       /* monsters led by one marshal */
#define MARSHAL_UNDEPLOYED 8  /* MarshalRec.army_slot of a marshal not in any slot */
#define STORY_COUNT 3         /* Yugi, Seto, Joey campaigns (y/s/j%02d.lsc) */

/*
 * Persistent record of one marshal (GameData marshal arrays), 8 bytes.
 * Written by marshal_init_level/marshal_set_level from MarshalDef, levelled by
 * marshal_grow, accessors marshal_set_army_slot (set 0x3F field), marshal_set_unlocked (unlock).
 */
typedef struct MarshalRec {
    /* 0x00 */ u8 unlocked : 1;
    /* 0x00 */ u8 seen : 1;       /* set together with unlocked */
    /* 0x00 */ u8 army_slot : 6;  /* ArmySlot index 0..7 this marshal is deployed in, MARSHAL_UNDEPLOYED = none
                                     (marshal_set_army_slot) */
    /* 0x01 */ u8 unk1_hi : 4;    /* never written */
    /* 0x01 */ u8 battle_power : 4; /* BATTLE-P 0..10, grows with level (marshal_grow) */
    /* 0x02 */ u8 life_power : 4;   /* LIFE-P 0..10 */
    /* 0x02 */ u8 action_power : 4; /* ACTION-P 0..10 */
    /* 0x03 */ u8 aff[3];         /* three affinity values copied from MarshalDef */
    /* 0x06 */ u16 exp;           /* level = exp_to_level(exp) */
} MarshalRec;                     /* size 8 */
GAME_STATIC_ASSERT(assert_sizeof_MarshalRec, sizeof(MarshalRec) == 8);

/* One formation: which marshal leads which three monsters. 4 bytes, GameData formation[10]. */
typedef struct Formation {
    /* 0x00 */ u8 marshal;        /* MarshalDef index, >= MARSHAL_COUNT = empty */
    /* 0x01 */ MonId monster[3];  /* monster ids (< ROSTER_COUNT) or MONSTER_NONE */
} Formation;                      /* size 4 */

/* One equipped skill card of a monster: SkillDef index and the uses left. */
typedef struct SkillSlot {
    u8 id;
    u8 uses;
} SkillSlot;

/* Computed monster stats, ArmySlotMonster + 8, 0x1A bytes (stats_compute output). */
typedef struct MonsterStats {
    /* 0x00 */ u8 level;
    /* 0x01 */ u8 unk1_hi : 4;
    /* 0x01 */ u8 energy_max : 4; /* 1..12; BattleMonster energy starts here */
    /* 0x02 */ u8 move_kind : 4;  /* movement kind (MapUnit.move_kind) */
    /* 0x02 */ u8 speed : 4;      /* speed class 0..4 (MapUnit.speed_class) */
    /* 0x03 */ u8 luck;           /* 0..99 */
    /* 0x04 */ u8 initiative;           /* 1..255, lowered by matching terrain abilities */
    /* 0x05 */ u8 aff[3];         /* from MonsterRoster.aff */
    /* 0x08 */ u16 hp_max;
    /* 0x0A */ u16 atk;           /* raised/lowered by buff/debuff skills in battle */
    /* 0x0C */ u16 def;
    /* 0x0E */ u16 exp;
    /* 0x10 */ u16 hp;            /* current HP, 0 = defeated (battle_mon_is_alive) */
    /* 0x12 */ u16 rating;        /* ((atk_roster + def_roster) / 50) * (level * 8 + 100) / 100 */
    /* 0x14 */ SkillSlot skill[ARMY_MONSTERS];
} MonsterStats;                   /* size 0x1A */
GAME_STATIC_ASSERT(assert_sizeof_MonsterStats, sizeof(MonsterStats) == 0x1A);

/* One monster of an ArmySlot, 0x24 bytes. */
typedef struct ArmySlotMonster {
    /* 0x00 */ const MonsterDef* def;
    /* 0x04 */ MonsterRoster* roster;   /* entry in GameData roster of the same side */
    /* 0x08 */ MonsterStats stats;
#ifdef TARGET_PC
    MonId id;                           /* PC: 16 bits, in place of the console's id and pad bytes */
#else
    /* 0x22 */ MonId id;                /* MONSTER_NONE if empty */
    /* 0x23 */ u8 pad;
#endif
} ArmySlotMonster;                      /* size 0x24 */
GAME_STATIC_ASSERT(assert_sizeof_ArmySlotMonster, sizeof(ArmySlotMonster) == 0x24);

/* Marshal part of an ArmySlot (ArmySlot + 8), 6 bytes. */
typedef struct MarshalStats {
    /* 0x00 */ u8 level;
    /* 0x01 */ u8 aff[3];
    /* 0x04 */ u16 exp;
} MarshalStats;

/*
 * Runtime unit definition: a marshal and up to three monsters. 0x80 bytes,
 * GameData.army[side].slot[8]. Built by army_slot_build(slot, side, formation, flag).
 * Users: map scene (MapUnit.army), battle scene (BattleSide).
 */
typedef struct ArmySlot {
    /* 0x00 */ const MarshalDef* marshal_def;
    /* 0x04 */ MarshalRec* marshal_rec;
    /* 0x08 */ MarshalStats marshal;
    /* 0x0E */ u8 padE[2];
    /* 0x10 */ ArmySlotMonster monster[ARMY_MONSTERS];
    /* 0x7C */ u8 id;                   /* (side << 4) | formation index; formation >= 10 = empty slot */
    /* 0x7D */ u8 pad7D[3];
} ArmySlot;                             /* size 0x80 */
GAME_STATIC_ASSERT(assert_sizeof_ArmySlot, sizeof(ArmySlot) == 0x80);
GAME_STATIC_ASSERT(assert_ArmySlot_monster, GAME_OFFSETOF(ArmySlot, monster) == 0x10);
GAME_STATIC_ASSERT(assert_ArmySlot_id, GAME_OFFSETOF(ArmySlot, id) == 0x7C);

/*
 * Static description of one unit (marshal and three monsters): 0x11 bytes.
 * Used for the player's starting units (3 stories x 10 entries at 0x8015B000,
 * game_data_init) and for the enemy units of a mission (MissionDef.enemy[8],
 * mission_setup_enemy). The exp values are passed to marshal_init_level/roster_init_from_def after
 * adding 0x1E per cleared story for enemies.
 */
typedef struct UnitSetupMonster {
    /* 0x00 */ u8 exp;
    /* 0x01 */ MonId id;         /* monster id */
    /* 0x02 */ u8 skill[3];      /* equipped skill ids, SKILL_NONE (0xFF) = none */
} UnitSetupMonster;              /* size 5 */

typedef struct UnitSetup {
    /* 0x00 */ u8 marshal_exp;
    /* 0x01 */ u8 marshal;       /* MarshalDef index, >= MARSHAL_COUNT = no unit */
    /* 0x02 */ UnitSetupMonster monster[ARMY_MONSTERS];
} UnitSetup;                     /* size 0x11 */
#ifndef TARGET_PC /* the PC layout widens monster ids and grid numbers to 16 bits */
GAME_STATIC_ASSERT(assert_sizeof_UnitSetup, sizeof(UnitSetup) == 0x11);
#endif

/*
 * One mission of a story, 0x8E bytes. The three arrays (22, 21 and 10
 * entries; counts in u8[3] at 0x8015AFFC) are at 0x80159118, 0x80159D4C and
 * 0x8015A8F4. They are reached through the pointer table at 0x8018C380 (.data).
 * mission_get_stage returns the stage number of the current mission.
 */
typedef struct MissionDef {
    /* 0x00 */ u8 stage;         /* map stage number: map%03d_map_%03d.dat, y/s/j%02d.lsc */
    /* 0x01 */ u8 deploy_max;          /* mission_get_deploy_max */
    /* 0x02 */ u16 allowed;         /* mission_get_allowed_mask, 0xFFFF when out of range */
    /* 0x04 */ u16 required;         /* mission_get_required_mask */
    /* 0x06 */ UnitSetup enemy[ARMY_SLOTS];
} MissionDef;                    /* size 0x8E */
#ifndef TARGET_PC /* the PC layout widens monster ids and grid numbers to 16 bits */
GAME_STATIC_ASSERT(assert_sizeof_MissionDef, sizeof(MissionDef) == 0x8E);
#endif

#endif /* GAME_MARSHAL_H */

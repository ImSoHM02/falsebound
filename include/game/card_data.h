/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Card, monster, item and spell data accessors (src/game/card_data.c,
 * 0x800A4F74-0x800A8684): the static tables in .rodata (monsters, marshals,
 * skill/item cards, experience and growth tables, missions, stages, arenas),
 * the GameData progress state in .bss (0x801BCA80) and the functions that read
 * and write it. Every accessor is range-checked and returns NULL, 0 or -1 for
 * an index that is out of range.
 */
#ifndef GAME_CARD_DATA_H
#define GAME_CARD_DATA_H

#include <dolphin/types.h>
#include <game/card.h>
#include <game/marshal.h>
#include <game/save.h>
#include <game/scene_def.h>

/* Players: GameData.player is side 0, GameData.opponent side 1. */
#define SIDE_PLAYER 0
#define SIDE_OPPONENT 1
#define SIDE_COUNT 2

/* The progress state (0x801BCA80, .bss). */
extern GameData g_game;

/*
 * One debug-menu duel (BattleSetup[2][10], 0x13 bytes each, .rodata 0x8015AE80):
 * the opponent's unit for the arena battle that debug_duel_setup sets up. The two
 * bytes in front of the unit are written to the debug variables of the scene
 * state (dbg_var_set(3, scene_arg), game_set_time_of_day(variant)).
 */
typedef struct BattleSetup {
    /* 0x00 */ u8 scene_arg;
    /* 0x01 */ u8 variant; /* 0..2 */
    /* 0x02 */ UnitSetup foe;
} BattleSetup;             /* size 0x13 */
#ifndef TARGET_PC /* the PC layout widens monster ids and grid numbers to 16 bits */
GAME_STATIC_ASSERT(assert_sizeof_BattleSetup, sizeof(BattleSetup) == 0x13);
#endif

/*
 * The static tables (src/game/card_tables.c, .rodata 0x8015B230-0x80179210). In the original build they are
 * translation units of their own that follow this one, which is why the functions here reach them through
 * their own symbols.
 */
extern const ArenaDef arena_defs[ARENA_DEF_COUNT];         /* 0x990 bytes each (arena_def_get) */
extern const StageTable stage_table;                       /* 27 stages of 0x7A0 bytes (stage_def_get) and three empty records */
#ifdef TARGET_PC
/* PC: the port defines the tables the game reads as writable copies with room for new monsters (MONSTER_CAP definitions,
 * MONSTER_CAP + 1 card numbers, the last one the blank card); card_tables.c's originals keep their own sizes. */
extern const MonsterDef monster_defs[];
#else
extern const MonsterDef monster_defs[MONSTER_COUNT];
#endif
extern const MarshalDef marshal_defs[MARSHAL_COUNT];
extern const u16 exp_table[100];               /* experience needed per level */
extern const GrowthRec monster_growth[12 * 20];     /* monster growth */
extern const u8 marshal_growth[10][3];              /* marshal stat growth periods */
extern const u16 affinity_bonus[3][11][5];          /* affinity bonuses */
extern const u8 affinity_thresholds[5];                  /* affinity difference thresholds */
extern const SkillDef skill_defs[SKILL_COUNT];
extern const char* const skill_dev_names[SKILL_COUNT]; /* names of the skill cards */
#ifdef TARGET_PC
extern const u16 monster_card_numbers[];                  /* monster id -> card number (MONSTER_CAP + 1 entries on PC) */
#else
extern const u16 monster_card_numbers[0xBC];              /* monster id -> card number */
#endif

/* 0x800A4F74: ranking entry i (0..4) or NULL. */
RankEntry* rank_get(int rank);
/* 0x800A4FA0: inserts a record by score into the ranking; returns its place (0..4) or -1 when it did not make it. */
int rank_insert(RankEntry* entry);
/* 0x800A517C: marks every ranking entry empty (monster and marshal ids 0xFF). */
void rank_clear(void);
/* 0x800A51DC: the skill card array of GameData; *size = bytes from there to the end of the saved part, rounded up to 32. */
u8* game_get_backup_block(u32* size);
/* 0x800A520C: GameData for the save file; *size = the saved size (GAMEDATA_SAVE_SIZE rounded up to 32). */
GameData* game_get_save_payload(u32* size);

/* 0x800A523C..0x800A53D0: fields of the current mission's MissionDef (story game_get_story, mission game_get_mission); 0 or 0xFFFF out of range. */
int mission_get_stage(void);  /* MissionDef.stage (0..255; declared int, not u8: the original callers do not re-extend the result) */
u16 mission_get_deploy_max(void); /* MissionDef.deploy_max (u8 in the table; declared u16 because the callers zero-extend the result as a halfword) */
u16 mission_get_required_mask(void); /* MissionDef.required */
u16 mission_get_allowed_mask(void); /* MissionDef.allowed, 0xFFFF out of range */

/* 0x800A5460: experience needed for a level (1..99). */
u16 level_to_exp(int level);
/* 0x800A54A8: level (1..99) of an experience value. */
int exp_to_level(u16 exp);
/* 0x800A5580: card number (0..9998) of a monster id, 9999 when out of range. */
int monster_card_number(int id);
/* 0x800A55C0: monster id of a card number, MONSTER_NONE when there is none. */
int monster_from_card_number(int card);
/* 0x800A5660 / 0x800A568C / 0x800A56B8 / 0x800A58D4 / 0x800A5900 / 0x800A592C: range-checked table getters. */
const SkillDef* skill_def_get(int id);
const MarshalDef* marshal_def_get(int id);
int monster_slot_mask_bit(int id, int bit);
/* 0x800A571C: radius of a monster's map unit (largest half extent), -1 for a bad id. */
f32 monster_get_radius(int id);
/* 0x800A5828: size of a monster (three u16 / 10) into out; 0 for a bad id. */
int monster_get_size(int id, f32* out);
const MonsterDef* monster_def_get(int id);
const StageDef* stage_def_get(int id);
const ArenaDef* arena_def_get(int id);

int marshal_stats_build(int with_exp, const MarshalDef* def, const MarshalRec* rec, MarshalStats* out);
int marshal_grow(u16 exp, const MarshalDef* def, MarshalRec* rec);
int marshal_set_level(int level, const MarshalDef* def, MarshalRec* rec);
int marshal_init_level(int level, const MarshalDef* def, MarshalRec* rec);
int stats_compute(int init, int side, const MarshalDef* mdef, const MarshalRec* mrec, const u8* mlevel,
                const MonsterDef* def, const MonsterRoster* roster, MonsterStats* out);
int roster_grow(u16 exp, const MonsterDef* def, MonsterRoster* roster);
int roster_set_level(int level, const MonsterDef* def, MonsterRoster* roster);
int roster_init_from_def(int level, const MonsterDef* def, MonsterRoster* roster);

ArmySlot* army_slot_get(s32 side, int slot);
int army_slot_build(ArmySlot* slot, int side, int formation, int init);
ArmySlot* army_slot_refresh(int side, int slot, int formation, int init);
Formation* formation_get(int side, int formation);
Formation* formation_set(int side, int formation, int marshal, int m0, int m1, int m2);
MarshalRec* marshal_rec_get(int side, int formation);
MonsterRoster* roster_get(int side, int id);

/* 0x800A6D08..0x800A6DAC: plain GameData field setters (return 1) and getters. */
int game_set_story_clear(u8 v);
int game_get_story_clear(void); /* GameData.story_clear (byte value; int for the same reason as mission_get_stage) */
int game_set_unk25B(u8 v);
u8 fn_800A6D40(void);
int game_set_sound_a(u8 v);
u8 game_get_sound_a(void);
int game_set_sound_b(u8 v);
u8 game_get_sound_b(void);
int game_set_flags(int v);
int game_get_flags(void);

int skill_card_compare(const u8* a, const u8* b);
void skill_cards_sort(void);
int skill_card_add(int id);
int skill_card_set(int slot, int id);
int skill_card_count(void);
int skill_card_get(int slot);
int game_set_gold(int v);
int game_get_gold(void);
int game_set_time_of_day(int v);
int game_get_time_of_day(void);
int game_set_terrain_bonus(int v);
int game_get_terrain_bonus(void);
int game_set_terrain(int v);
int game_get_terrain(void);
int game_set_mission(int mission);
int game_get_mission(void);
int game_set_story(int story);
int game_get_story(void);

int marshal_set_army_slot(int side, int slot, int army_slot);
int marshal_get_army_slot(int side, int slot);
int roster_set_formation(int side, int id, int formation);
int roster_get_formation(int side, int id);
int monster_set_seen(int side, int id, int on);
int monster_is_seen(int side, int id);
int marshal_set_unlocked(int side, int slot, int on);
int marshal_is_unlocked(int side, int slot);
int monster_set_owned(int side, int id, int on);
int monster_is_owned(int side, int id);
int debug_duel_setup(int set, int index);
int mission_setup_enemy(void);
int start_unit_give(int slot);
int mission_setup_player(void);
void challenge_roster_init(int flags);
void game_next_hero_setup(void);
void game_data_init(void);

#endif /* GAME_CARD_DATA_H */

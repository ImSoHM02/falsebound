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
extern GameData lbl_801BCA80;

/*
 * One debug-menu duel (BattleSetup[2][10], 0x13 bytes each, .rodata 0x8015AE80):
 * the opponent's unit for the arena battle that fn_800A789C sets up. The two
 * bytes in front of the unit are written to the debug variables of the scene
 * state (dbg_var_set(3, scene_arg), fn_800A7050(variant)).
 */
typedef struct BattleSetup {
    /* 0x00 */ u8 scene_arg;
    /* 0x01 */ u8 variant; /* 0..2 */
    /* 0x02 */ UnitSetup foe;
} BattleSetup;             /* size 0x13 */
GAME_STATIC_ASSERT(assert_sizeof_BattleSetup, sizeof(BattleSetup) == 0x13);

/*
 * The static tables (src/game/card_tables.c, .rodata 0x8015B230-0x80179210). In the original build they are
 * translation units of their own that follow this one, which is why the functions here reach them through
 * their own symbols.
 */
extern const ArenaDef lbl_8015B230[ARENA_DEF_COUNT];         /* 0x990 bytes each (fn_800A592C) */
extern const StageTable lbl_80167170;                       /* 27 stages of 0x7A0 bytes (fn_800A5900) and three empty records */
#ifdef TARGET_PC
/* PC: the port defines the tables the game reads as writable copies with room for new monsters (MONSTER_CAP definitions,
 * MONSTER_CAP + 1 card numbers, the last one the blank card); card_tables.c's originals keep their own sizes. */
extern const MonsterDef lbl_80175540[];
#else
extern const MonsterDef lbl_80175540[MONSTER_COUNT];
#endif
extern const MarshalDef lbl_80177F9E[MARSHAL_COUNT];
extern const u16 lbl_801781D8[100];               /* experience needed per level */
extern const GrowthRec lbl_801782A0[12 * 20];     /* monster growth */
extern const u8 lbl_80178750[10][3];              /* marshal stat growth periods */
extern const u16 lbl_8017876E[3][11][5];          /* affinity bonuses */
extern const u8 lbl_801788B8[5];                  /* affinity difference thresholds */
extern const SkillDef lbl_801788BE[SKILL_COUNT];
extern const char* const lbl_80178C14[SKILL_COUNT]; /* names of the skill cards */
#ifdef TARGET_PC
extern const u16 lbl_80179092[];                  /* monster id -> card number (MONSTER_CAP + 1 entries on PC) */
#else
extern const u16 lbl_80179092[0xBC];              /* monster id -> card number */
#endif

/* 0x800A4F74: ranking entry i (0..4) or NULL. */
RankEntry* fn_800A4F74(int rank);
/* 0x800A4FA0: inserts a record by score into the ranking; returns its place (0..4) or -1 when it did not make it. */
int fn_800A4FA0(RankEntry* entry);
/* 0x800A517C: marks every ranking entry empty (monster and marshal ids 0xFF). */
void fn_800A517C(void);
/* 0x800A51DC: the skill card array of GameData; *size = bytes from there to the end of the saved part, rounded up to 32. */
u8* fn_800A51DC(u32* size);
/* 0x800A520C: GameData for the save file; *size = the saved size (GAMEDATA_SAVE_SIZE rounded up to 32). */
GameData* fn_800A520C(u32* size);

/* 0x800A523C..0x800A53D0: fields of the current mission's MissionDef (story fn_800A7218, mission fn_800A71DC); 0 or 0xFFFF out of range. */
int fn_800A523C(void);  /* MissionDef.stage (0..255; declared int, not u8: the original callers do not re-extend the result) */
u16 fn_800A52C0(void); /* MissionDef.unk1 (u8 in the table; declared u16 because the callers zero-extend the result as a halfword) */
u16 fn_800A5348(void); /* MissionDef.unk4 */
u16 fn_800A53D0(void); /* MissionDef.unk2, 0xFFFF out of range */

/* 0x800A5460: experience needed for a level (1..99). */
u16 fn_800A5460(int level);
/* 0x800A54A8: level (1..99) of an experience value. */
int fn_800A54A8(u16 exp);
/* 0x800A5580: card number (0..9998) of a monster id, 9999 when out of range. */
int fn_800A5580(int id);
/* 0x800A55C0: monster id of a card number, MONSTER_NONE when there is none. */
int fn_800A55C0(int card);
/* 0x800A5660 / 0x800A568C / 0x800A56B8 / 0x800A58D4 / 0x800A5900 / 0x800A592C: range-checked table getters. */
const SkillDef* fn_800A5660(int id);
const MarshalDef* fn_800A568C(int id);
int fn_800A56B8(int id, int bit);
/* 0x800A571C: radius of a monster's map unit (largest half extent), -1 for a bad id. */
f32 fn_800A571C(int id);
/* 0x800A5828: size of a monster (three u16 / 10) into out; 0 for a bad id. */
int fn_800A5828(int id, f32* out);
const MonsterDef* fn_800A58D4(int id);
const StageDef* fn_800A5900(int id);
const ArenaDef* fn_800A592C(int id);

int fn_800A5958(int with_exp, const MarshalDef* def, const MarshalRec* rec, MarshalStats* out);
int fn_800A5A08(u16 exp, const MarshalDef* def, MarshalRec* rec);
int fn_800A5B7C(int level, const MarshalDef* def, MarshalRec* rec);
int fn_800A5C28(int level, const MarshalDef* def, MarshalRec* rec);
int fn_800A5CFC(int init, int side, const MarshalDef* mdef, const MarshalRec* mrec, const u8* mlevel,
                const MonsterDef* def, const MonsterRoster* roster, MonsterStats* out);
int fn_800A63AC(u16 exp, const MonsterDef* def, MonsterRoster* roster);
int fn_800A6648(int level, const MonsterDef* def, MonsterRoster* roster);
int fn_800A66F4(int level, const MonsterDef* def, MonsterRoster* roster);

ArmySlot* fn_800A67E8(int side, int slot);
int fn_800A6848(ArmySlot* slot, int side, int formation, int init);
ArmySlot* fn_800A69F4(int side, int slot, int formation, int init);
Formation* fn_800A6A88(int side, int formation);
Formation* fn_800A6AE8(int side, int formation, int marshal, int m0, int m1, int m2);
MarshalRec* fn_800A6BF0(int side, int formation);
MonsterRoster* fn_800A6C94(int side, int id);

/* 0x800A6D08..0x800A6DAC: plain GameData field setters (return 1) and getters. */
int fn_800A6D08(u8 v);
int fn_800A6D1C(void); /* GameData.story_clear (byte value; int for the same reason as fn_800A523C) */
int fn_800A6D2C(u8 v);
u8 fn_800A6D40(void);
int fn_800A6D50(u8 v);
u8 fn_800A6D64(void);
int fn_800A6D74(u8 v);
u8 fn_800A6D88(void);
int fn_800A6D98(int v);
int fn_800A6DAC(void);

int fn_800A6DBC(const u8* a, const u8* b);
void fn_800A6E80(void);
int fn_800A6EBC(int id);
int fn_800A6F10(int slot, int id);
int fn_800A6F54(void);
int fn_800A7000(int slot);
int fn_800A702C(int v);
int fn_800A7040(void);
int fn_800A7050(int v);
int fn_800A7094(void);
int fn_800A70B8(int v);
int fn_800A7114(void);
int fn_800A7124(int v);
int fn_800A714C(void);
int fn_800A715C(int mission);
int fn_800A71DC(void);
int fn_800A71EC(int story);
int fn_800A7218(void);

int fn_800A7228(int side, int slot, int army_slot);
int fn_800A7300(int side, int slot);
int fn_800A73AC(int side, int id, int formation);
int fn_800A7448(int side, int id);
int fn_800A74C4(int side, int id, int on);
int fn_800A7550(int side, int id);
int fn_800A75D8(int side, int slot, int on);
int fn_800A76B8(int side, int slot);
int fn_800A7770(int side, int id, int on);
int fn_800A7814(int side, int id);
int fn_800A789C(int set, int index);
int fn_800A7B1C(void);
int fn_800A7DD8(int slot);
int fn_800A7EB8(void);
void fn_800A7F74(int flags);
void fn_800A8280(void);
void fn_800A8428(void);

#endif /* GAME_CARD_DATA_H */

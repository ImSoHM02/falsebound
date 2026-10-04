/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * GameData is the in-RAM progress state (0x801BCA80). Its first 0x114C bytes
 * are the persistent save payload; the rest (the runtime army slots) is
 * rebuilt from it. This header also describes the memory card file image and
 * the checksum, and the save/load work context.
 */
#ifndef GAME_SAVE_H
#define GAME_SAVE_H

#include <dolphin/types.h>
#include <dolphin/card.h>
#include <game/card.h>
#include <game/marshal.h>

#define SKILL_CARD_SLOTS 0x200 /* skill/magic cards the player can carry */
#define RANK_ENTRIES 5

/*
 * Best-team record (ranking), 16 bytes, GameData.ranking[5] sorted by score
 * (descending, insertion by fn_800A4FA0, empty records have 0xFF ids).
 * Filled from the marshal slot at the end of a mission (fn_800C8664).
 */
typedef struct RankEntry {
    struct {
        u8 level;
        u8 id;                  /* monster id, 0xFF = empty */
    } monster[ARMY_MONSTERS];   /* 0x00..0x05 */
    /* 0x06 */ u8 marshal_level;
    /* 0x07 */ u8 marshal_id;   /* MarshalDef index, >= MARSHAL_COUNT = empty */
    /* 0x08 */ u32 score;
    /* 0x0C */ u32 unkC;
} RankEntry;                    /* size 0x10 */
GAME_STATIC_ASSERT(assert_sizeof_RankEntry, sizeof(RankEntry) == 0x10);

/*
 * The player's side (GameData.player, 0x12EC bytes at GameData+0x260).
 * marshals[] is indexed [story][formation] (fn_800A6BF0: 0x1034 + story*0x50 + i*8).
 */
typedef struct PlayerData {
    /* 0x000 */ MonsterRoster roster[ROSTER_COUNT];
    /* 0xDD4 */ MarshalRec marshals[STORY_COUNT][MARSHAL_SLOTS];
    /* 0xEC4 */ Formation formation[MARSHAL_SLOTS];
    /* 0xEEC */ ArmySlot slot[ARMY_SLOTS];
} PlayerData;                    /* size 0x12EC */

/* The opponent's side (GameData.opponent, 0x124C bytes at GameData+0x154C): same layout with one marshal row. */
typedef struct OpponentData {
    /* 0x000 */ MonsterRoster roster[ROSTER_COUNT];
    /* 0xDD4 */ MarshalRec marshals[MARSHAL_SLOTS];
    /* 0xE24 */ Formation formation[MARSHAL_SLOTS];
    /* 0xE4C */ ArmySlot slot[ARMY_SLOTS];
} OpponentData;                  /* size 0x124C */

/* Bits of GameData.story_clear (+0x25C). */
#define STORY_CLEAR_YUGI 0x01
#define STORY_CLEAR_SETO 0x02
#define STORY_CLEAR_JOEY 0x04

/*
 * Global progress / save state, one instance at 0x801BCA80 (.bss, 0x27A0).
 * Persistent part: bytes [0, GAMEDATA_SAVE_SIZE). Initialised by fn_800A8428.
 * Confidence: high for the layout and sizes (every region is addressed by
 * range-checked accessors in fn_800A4F74..fn_800A8280), medium for names.
 */
typedef struct GameData {
    /* 0x000 */ RankEntry ranking[RANK_ENTRIES];
    /* 0x050 */ u8 skill_cards[SKILL_CARD_SLOTS]; /* SkillDef ids, 0xFF = empty; sorted by fn_800A6E80 */
    /* 0x250 */ u32 gold;            /* money; the map scene mirrors it in MapScene.gold */
    /* 0x254 */ u32 flags;           /* runtime flags (bit 1 replay mode, 0x80 loading, 0x400 script yielded, ...) */
    /* 0x258 */ u8 unk258;
    /* 0x259 */ u8 sound_a;          /* stored from sound driver getters fn_800DB028/fn_800DB040 at init */
    /* 0x25A */ u8 sound_b;
    /* 0x25B */ u8 unk25B;           /* fn_800A6D2C / fn_800A6D40 */
    /* 0x25C */ u8 story_clear;      /* STORY_CLEAR_* bits (hub scene tests bits 0..2) */
    /* 0x25D */ u8 story;            /* 0 Yugi, 1 Seto, 2 Joey (fn_800A71EC / fn_800A7218) */
    /* 0x25E */ u8 mission;          /* mission index inside the story (fn_800A715C / fn_800A71DC) */
    /* 0x25F */ u8 unk25F;
    /* 0x260 */ PlayerData player;
    /* 0x154C */ OpponentData opponent;
    /* 0x2798 */ u8 terrain;         /* 0..7, set by the battle enter from the arena (fn_800A7124) */
    /* 0x2799 */ u8 terrain_bonus;   /* bit 4 side, low nibble tier, bit 5 extra (fn_800A70B8), read by fn_800A5CFC */
    /* 0x279A */ u8 unk279A[6];
} GameData;                          /* size 0x27A0 */
GAME_STATIC_ASSERT(assert_PlayerData_marshals, GAME_OFFSETOF(PlayerData, marshals) == 0xDD4);
GAME_STATIC_ASSERT(assert_PlayerData_formation, GAME_OFFSETOF(PlayerData, formation) == 0xEC4);
GAME_STATIC_ASSERT(assert_PlayerData_slot, GAME_OFFSETOF(PlayerData, slot) == 0xEEC);
GAME_STATIC_ASSERT(assert_sizeof_PlayerData, sizeof(PlayerData) == 0x12EC);
GAME_STATIC_ASSERT(assert_sizeof_OpponentData, sizeof(OpponentData) == 0x124C);
GAME_STATIC_ASSERT(assert_GameData_player, GAME_OFFSETOF(GameData, player) == 0x260);
GAME_STATIC_ASSERT(assert_GameData_opponent, GAME_OFFSETOF(GameData, opponent) == 0x154C);
GAME_STATIC_ASSERT(assert_GameData_terrain, GAME_OFFSETOF(GameData, terrain) == 0x2798);
GAME_STATIC_ASSERT(assert_sizeof_GameData, sizeof(GameData) == 0x27A0);

/* The saved payload ends where the player's runtime ArmySlots begin (GameData+0x114C). */
#define GAMEDATA_SAVE_SIZE 0x114C
/* fn_800A520C rounds it up to 32 bytes for the card file, so 0x14 bytes of slot[0] are written too. */
#define GAMEDATA_SAVE_FILE_SIZE 0x1160

/*
 * Memory card file image (fn_800D41C4 write, fn_800D4FE4 read, fn_800D797C
 * setup). One file, three 8 KiB blocks (0x6000 bytes):
 *
 *   0x0000  comment line 1, 0x20 bytes (a 32-byte string)
 *   0x0020  comment line 2, 0x20 bytes
 *   0x0040  banner + icon image, 0x4000 bytes, copied from icon/card_{y,s,j}.bin on
 *           the disc (story selects the file); CARDStat: commentAddr 0, iconAddr 0x40,
 *           banner format RGB5A3, icons RGB5A3
 *   0x4200  SaveFileHeader (16-bit checksum + 16-bit version), padded to 0x200
 *   0x4400  GameData[0 .. GAMEDATA_SAVE_FILE_SIZE)
 *
 * File name, game name, comments are fixed strings in .rodata at 0x80181338
 * and 0x80181358. The checksum is the XOR of every big-endian halfword of the
 * data area, XOR 0x4C6B, computed with the checksum field set to 0
 * (fn_800D40E4).
 */
typedef struct SaveFileHeader {
    /* 0x00 */ u16 checksum;
    /* 0x02 */ u16 version;          /* 1 */
} SaveFileHeader;

#define SAVEFILE_COMMENT_OFFSET 0x0000
#define SAVEFILE_ICON_OFFSET 0x0040
#define SAVEFILE_ICON_SIZE 0x4000
#define SAVEFILE_HEADER_OFFSET 0x4200
#define SAVEFILE_DATA_OFFSET 0x4400
#define SAVEFILE_CHECKSUM_KEY 0x4C6B
#define SAVEFILE_VERSION 1
#define SAVEFILE_SIZE 0x6000

/*
 * Save/load work context (fn_8002B7EC returns its address inside the arena),
 * driven as a state machine by fn_800D41C4/fn_800D4FE4/fn_800D5B54/fn_800D68E8/
 * fn_800D6FD8. The file image buffer follows the structure (32-byte aligned
 * after offset 0xA167). Offsets are from the start of the context.
 */
typedef struct SaveCtx {
    /* 0x0000 */ u8 card_work_area[0xA000]; /* CARDMountAsync work area (CARD_WORKAREA_SIZE) */
    /* 0xA000 */ CARDFileInfo file;         /* chan 0xA000, fileNo 0xA004 */
    /* 0xA014 */ CARDStat stat;             /* 0x6C bytes */
    /* 0xA080 */ char file_name[0x20];
    /* 0xA0A0 */ char comment1[0x20];
    /* 0xA0C0 */ char comment2[0x20];
    /* 0xA0E0 */ s32 chan;
    /* 0xA0E4 */ s32 unkA0E4;
    /* 0xA0E8 */ s32 sector_size;
    /* 0xA0EC */ void* data;                /* payload source/destination (&GameData) */
    /* 0xA0F0 */ s32 data_size_aligned;     /* 0x1200 */
    /* 0xA0F4 */ s32 data_size;             /* 0x1160 */
    /* 0xA0F8 */ s32 icon_area_size;        /* 0x4200 */
    /* 0xA0FC */ s32 file_size;             /* 0x5600 before rounding to the sector size */
    /* 0xA100 */ s32 unkA100;
    /* 0xA104 */ s32 unkA104;
    /* 0xA108 */ s32 async_result;
    /* 0xA10C */ s32 unkA10C;
    /* 0xA110 */ s32 card_result;           /* last CARD_RESULT_* */
    /* 0xA114 */ s32 op;                    /* current operation (0x14, 0x17, 0x28 ... see fn_800D3834) */
    /* 0xA118 */ s32 unkA118;
    /* 0xA11C */ s32 step;                  /* state machine step */
    /* 0xA120 */ s32 substep;
    /* 0xA124 */ s32 unkA124;
    /* 0xA128 */ s32 message;               /* message id shown for the current state */
    /* 0xA12C */ s32 async_done;
    /* 0xA130 */ s32 async_has_result;
    /* 0xA134 */ s32 shown_message;
    /* 0xA138 */ s32 unkA138;
    /* 0xA13C */ s32 unkA13C;
    /* 0xA140 */ s32 unkA140;
    /* 0xA144 */ s16 unkA144;
} SaveCtx;
GAME_STATIC_ASSERT(assert_SaveCtx_stat, GAME_OFFSETOF(SaveCtx, stat) == 0xA014);
GAME_STATIC_ASSERT(assert_SaveCtx_chan, GAME_OFFSETOF(SaveCtx, chan) == 0xA0E0);
GAME_STATIC_ASSERT(assert_SaveCtx_data, GAME_OFFSETOF(SaveCtx, data) == 0xA0EC);
GAME_STATIC_ASSERT(assert_SaveCtx_step, GAME_OFFSETOF(SaveCtx, step) == 0xA11C);

/*
 * 0x800D380C: reads the word at +0xA13C (SaveCtx.unkA13C) of the save context
 * that fn_8002B7EC returns. main asks it while GameSysState.save_busy is set;
 * a non-zero answer, together with save_busy, blocks the soft reset.
 */
int fn_800D380C(void);

#endif /* GAME_SAVE_H */

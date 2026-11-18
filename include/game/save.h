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
 * (descending, insertion by rank_insert, empty records have 0xFF ids).
 * Filled from the marshal slot at the end of a mission (cmenu_update).
 */
typedef struct RankMonster {
    u8 level;
    MonId id;                   /* monster id, 0xFF = empty */
} RankMonster;

typedef struct RankEntry {
    RankMonster monster[ARMY_MONSTERS]; /* 0x00..0x05 */
    /* 0x06 */ u8 marshal_level;
    /* 0x07 */ u8 marshal_id;   /* MarshalDef index, >= MARSHAL_COUNT = empty */
    /* 0x08 */ u32 score;
    /* 0x0C */ u32 unkC;
} RankEntry;                    /* size 0x10 */
#ifndef TARGET_PC /* the PC layout widens monster ids and grid numbers to 16 bits */
GAME_STATIC_ASSERT(assert_sizeof_RankEntry, sizeof(RankEntry) == 0x10);
#endif

/*
 * The player's side (GameData.player, 0x12EC bytes at GameData+0x260).
 * marshals[] is indexed [story][formation] (marshal_rec_get: 0x1034 + story*0x50 + i*8).
 */
typedef struct PlayerData {
    /* 0x000 */ MonsterRoster roster[ROSTER_CAP];
    /* 0xDD4 */ MarshalRec marshals[STORY_COUNT][MARSHAL_SLOTS];
    /* 0xEC4 */ Formation formation[MARSHAL_SLOTS];
#ifdef TARGET_PC
    /* PC: the key hash (8 bytes, 0 = none) of the new monster held by each id from MONSTER_COUNT; saved. */
    u8 mon_key[ROSTER_CAP - MONSTER_COUNT][8];
#endif
    /* 0xEEC */ ArmySlot slot[ARMY_SLOTS];
} PlayerData;                    /* size 0x12EC */

/* The opponent's side (GameData.opponent, 0x124C bytes at GameData+0x154C): same layout with one marshal row. */
typedef struct OpponentData {
    /* 0x000 */ MonsterRoster roster[ROSTER_CAP];
    /* 0xDD4 */ MarshalRec marshals[MARSHAL_SLOTS];
    /* 0xE24 */ Formation formation[MARSHAL_SLOTS];
    /* 0xE4C */ ArmySlot slot[ARMY_SLOTS];
} OpponentData;                  /* size 0x124C */

/* Bits of GameData.story_clear (+0x25C). */
#define STORY_CLEAR_YUGI 0x01
#define STORY_CLEAR_SETO 0x02
#define STORY_CLEAR_JOEY 0x04

/* Bits of GameData.flags (+0x254), read and written through game_get_flags / game_set_flags. */
#define GAME_FLAG_SCRIPT_STARTED 0x001 /* a mission script start ran; map_enter fades in from black only when set */
#define GAME_FLAG_HUB_INTRO_DONE 0x002 /* the hub intro of this mission has been played (story mode proper) */
#define GAME_FLAG_SETUP_GOTO     0x004 /* map opcode 27 ran in the set-up section; never read */
#define GAME_FLAG_CARDS_OPENED   0x008 /* the hub has opened the card menu once for this mission */
#define GAME_FLAG_WAITING        0x080 /* a waiting script command is in progress (first-frame latch) */
#define GAME_FLAG_CAN_CLOSE      0x100 /* the briefing or results window may be closed with A */
#define GAME_FLAG_YIELD          0x400 /* the script interpreter yields for this frame */

/*
 * Global progress / save state, one instance at 0x801BCA80 (.bss, 0x27A0).
 * Persistent part: bytes [0, GAMEDATA_SAVE_SIZE). Initialised by game_data_init.
 * Every region is addressed by range-checked accessors in rank_get..game_next_hero_setup.
 */
typedef struct GameData {
    /* 0x000 */ RankEntry ranking[RANK_ENTRIES];
    /* 0x050 */ u8 skill_cards[SKILL_CARD_SLOTS]; /* SkillDef ids, 0xFF = empty; sorted by skill_cards_sort */
    /* 0x250 */ u32 gold;            /* money; the map scene mirrors it in MapScene.gold */
    /* 0x254 */ u32 flags;           /* runtime flags, GAME_FLAG_* (every bit: handbook 3.10) */
    /* 0x258 */ u8 unk258;
    /* 0x259 */ u8 sound_a;          /* stored from sound driver getters sd_get_volume_a/sd_get_volume_b at init */
    /* 0x25A */ u8 sound_b;
    /* 0x25B */ u8 swap_off;           /* the options window's SWAP MODE: 0 ON, 1 OFF (after a battle on the map, ON pushes the
                                       two units apart, OFF makes them back off from each other; map_engage_step) */
    /* 0x25C */ u8 story_clear;      /* STORY_CLEAR_* bits (hub scene tests bits 0..2) */
    /* 0x25D */ u8 story;            /* 0 Yugi, 1 Seto, 2 Joey (game_set_story / game_get_story) */
    /* 0x25E */ u8 mission;          /* mission index inside the story (game_set_mission / game_get_mission) */
    /* 0x25F */ u8 unk25F;
    /* 0x260 */ PlayerData player;
    /* 0x154C */ OpponentData opponent;
    /* 0x2798 */ u8 terrain;         /* 0..7, set by the battle enter from the arena (game_set_terrain) */
    /* 0x2799 */ u8 terrain_bonus;   /* bit 4 side, low nibble tier, bit 5 extra (game_set_terrain_bonus), read by
                                        stats_compute */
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
#ifdef TARGET_PC
/* PC: the roster has ROSTER_CAP records and the key table follows the formations (save version 2). */
#define GAMEDATA_SAVE_SIZE ((u32) GAME_OFFSETOF(GameData, player.slot))
#define GAMEDATA_SAVE_FILE_SIZE ((GAMEDATA_SAVE_SIZE + 0x1F) & ~0x1F)
#else
#define GAMEDATA_SAVE_SIZE 0x114C
/* game_get_save_payload rounds it up to 32 bytes for the card file, so 0x14 bytes of slot[0] are written too. */
#define GAMEDATA_SAVE_FILE_SIZE 0x1160
#endif

/*
 * Memory card file image (save_write write, save_read read, save_ctx_init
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
 * (save_checksum).
 */
typedef struct SaveFileHeader {
    /* 0x00 */ u16 checksum;
    /* 0x02 */ u16 version;          /* 1 */
} SaveFileHeader;

#define SAVEFILE_COMMENT_OFFSET 0x0000
#define SAVEFILE_ICON_OFFSET 0x0040
#define SAVEFILE_ICON_SIZE 0x4000
#define SAVEFILE_HEADER_OFFSET 0x4200
#define SAVEFILE_HEADER_AREA_SIZE 0x0200 /* the header padded to 0x200; the data follows it */
#define SAVEFILE_DATA_OFFSET 0x4400
#define SAVEFILE_CHECKSUM_KEY 0x4C6B
#ifdef TARGET_PC
/* PC-native layout (roster of ROSTER_CAP, 16-bit ids in formations and rankings, key table); older files are
   converted */
#define SAVEFILE_VERSION 3
#else
#define SAVEFILE_VERSION 1
#endif
#define SAVEFILE_SIZE 0x6000

/* Results of the UI flows save_flow_check, save_flow_load and save_flow_save (0 while running). */
#define SAVE_FLOW_DONE 0x100
#define SAVE_FLOW_CANCELLED 0x200 /* left with "Continue without saving" or No */
#define SAVE_FLOW_ERASED 0x300    /* load flow: the corrupt file was deleted */

/* Menu states of the card flows (SaveCtx.state). The three flows share the numbers; save_msg_draw draws the
   choice labels and the "next" arrow from them. */
#define SAVE_STATE_INIT          0x00 /* not started: the next call sets up the context */
#define SAVE_STATE_MOUNT         0x01 /* mount the card (save_card_mount_first) */
#define SAVE_STATE_OPEN          0x02 /* open the save file */
#define SAVE_STATE_READ          0x03 /* load flow: read and check the file */
#define SAVE_STATE_CHECK_SPACE   0x04 /* no file yet: check the free space for a new one */
#define SAVE_STATE_FORMAT        0x05 /* format the card */
#define SAVE_STATE_CREATE        0x06 /* save flow: "press A to begin saving", then create the file */
#define SAVE_STATE_WRITE         0x08 /* save flow: write the image */
#define SAVE_STATE_CLOSE_DONE    0x0A /* close the card and report SAVE_FLOW_DONE */
#define SAVE_STATE_CLOSE_CANCEL  0x0B /* close the card and report SAVE_FLOW_CANCELLED (save flow: ask to go on first) */
#define SAVE_STATE_CLOSE_ERASED  0x0C /* load flow: close the card and report SAVE_FLOW_ERASED */
#define SAVE_STATE_NEEDS_FORMAT  0x14 /* the card needs formatting: Format or Continue, then the format question */
#define SAVE_STATE_OVERWRITE_ASK 0x15 /* save flow: overwrite the existing file? */
#define SAVE_STATE_GO_ON_ASK     0x16 /* after a cancel or error: go on without saving (save) or start anyway (check) */
#define SAVE_STATE_ERROR         0x17 /* an error message; a swapped card starts over */
#define SAVE_STATE_DATA_EXISTS   0x18 /* card check: a save file exists already; A starts the game, B cancels */
#define SAVE_STATE_FINISHED      0x19 /* saved, loaded or formatted: A leaves */
#define SAVE_STATE_CORRUPT       0x28 /* load flow: the file is corrupt: Delete or Continue, then the delete question */
#define SAVE_STATE_DELETE        0x29 /* load flow: delete the corrupt file */

/* Text ids of the memory card messages (SaveCtx.message, shown_message; docs/game-engine.md, "The card flows and their
   messages"). */
#define SAVE_MSG_FATAL             0x5EF /* CARD_RESULT_FATAL_ERROR */
#define SAVE_MSG_NO_CARD           0x639 /* "NO MEMORY CARD IN SLOT A." */
/* "GAME PROGRESS CANNOT BE SAVED. START GAME ANYWAY?" (NEW GAME check, Yes / No) */
#define SAVE_MSG_START_ANYWAY      0x63A
#define SAVE_MSG_NEEDS_FORMAT      0x63B /* "... IS CORRUPTED AND NEEDS TO BE FORMATTED." (Format / Continue) */
#define SAVE_MSG_DAMAGED           0x63C /* "... IS DAMAGED AND CANNOT BE USED." (IOERROR) */
#define SAVE_MSG_FORMAT_ASK        0x63D /* A to begin formatting */
#define SAVE_MSG_FORMATTING        0x63E /* while CARDFormatAsync runs */
#define SAVE_MSG_BAD_SECTOR        0x63F /* sector size other than 0x2000 */
#define SAVE_MSG_NO_SPACE          0x641 /* "THERE IS NOT ENOUGH FREE SPACE ..." */
#define SAVE_MSG_DATA_EXISTS       0x643 /* "DATA FOR THIS GAME ALREADY EXISTS. ..." (NEW GAME check) */
#define SAVE_MSG_OVERWRITE_ASK     0x644 /* overwrite the existing file? (No selected) */
#define SAVE_MSG_SAVE_ASK          0x645 /* "PRESS THE A BUTTON TO BEGIN SAVING DATA" */
#define SAVE_MSG_SAVING            0x646 /* while CARDWriteAsync runs */
#define SAVE_MSG_SAVED             0x647 /* "SAVE SUCCESSFUL." */
#define SAVE_MSG_SAVE_FAILED       0x648 /* "SAVE FAILED." */
#define SAVE_MSG_CHECKING          0x64A /* while the free space is checked (save_card_check_space) */
#define SAVE_MSG_LOADING           0x64B /* while CARDReadAsync runs */
#define SAVE_MSG_FORMATTED         0x64C /* "FORMAT SUCCESSFUL." */
#define SAVE_MSG_NO_DATA           0x64D /* no save file on the card */
#define SAVE_MSG_LOADED            0x64E /* a good file was read */
#define SAVE_MSG_LOAD_FAILED       0x64F /* "LOAD FAILED." */
#define SAVE_MSG_DATA_CORRUPT      0x651 /* "THE ... DATA ... IS CORRUPT AND MUST BE DELETED." (Delete / Continue) */
#define SAVE_MSG_NEEDS_FORMAT_LOAD 0x652 /* the load flow shows it instead of SAVE_MSG_NEEDS_FORMAT */
#define SAVE_MSG_WRONG_DEVICE      0x653 /* CARD_RESULT_WRONGDEVICE from the mount */
#define SAVE_MSG_DELETE_ASK        0x654 /* A to begin deleting */
#define SAVE_MSG_DELETING          0x655 /* while CARDDeleteAsync runs */
#define SAVE_MSG_DELETED           0x656 /* "DELETE SUCCESSFUL." */

/*
 * Save/load work context (save_get_ctx returns its address inside the arena),
 * driven as a state machine by save_flow_save (save), save_flow_load (load) and
 * save_flow_check (card check). The file image buffer follows the structure (32-byte
 * aligned after offset 0xA148). Offsets are from the start of the context.
 *
 * The async CARD calls report through callbacks (save_card_cb, save_card_detach_cb) that
 * set the *_fired flags. The helpers (save_card_close ... save_card_mount_first) return 0
 * while pending, 1 when done and 2 on an error, with the error's text id in
 * message.
 */

/* Results of the card helpers (save_write, save_read, save_card_*). */
#define SAVE_PENDING 0
#define SAVE_DONE    1
#define SAVE_FAILED  2

/* SaveCtx.substep of an async CARD call. */
#define SAVE_SUB_ISSUE 0 /* the call is not yet issued */
#define SAVE_SUB_WAIT  1 /* issued, waiting for the callback */

/* SaveCtx.step of save_write. */
#define SAVE_WRITE_LOAD_ICONS 0 /* queue the story's banner and icon file (save_on_icon_loaded moves on) */
#define SAVE_WRITE_GET_STATUS 1 /* CARDGetStatus */
#define SAVE_WRITE_SET_ICONS  2 /* fill in the banner and icon fields of the status */
#define SAVE_WRITE_SECTOR     3 /* CARDGetSectorSize */
#define SAVE_WRITE_DATA       4 /* build the image and CARDWriteAsync it */
#define SAVE_WRITE_STATUS     5 /* CARDSetStatusAsync */
typedef struct SaveCtx {
    /* 0x0000 */ u8 card_work_area[CARD_WORKAREA_SIZE]; /* CARDMountAsync work area */
    /* 0xA000 */ CARDFileInfo file;
    /* 0xA014 */ CARDStat stat;             /* 0x6C bytes */
    /* 0xA080 */ char file_name[0x20];
    /* 0xA0A0 */ char comment1[0x20];
    /* 0xA0C0 */ char comment2[0x20];
    /* 0xA0E0 */ s32 chan;                  /* memory card slot, always 0 */
    /* 0xA0E4 */ s32 mem_size;              /* CARDProbeEx */
    /* 0xA0E8 */ u32 sector_size;           /* CARDProbeEx; only 0x2000 is accepted */
    /* 0xA0EC */ void* data;                /* payload source/destination (&GameData) */
    /* 0xA0F0 */ s32 data_size_aligned;     /* data_size rounded up to 0x200 (0x1200) */
    /* 0xA0F4 */ u32 data_size;             /* 0x1160 (game_get_save_payload) */
    /* 0xA0F8 */ s32 icon_area_size;        /* banner and icon area, 0x4040 rounded up to 0x200 = 0x4200 */
    /* 0xA0FC */ s32 file_size;             /* icon_area_size + 0x200 + data_size_aligned = 0x5600, rounded up to
                                               sector_size at create time */
    /* 0xA100 */ s32 free_bytes;            /* CARDFreeBlocks */
    /* 0xA104 */ s32 free_files;
    /* 0xA108 */ s32 async_result;          /* return value of the last async call */
    /* 0xA10C */ s32 detach_result;         /* result delivered to save_card_detach_cb (the detach callback of
                                               CARDMountAsync) */
    /* 0xA110 */ s32 card_result;           /* last CARD_RESULT_* */
    /* 0xA114 */ s32 state;                 /* menu state (SAVE_STATE_*) */
    /* 0xA118 */ s32 sub;                   /* sub state inside a dialog state */
    /* 0xA11C */ s32 step;                  /* step of the current helper */
    /* 0xA120 */ s32 substep;               /* 0 = call not yet issued, 1 = issued, wait for the callback */
    /* 0xA124 */ s32 file_open;
    /* 0xA128 */ s32 message;               /* text id the last helper wants shown */
    /* 0xA12C */ s32 detach_fired;          /* save_card_detach_cb (detach callback) has run */
    /* 0xA130 */ s32 callback_fired;        /* the async call finished (save_card_cb or an immediate error) */
    /* 0xA134 */ s32 shown_message;         /* text id on screen (drawn by save_msg_draw) */
    /* 0xA138 */ s32 choice;                /* highlighted button: 1 left, -1 right, 0 none */
    /* 0xA13C */ s32 writing;               /* set while the card is being created/written: blocks the soft reset */
    /* 0xA140 */ s32 retry;                 /* 1 after a card error was shown, 2 after the card was swapped */
    /* 0xA144 */ s16 mode;                  /* 1 save, 2 load, 0 card check; selects the OK button text */
} SaveCtx;
GAME_STATIC_ASSERT(assert_SaveCtx_file, GAME_OFFSETOF(SaveCtx, file) == 0xA000);
GAME_STATIC_ASSERT(assert_SaveCtx_stat, GAME_OFFSETOF(SaveCtx, stat) == 0xA014);
GAME_STATIC_ASSERT(assert_SaveCtx_file_name, GAME_OFFSETOF(SaveCtx, file_name) == 0xA080);
GAME_STATIC_ASSERT(assert_SaveCtx_chan, GAME_OFFSETOF(SaveCtx, chan) == 0xA0E0);
GAME_STATIC_ASSERT(assert_SaveCtx_data, GAME_OFFSETOF(SaveCtx, data) == 0xA0EC);
GAME_STATIC_ASSERT(assert_SaveCtx_state, GAME_OFFSETOF(SaveCtx, state) == 0xA114);
GAME_STATIC_ASSERT(assert_SaveCtx_step, GAME_OFFSETOF(SaveCtx, step) == 0xA11C);
GAME_STATIC_ASSERT(assert_SaveCtx_mode, GAME_OFFSETOF(SaveCtx, mode) == 0xA144);
GAME_STATIC_ASSERT(assert_sizeof_SaveCtx, sizeof(SaveCtx) == 0xA148);

/* CARD_STAT setters of the SDK's card.h that the game uses (not in this card.h revision). */
#define CARD_STAT_ANIM_MASK 4
#define CARD_STAT_ANIM_LOOP 0
#define CARDSetBannerFormat(stat, format) \
    ((stat)->bannerFormat = (u8)(((stat)->bannerFormat & ~CARD_STAT_BANNER_MASK) | (format)))
#define CARDSetIconAnim(stat, anim) \
    ((stat)->bannerFormat = (u8)(((stat)->bannerFormat & ~CARD_STAT_ANIM_MASK) | (anim)))
#define CARDSetIconAddr(stat, addr) ((stat)->iconAddr = (u32)(addr))
#define CARDSetCommentAddr(stat, addr) ((stat)->commentAddr = (u32)(addr))
#define CARDSetIconFormat(stat, n, format) \
    ((stat)->iconFormat = (u16)(((stat)->iconFormat & ~(CARD_STAT_ICON_MASK << (2 * (n)))) | ((format) << (2 * (n)))))
#define CARDSetIconSpeed(stat, n, speed) \
    ((stat)->iconSpeed = (u16)(((stat)->iconSpeed & ~(CARD_STAT_SPEED_MASK << (2 * (n)))) | ((speed) << (2 * (n)))))

/*
 * 0x800D380C: reads the word at +0xA13C (SaveCtx.writing) of the save context
 * that save_get_ctx returns. main asks it while GameSysState.save_busy is set.
 * A non-zero answer, together with save_busy, blocks the soft reset.
 */
int save_is_busy(void);

/* 0x800D797C: resets the save context (card channel, buffer sizes, file name and comments, state machine) before a
   save, load or card check. Always returns 0. */
int save_ctx_init(void);

/* 0x800D3834: draws the memory card message window and prompts of the screen that is running (GameSysState.save_busy !=
   0). */
void save_msg_draw(void);

/*
 * The three memory card state machines that card_screen_step steps once per frame while GameSysState.save_busy is set
 * (1 card check, 2 load, 3..5 save with mode = save_busy - 3). The result is 0x100 when the screen finished, 0x200 when
 * it was cancelled or failed and (load only) 0x300; any other value means it is still running. `unused` is not read.
 */
int save_flow_save(int mode);
int save_flow_load(int unused);
int save_flow_check(int unused);

#endif /* GAME_SAVE_H */

/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * The game's interface to the Konami sound driver (src/game/sound_if.c,
 * 0x800CA3C4-0x800CAF74). Every function is a thin wrapper that checks the
 * state flags below, clamps its arguments and forwards to a driver entry point
 * (include/sound/driver.h). The unit also owns the "animation cue" tables: one
 * 0x100 byte slot per monster, item or misc object that says which sound to
 * play at which animation (loaded from sd_intr/m%03d.bin and friends, or from
 * the archive sd_intr/SECTL.MRG when the loader mode is nonzero).
 */
#ifndef GAME_SOUND_IF_H
#define GAME_SOUND_IF_H

#include <dolphin/types.h>

/* Number of cue slots: 0xBB monsters ("m"), 0x3D items ("item") and 8 misc ("etc"), in that order. */
#define SND_SLOT_COUNT 256
#define SND_SLOT_MONSTER_COUNT 0xBB
#define SND_SLOT_ITEM_COUNT 0x3D
#define SND_SLOT_ETC_COUNT 8
#define SND_SLOT_ITEM_BASE SND_SLOT_MONSTER_COUNT
#define SND_SLOT_ETC_BASE (SND_SLOT_ITEM_BASE + SND_SLOT_ITEM_COUNT)
/* Cues per slot (4 bytes each, a slot is 0x100 bytes). */
#define SND_CUES_PER_SLOT 64
/* Number of sound groups (banks) the driver holds at once. */
#define SND_GROUP_COUNT 8

/* Kinds accepted by fn_800CA88C and fn_800CA944. */
#define SND_KIND_MONSTER 0
#define SND_KIND_ITEM 1
#define SND_KIND_ETC 2
/* fn_800CA944 only: read the whole archive sd_intr/SECTL.MRG (0xF800 bytes = the 0xF8 monster and item slots; the 8 etc slots stay empty) in one request. */
#define SND_KIND_ALL 3

/*
 * One cue, 4 bytes. A slot is read until the first cue whose type is 0xF (the
 * value fn_800CAE14 fills every cue with; the files overwrite it). The battle
 * and map code (fn_800B99B0, fn_800B9A90, fn_800D1BE4) walk a slot and, for each
 * cue whose animation matches the one that just started, call fn_800CA7BC with
 * the cue's sound (its low byte indexes the monster's bank).
 */
typedef struct SndCue {
    /* 0x0 */ u16 type : 4;  /* trigger the cue belongs to (matched against fn_800B9A90's first argument; the files use 1 and 3), 0xF = unused */
    /* 0x0 */ u16 mode : 2;  /* 1 / 2 restrict the cue to one value of a battle flag; 0 and 3 always fire */
    /* 0x0 */ u16 anim : 10; /* animation (motion) id */
    /* 0x2 */ u16 sound;     /* 0x9000 | index of the sound in the actor's bank (the files hold 0x9000 to 0x9004); argument of fn_800CA7BC */
} SndCue;                    /* size 4 */

/* State of the interface layer, one instance at 0x801C1060 (.bss, 0x10018 bytes with the alignment padding). */
typedef struct SndIfState {
    /* 0x00000 */ SndCue cues[SND_SLOT_COUNT][SND_CUES_PER_SLOT];
    /* 0x10000 */ u16 group_bank[SND_GROUP_COUNT]; /* bank held by each group, 0xFFFF = none */
    /* 0x10010 */ u8 active : 1;                   /* fn_800CAD98 ran: the driver is initialised */
    /* 0x10010 */ u8 loaded : 1;                   /* the driver has read its pack headers; fn_800CAC84 queued the first loads. Sounds can be played */
    /* 0x10010 */ u8 ready : 1;                    /* group 0 (the common bank 0xBC) finished loading: fn_800CAC84 returns 1 from now on */
    /* 0x10010 */ u8 paused : 1;                   /* fn_800CA43C paused the driver */
    /* 0x10011 */ u8 pad_10011;
    /* 0x10012 */ u8 pad_10012[6]; /* the object is 8-aligned: the linker leaves these six bytes, fn_800CAE14 does not clear them */
} SndIfState;                      /* size 0x10018 */

/* fn_800CAE14 clears this many bytes (everything up to pad_10012). */
#define SND_STATE_CLEAR_SIZE 0x10012 /* x64-safe: SndIfState up to here is pointer-free */

extern SndIfState lbl_801C1060;

/* 0x800CA3C4: un-pauses the sound driver (fn_800DAF34) if it was paused here; returns 0 if the driver is not running. */
int fn_800CA3C4(void);

/* 0x800CA43C: pauses the sound driver (fn_800DAFB0) unless it already is paused; returns 0 if the driver is not running. */
int fn_800CA43C(void);

/* 0x800CA4B4 / 0x800CA4F4: get and set the volume at +0x325B8 of the driver (0 to 0x7F); the setter returns 0 when the driver is down. */
int fn_800CA4B4(void);
int fn_800CA4F4(int volume);
/* 0x800CA574 / 0x800CA5B4: get and set the volume at +0x325B4 of the driver (the options menu's second volume bar). */
int fn_800CA574(void);
int fn_800CA5B4(int volume);
/* 0x800CA634 / 0x800CA674: get and set the output mode (1 stereo, 0 mono). */
int fn_800CA634(void);
int fn_800CA674(int stereo);

/* 0x800CA6C4: fade a sound started by an 0x8nbb / 0x9nbb id to `volume` over `time`, `flags` 0x8000 stops it at the end (fn_800E0A5C). */
int fn_800CA6C4(int id, int time, int volume, int flags);

/* 0x800CA764: 1 when sound `id` is finished (or the driver is not ready), else 0. */
/* 0x800CA714: plays sound or music id (dispatched by id & 0xF000, see sound_if.c); 1 if queued, 0 if the driver isn't ready. */
int fn_800CA714(int id);
int fn_800CA764(int id);

/* 0x800CA7BC: play sound `sound` (only its low byte counts) of the bank held by `group` (fn_800E0F68); 0 when the group is not loaded. */
int fn_800CA7BC(int group, int sound);

/* 0x800CA814: is the group loaded (the driver is ready and group < 8)? */
int fn_800CA814(int group);

/* 0x800CA88C: the 0x100 byte cue slot for (kind, index), NULL when the driver is not ready or the index is out of range. */
SndCue* fn_800CA88C(int kind, int index);

/* 0x800CA944: queue the load of a cue file (or the whole table, kind SND_KIND_ALL) through the DVD loader; returns 1 when queued. */
int fn_800CA944(int kind, int index, int unused);

/* 0x800CAAFC: start loading sound bank `bank` into group `group` (fn_800E00AC). */
int fn_800CAAFC(int group, int bank);

/* 0x800CAB1C: assign bank `bank` (0 to 0xFFFE) to group `group` (0 to 7); `force` reloads a bank that is already assigned. */
int fn_800CAB1C(int group, int bank, int force);

/* 0x800CABE8: is the interface layer initialised? */
int fn_800CABE8(void);

/* 0x800CAC0C: shut the driver down and clear the state flags. */
void fn_800CAC0C(void);

/* 0x800CAC84: per-frame poll: once the driver has read its headers it queues the first bank and the cue files; returns 1 when everything is ready. */
int fn_800CAC84(void);

/* 0x800CAD98: initialise the driver (fn_800E2790) unless it already runs. */
void fn_800CAD98(void);

/* 0x800CAE14: reset the cue tables and the group banks (boot-time, before fn_800CAD98). */
void fn_800CAE14(void);

#endif /* GAME_SOUND_IF_H */

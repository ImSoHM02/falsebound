/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * The game's interface to the Konami sound driver (src/game/sound_if.c,
 * 0x800CA3C4-0x800CAF74). Every function is a thin wrapper that checks the
 * state flags below, clamps its arguments and forwards to a driver entry point
 * (include/sound/driver.h). The unit also owns the "animation cue" tables. Each
 * is one 0x100 byte slot per monster, item or misc object that says which sound
 * to play at which animation. They are loaded from sd_intr/m%03d.bin and friends,
 * or from the archive sd_intr/SECTL.MRG when the loader mode is nonzero.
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

/* UI sounds: sound ids 0x9000-0x9020 of group 0's bank, played with snd_play. Names from where the game uses them;
 * SE_UI_nn where the use does not say what the sound is. */
#define SE_SET 0x9000          /* set a value (title screen, debug menu) */
#define SE_CANCEL 0x9001       /* B, back out of a menu */
#define SE_DECIDE 0x9002       /* A, confirm */
#define SE_PAGE 0x9003         /* switch page or side */
#define SE_SCROLL 0x9004       /* scroll a list by a page of rows, slide a panel */
#define SE_DONE 0x9005         /* an action finished (save written) */
#define SE_CURSOR 0x9006       /* cursor move */
#define SE_REWARD 0x9007       /* level-up, base prize paid out */
#define SE_UI_08 0x9008        /* map base event kind 1 */
#define SE_BATTLE_START 0x9009 /* battle intro, map engage */
#define SE_ERROR 0x900A        /* refused input */
#define SE_UI_0B 0x900B
#define SE_UI_0D 0x900D
#define SE_UI_0E 0x900E
#define SE_UI_0F 0x900F
#define SE_FUSE 0x9010         /* card menu: fuse a monster */
#define SE_UI_1E 0x901E
#define SE_UI_1F 0x901F
#define SE_UI_20 0x9020
/* Voice clips of the common bank (Japanese speech), the map scene's button-code reward in Yugi's, Seto's and Joey's
   story; the speaker is not confirmed. */
#define SE_VOICE_33 0x9021
#define SE_VOICE_43 0x902B
#define SE_VOICE_58 0x903A

/* Sound event scripts (0x10nn, sd_event_scripts): music tracks streamed from str.pac and the fades and ramps of the
   music voices. A "track" is a stereo pair on stream voices 4-5, the map themes run voices 0-3. */
#define BGM_STOP_ALL 0x1000       /* every stream fades out over 0.5 s and stops */
#define BGM_TITLE 0x1001          /* title jingle */
#define BGM_MENU 0x1003           /* track of the hub and of the card menu entered from the title */
#define BGM_MAP_PAUSE 0x1009      /* map voices fade out over 1 s and pause (a battle starts) */
#define BGM_MAP_TO_DAY 0x100C     /* map theme cross-fades to its day pair (6:15) */
#define BGM_MAP_TO_NIGHT 0x100D   /* map theme cross-fades to its night pair (18:45) */
#define BGM_BATTLE_YUGI_A 0x1016  /* battle themes by story; _B when the enemy is its army's slot 0 */
#define BGM_BATTLE_YUGI_B 0x1019
#define BGM_BATTLE_SETO_A 0x1020
#define BGM_BATTLE_SETO_B 0x1022
#define BGM_BATTLE_JOEY_A 0x1029
#define BGM_BATTLE_JOEY_B 0x102B
#define BGM_BATTLE_NO_MARSHAL 0x1018 /* enemy unit without a marshal */
#define BGM_BATTLE_BOSS_1 0x1031  /* boss marshals' themes */
#define BGM_BATTLE_BOSS_2 0x1032
#define BGM_BATTLE_BOSS_3 0x1033
#define BGM_BATTLE_CHALLENGE 0x103F /* challenge mode below level 5 */
#define BGM_FADE_TRACK 0x1036     /* track voices fade out over 2 s and stop */
#define BGM_FADE_MAP 0x1037       /* map voices fade out over 2 s and stop */
#define BGM_FADE_TRACK_4S 0x1039  /* track voices fade out over 4 s and stop (battle over) */
#define BGM_MAP_RESUME_10S 0x103A /* map voices resume and ramp back to full over 10 s */
#define BGM_TITLE_INTRO 0x103D    /* title track restarted with the opening movie */
#define BGM_FADE_TRACK_ATTRACT 0x103E /* the same fade as BGM_FADE_TRACK, before the attract mode */
#define BGM_MAP_RESUME_14S 0x1041 /* map voices resume and ramp back to full over 14 s */

/* Music layers of group 7 (bank 0), volume B: the battle result and mission jingles, two layers each. */
#define BGM_RESULT_A 0x8700       /* battle decided by score or with no monster left */
#define BGM_RESULT_B 0x8701
#define BGM_LOSS_A 0x8702         /* side 0 wiped out */
#define BGM_LOSS_B 0x8703
#define BGM_WIN_A 0x8704          /* side 0 wiped the enemy out; a won mission, a cleared challenge */
#define BGM_WIN_B 0x8705

/* Groups and banks: group 0 holds the common bank, group 7 the music layers (bank 0). */
#define SND_GROUP_COMMON 0
#define SND_GROUP_MUSIC 7
#define SND_BANK_COMMON 0xBC
#define SND_BANK_MUSIC 0

/* Kinds accepted by snd_get_cues and snd_load_cues. */
#define SND_KIND_MONSTER 0
#define SND_KIND_ITEM 1
#define SND_KIND_ETC 2
/* snd_load_cues only: read the whole archive sd_intr/SECTL.MRG (0xF800 bytes = the 0xF8 monster and item slots; the 8
   etc slots stay empty) in one request. */
#define SND_KIND_ALL 3

/*
 * One cue, 4 bytes. A slot is read until the first cue whose type is 0xF (the
 * value snd_reset_state fills every cue with; the files overwrite it). The battle
 * and map code (battle_skill_cues, battle_mon_cues, evt_run_cues) walk a slot.
 * For each cue whose animation matches the one that just started, they call
 * snd_play_in_group with the cue's sound (its low byte indexes the monster's bank).
 */
typedef struct SndCue {
    /* 0x0 */ u16 type : 4;  /* trigger the cue belongs to (matched against battle_mon_cues's first argument; monster
                                slots use 1 and 3, item slots 0 and 3), 0xF = unused */
    /* 0x0 */ u16 mode : 2;  /* SND_CUE_MODE_*: 1 / 2 restrict the cue by arena; 0 and 3 always fire */
    /* 0x0 */ u16 anim : 10; /* animation (motion) id */
    /* 0x2 */ u16 sound;     /* 0x9000 | index of the sound in the actor's bank (the files hold 0x9000 to 0x9004);
                                argument of snd_play_in_group */
} SndCue;                    /* size 4 */
#define SND_CUE_END 0xF              /* SndCue.type after the last cue of a slot */
#define SND_CUE_MODE_NOT_SHORE 1     /* battle_mon_cues: plays in every arena but ARENA_SEA_SHORE */
#define SND_CUE_MODE_SHORE 2         /* plays only in ARENA_SEA_SHORE */

/* State of the interface layer, one instance at 0x801C1060 (.bss, 0x10018 bytes with the alignment padding). */
typedef struct SndIfState {
    /* 0x00000 */ SndCue cues[SND_SLOT_COUNT][SND_CUES_PER_SLOT];
    /* 0x10000 */ u16 group_bank[SND_GROUP_COUNT]; /* bank held by each group, 0xFFFF = none */
    /* 0x10010 */ u8 active : 1;                   /* snd_init ran: the driver is initialised */
    /* 0x10010 */ u8 loaded : 1;                   /* the driver has read its pack headers; snd_poll queued the first
                                                      loads. Sounds can be played */
    /* 0x10010 */ u8 ready : 1;                    /* group 0 (the common bank 0xBC) finished loading: snd_poll returns
                                                      1 from now on */
    /* 0x10010 */ u8 paused : 1;                   /* snd_pause paused the driver */
    /* 0x10011 */ u8 pad_10011;
    /* 0x10012 */ u8 pad_10012[6]; /* the object is 8-aligned: the linker leaves these six bytes, snd_reset_state does
                                      not clear them */
} SndIfState;                      /* size 0x10018 */

/* snd_reset_state clears this many bytes (everything up to pad_10012). */
#define SND_STATE_CLEAR_SIZE 0x10012 /* x64-safe: SndIfState up to here is pointer-free */

extern SndIfState snd_if;

/* 0x800CA3C4: un-pauses the sound driver (sd_resume_all) if it was paused here; returns 0 if the driver is not
   running. */
int snd_resume(void);

/* 0x800CA43C: pauses the sound driver (sd_pause_all) unless it already is paused; returns 0 if the driver is not
   running. */
int snd_pause(void);

/* 0x800CA4B4 / 0x800CA4F4: get and set the volume at +0x325B8 of the driver (0 to 0x7F); the setter returns 0 when the
   driver is down. */
int snd_get_vol_a(void);
int snd_set_vol_a(int volume);
/* 0x800CA574 / 0x800CA5B4: get and set the volume at +0x325B4 of the driver (the options menu's second volume bar). */
int snd_get_vol_b(void);
int snd_set_vol_b(int volume);
/* 0x800CA634 / 0x800CA674: get and set the output mode (1 stereo, 0 mono). */
int snd_get_stereo(void);
int snd_set_stereo(int stereo);

/* 0x800CA6C4: fade a sound started by an 0x8nbb / 0x9nbb id to `volume` over `time`, `flags` 0x8000 stops it at the end
   (sd_sound_fade). */
int snd_fade(int id, int time, int volume, int flags);
#define SND_FADE_STOP 0x8000 /* snd_fade flags: stop the sound when the fade ends */

/* 0x800CA764: 1 when sound `id` is finished (or the driver is not ready), else 0. */
/* 0x800CA714: plays sound or music id (dispatched by id & 0xF000, see sound_if.c); 1 if queued, 0 if the driver isn't
   ready. */
int snd_play(int id);
int snd_is_done(int id);

/* 0x800CA7BC: play sound `sound` (only its low byte counts) of the bank held by `group` (sd_play_a); 0 when the group
   is not loaded. */
int snd_play_in_group(int group, int sound);

/* 0x800CA814: is the group loaded (the driver is ready and group < 8)? */
int snd_group_loaded(int group);

/* 0x800CA88C: the 0x100 byte cue slot for (kind, index), NULL when the driver is not ready or the index is out of
   range. */
SndCue* snd_get_cues(int kind, int index);

/* 0x800CA944: queue the load of a cue file (or the whole table, kind SND_KIND_ALL) through the DVD loader; returns 1
   when queued. */
int snd_load_cues(int kind, int index, int unused);

/* 0x800CAAFC: start loading sound bank `bank` into group `group` (sd_group_load_bank). */
int snd_load_bank(int group, int bank);

/* 0x800CAB1C: assign bank `bank` (0 to 0xFFFE) to group `group` (0 to 7); `force` reloads a bank that is already
   assigned. */
int snd_set_group_bank(int group, int bank, int force);

/* 0x800CABE8: is the interface layer initialised? */
int snd_is_active(void);

/* 0x800CAC0C: shut the driver down and clear the state flags. */
void snd_shutdown(void);

/* 0x800CAC84: per-frame poll: once the driver has read its headers it queues the first bank and the cue files; returns
   1 when everything is ready. */
int snd_poll(void);

/* 0x800CAD98: initialise the driver (sd_init) unless it already runs. */
void snd_init(void);

/* 0x800CAE14: reset the cue tables and the group banks (boot-time, before snd_init). */
void snd_reset_state(void);

#endif /* GAME_SOUND_IF_H */

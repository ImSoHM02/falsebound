/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Mission hub scene (SCENE_HUB = 5, src/game/hub.c,
 * 0x8002D674-0x800301B0). The hub is the story map shown between two
 * missions. It has:
 *  - a full-screen picture with up to 20 location icons that the story
 *    script switches on and off;
 *  - a script interpreter that runs the mission's story script (dialogue
 *    windows, movies, fades, army changes);
 *  - a menu (A: card menu, Y: sound options, Z: save, START: begin the
 *    mission) and the sound options window.
 * After the last mission of a story it runs the memory card save screen and
 * the ending movie and returns to the title.
 * The scene's state is one 0x2B8 byte block at 0x80195DC8 made of five
 * objects (see the .bss in the source). They are HubScene, the script context
 * HubScript (also used by the map scene through hub_get_script), two menu
 * panels with a selector, and a 0x14 byte array that this unit never touches.
 */
#ifndef GAME_HUB_H
#define GAME_HUB_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <game/card.h>
#include <game/dvd_file.h>
#include <game/gxstate.h>
#include <game/hud_types.h>

/* Bits of HubScene.flags (tested with TestBit). */
#define HUBFLAG_START_MISSION 0x00000001 /* bit 0: push the map scene for the selected mission */
#define HUBFLAG_OPEN_CARDS 0x00000400    /* bit 10: push the card menu (scene 1) */
#define HUBFLAG_TO_TITLE 0x00000800      /* bit 11: replace with the title scene (scene 8) */
#define HUBFLAG_SAVE_A 0x00040000        /* bit 18: start the memory card save screen, mode 0 */
#define HUBFLAG_SAVE_B 0x00080000        /* bit 19: start the memory card save screen, mode 1 */
/* bit 31: set with HUBFLAG_SAVE_B after the last mission: when the save screen is done, play the ending movie (mode
   9) */
#define HUBFLAG_ENDING 0x80000000
#define HUBBIT_START_MISSION 0
#define HUBBIT_OPEN_CARDS 10
#define HUBBIT_TO_TITLE 11
#define HUBBIT_SAVE_A 18
#define HUBBIT_SAVE_B 19
#define HUBBIT_ENDING 31

/* HubScene.mode. */
#define HUB_MODE_MENU 0       /* the menu, or the story script runs */
#define HUB_MODE_SAVE 1       /* memory card save screen */
#define HUB_MODE_OPTIONS 2    /* options window */
#define HUB_MODE_INTRO 4      /* mission intro text */
#define HUB_MODE_MOVIE 7      /* a cut-scene, then the title (no setter in the game) */
#define HUB_MODE_ENDING 9     /* the ending movie */

/* Window flag bits (HubScene.info_flags and HubScene.opt_flags): active, fade in, fade out. */
#define HUBWIN_ACTIVE 0x00000001
#define HUBWIN_OPENING 0x00004000 /* bit 14: alpha counts up to 0x80, then the bit clears */
#define HUBWIN_CLOSING 0x00008000 /* bit 15: alpha counts down to 0, then bit 0 clears */
#define HUBWIN_OPEN_SOUND 0x00000002 /* bit 1: options window opened, snapshot the settings */
#define HUBWIN_CANCEL_SOUND 0x00000004 /* bit 2: options window cancelled, restore the settings */
#define HUBWIN_BIT_ACTIVE 0
#define HUBWIN_BIT_OPEN_SOUND 1
#define HUBWIN_BIT_CANCEL_SOUND 2
#define HUBWIN_BIT_OPENING 14
#define HUBWIN_BIT_CLOSING 15

/* Bits of HubFade.flags (also MapScene.fade_flags). */
#define FADE_ACTIVE 0x00000001 /* bit 0: the overlay is drawn */
#define FADE_IN     0x00004000 /* bit 14: alpha counts down to 0, then bits 14 and 0 clear */
#define FADE_OUT    0x00008000 /* bit 15: alpha counts up to 0x80, then bit 15 clears */
#define FADE_BIT_ACTIVE 0
#define FADE_BIT_IN 14
#define FADE_BIT_OUT 15

/* Full-screen fade overlay drawn by hud_draw_fade. */
typedef struct HubFade {
    /* 0x00 */ u32 flags; /* FADE_* */
    /* 0x04 */ u32 draw_count; /* the record header's draw counter (cleared with the flags); never counted up */
    /* 0x08 */ u8 rgb[3]; /* colour */
    /* 0x0B */ u8 alpha;  /* current alpha 0..0x80 */
    /* 0x0C */ u8 step;   /* alpha change per frame */
    /* 0x0D */ u8 pad[3];
} HubFade;                /* size 0x10 */

/* Gradient bar of the sound options window: four coloured vertices (the volume gauge). */
typedef struct HubBar {
    /* 0x00 */ u32 flags; /* 0x180000 */
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ u8 blend;
    /* 0x09 */ u8 c[4][4]; /* vertex colours RGBA, packed from +9 */
    /* 0x19 */ u8 pad19[3];
    /* 0x1C */ struct {
        f32 x, y, z;
    } v[4];
} HubBar; /* size 0x4C */

/*
 * Menu panel with up to six rows (an icon, a message and its glyph count),
 * drawn by hud_panel_draw, built by hud_panel_init / hud_panel_set_row. The hub keeps two
 * and flips between them (HubScene hub_panel_cur) so the old one can slide out.
 */
typedef struct HudPanel {
    /* 0x00 */ u32 flags; /* bit 0 draw, bits 20..24 row i fully slid in, bit 31 restart the slide */
    /* 0x04 */ u32 draw_count; /* the record header's draw counter (cleared with the flags); never counted up */
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u8 rgb[3];
    /* 0x1B */ u8 alpha;
    /* 0x1C */ s32 icon[6];
    /* 0x34 */ s32 len[6]; /* glyph count of msg[i], 0 = row unused */
    /* 0x4C */ u16 msg[6];
} HudPanel; /* size 0x58 */
GAME_STATIC_ASSERT(assert_sizeof_HudPanel, sizeof(HudPanel) == 0x58);
/* Bits of HudPanel.flags. */
#define HUD_PANEL_SHOWN 1
#define HUD_PANEL_BIT_SHOWN 0
#define HUD_PANEL_BIT_ROW 20                          /* bit of row 0 */
#define HUD_PANEL_ROW_LIT(i) (1 << ((i) + HUD_PANEL_BIT_ROW)) /* the row stays at full alpha (the old panel hides it) */
#define HUD_PANEL_SWAP 0x80000000                     /* refill the hidden panel and swap the two */
#define HUD_PANEL_BIT_SWAP 31

/* One command of a script (ScriptCmd of map_types.h) seen as the hub interpreter reads it. */
typedef struct HubCmd {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 op;
    /* 0x02 */ union {
        u16 w[7];
        u8 b[14];
    } arg;
} HubCmd; /* size 0x10 */

/* Script mode (HubScript.mode): set by the block markers while it is below 4 in the map (handbook 3.3 "How a script
   runs"). */
#define SCRIPT_MODE_START 0     /* the hub's first entry for a mission, from command 0 */
#define SCRIPT_MODE_HUB 2       /* the hub intro; later hub entries resume here */
#define SCRIPT_MODE_SETUP 3     /* the map set-up part */
#define SCRIPT_MODE_LOOP 4      /* the map's main loop; the blocks it calls carry 5 and up */

/* Script opcodes (ScriptCmd.op of a kind-0 command; handbook 3.3 command reference). 0-11 and 66 up are not handled. */
#define SCRIPT_OP_CUTSCENE 12           /* run an event script and wait for its end */
#define SCRIPT_OP_FADE_BLACK 13         /* fade out to black or back in */
#define SCRIPT_OP_FADE_WHITE 14         /* the same with white */
#define SCRIPT_OP_NOP_15 15             /* no-op */
#define SCRIPT_OP_NOP_16 16             /* no-op */
#define SCRIPT_OP_NOP_17 17             /* no-op */
#define SCRIPT_OP_FLAG_RANDOM 18        /* flag = random 0..max */
#define SCRIPT_OP_CLOCK_BACK 19         /* set the clock back (the time limit grows) */
#define SCRIPT_OP_DAMAGE_SLOT 20        /* an army slot's monsters lose a percentage of max HP */
#define SCRIPT_OP_DAMAGE_BASE 21        /* the same for every unit in a base */
#define SCRIPT_OP_DIALOGUE 22           /* a dialogue window; waits for A */
#define SCRIPT_OP_CAMERA_BASE 23        /* move the camera to a base */
#define SCRIPT_OP_CAMERA_POINT 24       /* move the camera to a point */
#define SCRIPT_OP_WAIT 25               /* wait frames, or for loading to finish */
#define SCRIPT_OP_BRIEFING 26           /* open the briefing window and wait */
#define SCRIPT_OP_GOTO 27               /* jump, no stack */
#define SCRIPT_OP_SET_FLAG 28           /* flag = value */
#define SCRIPT_OP_SET_FACILITIES 29     /* set a base's two facility slots */
#define SCRIPT_OP_RETURN 30             /* return from a call */
#define SCRIPT_OP_RETURN_ALL 31         /* return to the first call site */
#define SCRIPT_OP_ENGAGE_MARSHAL 32     /* battle: a marshal's unit against an enemy unit */
#define SCRIPT_OP_ENGAGE_POINT 33       /* battle: a player unit near a point against an enemy unit */
#define SCRIPT_OP_ENGAGE_BASE 34        /* battle: a base's garrison against an enemy unit */
#define SCRIPT_OP_GIVE 35               /* give a monster, a skill card or a start unit */
#define SCRIPT_OP_REMOVE 36             /* take away a marshal or a monster */
#define SCRIPT_OP_ICON_SHOW 37          /* show a hub location icon */
#define SCRIPT_OP_ICON_HIDE 38          /* hide a hub location icon */
#define SCRIPT_OP_END_MISSION 39        /* mission lost or won */
#define SCRIPT_OP_SCENE 40              /* script scene on/off */
#define SCRIPT_OP_ENEMY_SQUAD 41        /* build an enemy unit (two records) */
#define SCRIPT_OP_PLAYER_UNIT 42        /* build a player unit from a formation */
#define SCRIPT_OP_LOAD_PICTURE 43       /* load a marshal portrait or a card picture */
#define SCRIPT_OP_UNIT_ON 44            /* switch a unit on */
#define SCRIPT_OP_UNIT_PLACE 45         /* place a unit in a base or on the map */
#define SCRIPT_OP_UNIT_REMOVE 46        /* remove a unit */
#define SCRIPT_OP_ENEMY_AI 47           /* set an enemy unit's AI */
/* Conditions: each calls its "taken" or "not taken" target (0 falls through, 0xFFFF returns). */
#define SCRIPT_COND_MIDNIGHT 48         /* the clock is at 00:00:00 */
#define SCRIPT_COND_TIME_UP 49          /* the clock is at the time limit */
#define SCRIPT_COND_BASE_OWNER 50       /* a base is owned by a side */
#define SCRIPT_COND_ENGAGE_AT_BASE 51   /* an engagement at a base runs */
#define SCRIPT_COND_FLAG_EQ 52          /* flag equals value */
#define SCRIPT_COND_ENGAGE_UNITS 53     /* an engagement of a marshal and an enemy unit runs */
#define SCRIPT_COND_UNIT_NEAR 54        /* a side's unit is near a point */
#define SCRIPT_COND_UNIT_IN_BASE 55     /* a unit is in the garrison of a side's base */
#define SCRIPT_COND_BASE_COUNT 56       /* a side owns this many bases */
#define SCRIPT_COND_CLOCK 57            /* the clock is at day, hour, minute */
#define SCRIPT_COND_MARSHAL_UNLOCKED 58 /* a player marshal slot is unlocked */
#define SCRIPT_COND_MONSTER_OWNED 59    /* the player owns a monster */
#define SCRIPT_COND_UNIT_DEFEATED 60    /* a unit is defeated */
#define SCRIPT_COND_UNIT_HAS_MONSTER 61 /* a marshal's unit holds a monster */
#define SCRIPT_COND_CANNON_FIRED 62     /* an enemy cannon fired since the last test */
#define SCRIPT_COND_STORY_CLEARED 63    /* a story is cleared (targets reversed) */
/* Commands again. */
#define SCRIPT_OP_SOUND 64              /* play a sound */
#define SCRIPT_OP_COPY_HP 65            /* copy a unit's HP to another */

/* Script interpreter context (MapScriptCtx of map_types.h): the same object is used by the map scene. */
typedef struct HubScript {
    /* 0x00 */ u32 wait;       /* frames left for the wait opcode */
    /* 0x04 */ s32 mode;       /* SCRIPT_MODE_*: 2 while a story event runs */
    /* 0x08 */ u32 pc;         /* index of the current command */
    /* 0x0C */ s32 sp;         /* depth of the return stack */
    /* 0x10 */ HubCmd* cmd;    /* current command */
    /* 0x14 */ u16 stack[4];   /* return stack, command offsets */
    /* 0x1C */ u8 flag[16];
    /* 0x2C */ s32 entry_a;    /* command index of the first entry point of the script header */
    /* 0x30 */ s32 entry_b;
    /* 0x34 */ u8 pad34[8];
} HubScript;                   /* size 0x3C */
GAME_STATIC_ASSERT(assert_sizeof_HubScript, sizeof(HubScript) == 0x3C);
GAME_STATIC_ASSERT(assert_HubScript_cmd, GAME_OFFSETOF(HubScript, cmd) == 0x10);
GAME_STATIC_ASSERT(assert_HubScript_flag, GAME_OFFSETOF(HubScript, flag) == 0x1C);

/* The mission hub scene state, 0x80195DC8 (first object of the unit's .bss). */
typedef struct HubScene {
    /* 0x000 */ u32 flags;      /* HUBFLAG_* */
    /* 0x004 */ u32 unk4;
    /* 0x008 */ u32 timer;      /* 30 Hz frames since the scene started: the intro text fades in for 60, out until 90
                                   (replay) or 120 */
    /* 0x00C */ u32 unkC;
    /* 0x010 */ s32 mode;       /* HUB_MODE_* */
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 story;      /* GameData.story 0..2 */
    /* 0x01C */ s32 mission;    /* GameData.mission */
    /* 0x020 */ u16 stage;      /* stage number of the current mission (mission_get_stage) */
    /* 0x022 */ u8 ui_alpha;    /* fade level of the screen frame and labels */
    /* 0x023 */ u8 text_alpha;  /* fade level of the intro text */
    /* 0x024 */ HubFade fade;
    /* 0x034 */ Sprite2D bg;    /* background picture */
    /* 0x070 */ u8 pad70[4];
    /* 0x074 */ s32 unk74;
    /* 0x078 */ s32 unk78;
    /* 0x07C */ u32 icon_mask;  /* which of the 20 location icons are shown (script opcodes 37 and 38) */
    /* 0x080 */ u8 blink;       /* alpha of the location icons, pulses with the frame counter */
    /* 0x081 */ u8 pad81[3];
    /* 0x084 */ Sprite2D icon;  /* the sprite drawn once for every shown location icon */
    /* 0x0C0 */ u8 padC0[4];
    /* 0x0C4 */ u32 info_flags; /* info window (message 0x583) */
    /* 0x0C8 */ u32 info_draw_count; /* the record header's draw counter (cleared with the flags); never counted up */
    /* 0x0CC */ s32 info_x;
    /* 0x0D0 */ s32 info_y;
    /* 0x0D4 */ s32 info_w;
    /* 0x0D8 */ s32 info_h;
    /* 0x0DC */ u8 padDC;
    /* 0x0DD */ u8 info_alpha;
    /* 0x0DE */ u16 info_msg;
    /* 0x0E0 */ u32 opt_flags;  /* sound options window, HUBWIN_* */
    /* 0x0E4 */ u32 opt_draw_count; /* the record header's draw counter (cleared with the flags); never counted up */
    /* 0x0E8 */ s32 opt_x;
    /* 0x0EC */ s32 opt_y;
    /* 0x0F0 */ s32 opt_w;
    /* 0x0F4 */ s32 opt_h;
    /* 0x0F8 */ s32 saved_se_vol;
    /* 0x0FC */ s32 saved_bgm_vol;
    /* 0x100 */ s32 saved_stereo;
    /* 0x104 */ u8 opt_row;     /* selected row 0..3: stereo/mono, BGM volume, SE volume, subtitles */
    /* 0x105 */ u8 opt_stereo;  /* 1 - GameData stereo setting */
    /* 0x106 */ u8 opt_alpha;
    /* 0x107 */ u8 opt_swap_off;
    /* 0x108 */ u8 saved_swap_off;
    /* 0x109 */ u8 pad109[3];
    /* 0x10C */ HubBar bar[2];  /* the two volume bars */
    /* 0x1A4 */ u32 flags2;
    /* 0x1A8 */ u8 pad1A8[0xC];
} HubScene;                     /* size 0x1B4 */
GAME_STATIC_ASSERT(assert_sizeof_HubScene, sizeof(HubScene) == 0x1B4);
GAME_STATIC_ASSERT(assert_HubScene_bg, GAME_OFFSETOF(HubScene, bg) == 0x34);
GAME_STATIC_ASSERT(assert_HubScene_icon, GAME_OFFSETOF(HubScene, icon) == 0x84);
GAME_STATIC_ASSERT(assert_HubScene_info_flags, GAME_OFFSETOF(HubScene, info_flags) == 0xC4);
GAME_STATIC_ASSERT(assert_HubScene_opt_flags, GAME_OFFSETOF(HubScene, opt_flags) == 0xE0);
GAME_STATIC_ASSERT(assert_HubScene_opt_row, GAME_OFFSETOF(HubScene, opt_row) == 0x104);
GAME_STATIC_ASSERT(assert_HubScene_bar, GAME_OFFSETOF(HubScene, bar) == 0x10C);
GAME_STATIC_ASSERT(assert_HubScene_flags2, GAME_OFFSETOF(HubScene, flags2) == 0x1A4);

/* The 20 location icons of the hub picture (the .data table at 0x80182330). */
typedef struct HubIcon {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
    /* 0x04 */ u8 image; /* image index in group 0, category 2 */
    /* 0x05 */ u8 pad;
} HubIcon;               /* size 6 */
#define HUB_ICON_COUNT 20

extern HubScene g_hub;
extern HubScript g_hub_script;

/* Prototypes of this unit. */
void hub_draw_intro_text(void);  /* the intro text with a drop shadow */
void hub_draw_options(void);  /* sound options window */
void hub_init_options(void);  /* options window init */
void hub_update_menu(void);  /* pad input of the menu and the options window */
void hub_script_step(void);  /* script interpreter, one command */
void hub_on_script_loaded(DvdRequest* req, int ok); /* script file loaded callback */
HubScript* hub_get_script(void); /* script context accessor (used by the map scene) */
void hub_exit(void);  /* scene exit */
void hub_update(void);  /* scene update */
void hub_draw_hud(void);  /* scene HUD pass */
void hub_draw_3d(void);  /* scene 3D pass, empty */
void hub_enter(s32 arg);  /* scene enter */

#endif /* GAME_HUB_H */

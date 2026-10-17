/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Top level game state: scene state machine, frame timing and the main loop.
 */
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include <dolphin/types.h>
#include <game/card.h> /* GAME_STATIC_ASSERT, GAME_OFFSETOF */

/*
 * Scenes. The scene id is a signed byte stored in GameSysState. Each scene has
 * an enter function (called by the scene switcher fn_8009D180), an update
 * function (fn_8009C268), two draw functions (3D pass fn_8009C72C, 2D/HUD pass
 * fn_8009C598) and an exit function (fn_8009C148). Ids without an entry in
 * the dispatch switches (4, 7, 9, 11..15) are unused by the dispatchers; 7 is
 * only a debug-menu variable slot (see GameSysState.debug_var).
 */
typedef enum GameScene {
    SCENE_NONE = -3,        /* initial value, no scene active */
    SCENE_TRANSITION = -2,  /* fade/loading hand-over, update is fn_8009E4CC */
    SCENE_DEBUG_MENU = -1,  /* editable table of GameSysState.debug_var[], same update as -2 */
    SCENE_BATTLE_DEBUG = 0, /* arena battle started from the debug menu (enter fn_800C1D08, flags 0x11) */
    SCENE_CARD_MENU_A = 1,  /* monster/card list menu, entered from the mission hub */
    SCENE_CARD_MENU_B = 2,  /* same update (fn_800C8664) as 1, entered from the title menu */
    SCENE_BATTLE = 3,       /* real-time arena battle, pushed by the map scene (801BF7E0 state) */
    SCENE_HUB = 5,          /* mission/stage select hub (state at 0x80195DC8) */
    SCENE_MAP = 6,          /* real-time map ("RTS layer"): marshals, units, game clock */
    SCENE_TITLE = 8,        /* title / main menu (first scene after boot) */
    SCENE_MOVIE = 10        /* THP movie player */
} GameScene;

/* Depth of the scene stack (push/pop scenes). */
#define SCENE_STACK_MAX 8

/* What the pending transition in GameSysState.next_op does. */
typedef enum SceneOp {
    SCENE_OP_POP = -1,
    SCENE_OP_REPLACE = 0,
    SCENE_OP_PUSH = 1
} SceneOp;

/* Bits of GameSysState.flags (+0xC5). */
#define SYSFLAG_FADE_COLOR_BIT0 0x01 /* set by the scene switcher from fn_800ACD48(2, 0) */
#define SYSFLAG_FADE_ENABLED 0x02    /* fade in/out used for this transition (not for scenes 6/8) */
#define SYSFLAG_FATAL_ERROR 0x04     /* set on entering scene -1 */
#define SYSFLAG_PAUSED 0x08          /* game paused: main loop skips update and only draws the pause overlay */
#define SYSFLAG_DISC_ERROR 0x10      /* disc error screen / request to reopen the pause overlay */
#define SYSFLAG_STEP 0x20            /* single-step request (set at boot) */
#define SYSFLAG_LOCKSTEP 0x40        /* frame wait rounds to multiples of min_retraces */
#define SYSFLAG_UNK80 0x80           /* set at boot */

/*
 * Global system/scene state, one instance at 0x801BBC70 (.bss, 0xC8 bytes).
 * Cleared and initialised by fn_8009EEB4. Confidence: high for the scene
 * stack, frame timing, flags and frame counter; medium for the debug tables.
 *
 * Frame timing. The retail main loop (main @ 0x80005BA0) runs one iteration
 * per displayed frame. It samples VIGetRetraceCount() at the top and, after
 * presenting, waits (fn_8009E094) until at least min_retraces vertical
 * retraces have elapsed since that sample. min_retraces starts at 2, so
 * logic and rendering both run at 30 Hz (60/2). frame_retraces records how
 * many retraces the finished frame really took (never below min_retraces).
 * Game logic runs inside the same iteration, once per frame, directly before
 * rendering (see docs/game-structs.md, "Main loop").
 */
typedef struct GameSysState {
    /* 0x00 */ u32 vi_stamp;       /* written each retrace by the VI post-retrace callback fn_8009D970 */
    /* 0x04 */ u32 frame_count;    /* incremented once per main loop iteration (fn_8009D948) */
    /* 0x08 */ u32 debug_max[16];  /* exclusive upper bound of debug_var[i] (0 = entry unused) */
    /* 0x48 */ s32 debug_var[16];  /* debug menu values; [scene] doubles as the scene argument,
                                    * e.g. [SCENE_MAP] = map/stage number, [SCENE_HUB] = hub argument */
    /* 0x88 */ u8 debug_base[16];  /* number base used when editing debug_var[i] digit by digit */
    /* 0x98 */ u8 debug_digits[16];/* number of digits of debug_var[i] */
    /* 0xA8 */ s8 scene_stack[SCENE_STACK_MAX];     /* scene id per stack level */
    /* 0xB0 */ u8 scene_stack_arg[SCENE_STACK_MAX]; /* per level argument (return value / debug-menu page) */
    /* 0xB8 */ s8 prev_scene;      /* scene that was left by the last switch (read by fn_8009C110(-1)) */
    /* 0xB9 */ s8 cur_scene;       /* scene being updated this frame (fn_8009C110(0)); -2 while a switch is pending */
    /* 0xBA */ s8 next_scene;      /* target of the pending switch */
    /* 0xBB */ s8 next_op;         /* SceneOp of the pending switch */
    /* 0xBC */ u8 stack_depth;     /* index into scene_stack of the scene shown (fn_8009C110(1)) */
    /* 0xBD */ u8 debug_digit_sel; /* digit being edited in the debug menu */
    /* 0xBE */ u8 debug_row;       /* selected row of the debug menu page */
    /* 0xBF */ u8 min_retraces;    /* retraces per frame, default 2 (30 fps) */
    /* 0xC0 */ u8 frame_retraces;  /* retraces taken by the previous frame, >= min_retraces */
    /* 0xC1 */ u8 fade_state;      /* 0 idle, 2 fading out for a switch, 1 fading in */
    /* 0xC2 */ u8 debug_page;      /* debug menu page (selects 16 rows out of a 0x14 stride table) */
    /* 0xC3 */ u8 save_busy;       /* non-zero while the memory card screen (fn_800D3834) is active; blocks soft reset */
    /* 0xC4 */ u8 fade_level;      /* 0..0x80, stepped by 8 per frame */
    /*
     * 0xC5: one byte of flags (SYSFLAG_* are the masks). Accessed as bit fields
     * (extrwi/rlwimi), most significant bit first, so each flag is a separate
     * read-modify-write in the compiled code.
     */
    /* 0xC5 */ u8 flag_unk80 : 1;       /* SYSFLAG_UNK80 0x80: set at boot, copied into flag_lockstep at the end of every frame (main) */
               u8 flag_lockstep : 1;    /* SYSFLAG_LOCKSTEP 0x40 */
               u8 flag_step : 1;        /* SYSFLAG_STEP 0x20 */
               u8 flag_disc_error : 1;  /* SYSFLAG_DISC_ERROR 0x10 */
               u8 flag_paused : 1;      /* SYSFLAG_PAUSED 0x08 */
               u8 flag_fatal_error : 1; /* SYSFLAG_FATAL_ERROR 0x04 */
               u8 flag_fade_enabled : 1;/* SYSFLAG_FADE_ENABLED 0x02 */
               u8 flag_fade_color : 1;  /* SYSFLAG_FADE_COLOR_BIT0 0x01 */
    /* 0xC6 */ u8 started : 1;     /* the first scene has started; until then the first fade waits for frame_count >= 0x3C */
               u8 unk_C6 : 7;
    /* 0xC7 */ u8 unk_C7;
} GameSysState;                    /* size 0xC8 */
GAME_STATIC_ASSERT(assert_sizeof_GameSysState, sizeof(GameSysState) == 0xC8);
GAME_STATIC_ASSERT(assert_GameSysState_debug_var, GAME_OFFSETOF(GameSysState, debug_var) == 0x48);
GAME_STATIC_ASSERT(assert_GameSysState_scene_stack, GAME_OFFSETOF(GameSysState, scene_stack) == 0xA8);
GAME_STATIC_ASSERT(assert_GameSysState_min_retraces, GAME_OFFSETOF(GameSysState, min_retraces) == 0xBF);
GAME_STATIC_ASSERT(assert_GameSysState_fade_level, GAME_OFFSETOF(GameSysState, fade_level) == 0xC4);

/*
 * The system state (0x801BBC70). Still named lbl_801BBC70 in symbols.txt; g_sys is
 * the proposed name. Defined in game/unit_8009C110.c.
 */
extern GameSysState lbl_801BBC70;
#define g_sys lbl_801BBC70

/*
 * Pad query used throughout the game (game_pad_query). kind selects which
 * HSD_PadStatus word is tested against mask (HSD_PAD_* bits, plus the
 * game's analog-stick-as-digital bits above 0x10000, see docs).
 */
typedef enum PadQueryKind {
    PAD_Q_HELD = 0,    /* HSD_PadStatus.button  (+0x00) */
    PAD_Q_TRIGGER = 1, /* HSD_PadStatus.trigger (+0x08) */
    PAD_Q_REPEAT = 2,  /* HSD_PadStatus.repeat  (+0x0C) */
    PAD_Q_RELEASE = 3  /* HSD_PadStatus.release (+0x10) */
} PadQueryKind;

#endif /* GAME_GAME_H */

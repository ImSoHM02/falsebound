/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Functions of game/unit_8009C110.c (0x8009C110-0x8009F10C): the scene
 * switcher and its per-scene dispatchers, the system flag accessors, the debug
 * menu, the pause and disc error screens and the frame present/wait functions
 * that main() calls every frame. GameSysState (the state these functions read
 * and write, at 0x801BBC70, proposed name g_sys) is in game.h.
 *
 * Timing summary (see docs/game-structs.md section 2): one pass of main()'s
 * loop is one frame. fn_8009C268 is the logic tick, fn_8009C72C / fn_8009C6E0
 * draw the 3D layers, fn_8009C598 draws the HUD layer (and, through the map
 * scene's HUD handler, advances the map clock), fn_8009E094 waits for
 * GameSysState.min_retraces vertical retraces and fn_8009D924 records how many
 * actually passed (GameSysState.frame_retraces).
 */
#ifndef GAME_UNIT_8009C110_H
#define GAME_UNIT_8009C110_H

#include <dolphin/types.h>

/*
 * Scene on the stack: which > 0 the scene shown (scene_stack[stack_depth]),
 * which < 0 the scene that the last switch left (prev_scene), 0 the scene being
 * updated (cur_scene, SCENE_TRANSITION (-2) while a switch is pending). The
 * result is a sign-extended scene id (declared int: callers do not extend it).
 */
int fn_8009C110(int which);

/* Scene exit (releases the model slots of the second group, then the scene's own exit handler) and its exit sound. */
void fn_8009C148(int scene);
void fn_8009C208(int scene, int unused);

/* Scene dispatchers (switch on the current scene id). */
void fn_8009C268(void); /* update, one logic tick: fade state machine, then the scene's update handler, then the model slot update */
void fn_8009C598(void); /* 2D / HUD pass */
void fn_8009C6E0(void); /* second 3D pass (HUD camera) */
void fn_8009C72C(void); /* 3D pass (also draws the movie frame of scene 10 and a placeholder for empty stage slots) */

/* Stage set-up for the map scene (debug_var[SCENE_MAP]): loads the scenery models into slots 0x14.. and the units into slots 0..0xF. */
void fn_8009CB8C(int arg);

/* Scene switching. fn_8009D51C(scene, op) runs the exit of the old scene, the common reset (fn_8009D3B0) and the enter function of the new one. */
void fn_8009CFD0(int scene);
void fn_8009D048(int scene);
void fn_8009D180(int scene); /* scene enter handler dispatch */
void fn_8009D3B0(void);      /* common scene reset: camera, lights, every model slot back to its defaults */
void fn_8009D51C(int scene, int op);
void fn_8009D660(void);                 /* request: pop to the scene below (through SCENE_TRANSITION) */
void fn_8009D6D4(int scene, int arg);   /* request: push scene (argument stored one level up) */
void fn_8009D764(int scene, int arg);   /* request: replace the current scene (arg < 0: keep the level's argument) */

/* GameSysState.flags accessors: each tests or sets one SYSFLAG_* bit. */
int fn_8009D7F4(void);    /* SYSFLAG_PAUSED (0x08) */
void fn_8009D814(int on); /* sets SYSFLAG_PAUSED */
int fn_8009D834(void);    /* SYSFLAG_DISC_ERROR (0x10) */
void fn_8009D854(int on); /* sets SYSFLAG_DISC_ERROR */
int fn_8009D874(void);    /* SYSFLAG_STEP (0x20) */
void fn_8009D894(int on); /* sets SYSFLAG_STEP */
int fn_8009D8B4(void);    /* SYSFLAG_LOCKSTEP (0x40) */
void fn_8009D8D4(int on); /* sets SYSFLAG_LOCKSTEP */
int fn_8009D8F4(void);    /* SYSFLAG_UNK80 (0x80) */

/* Frame bookkeeping. */
s32 fn_8009D914(void);          /* GameSysState.frame_retraces */
int fn_8009D924(int elapsed);   /* GameSysState.frame_retraces = max(elapsed, min_retraces), returns it */
u32 fn_8009D948(void);          /* GameSysState.frame_count++, returns the new value */
u32 fn_8009D960(void);          /* GameSysState.frame_count */
void fn_8009D970(u32 retrace);  /* VI post-retrace callback: stores the retrace count, advances HSD_Rand and rand once per retrace */

/* Empty hooks (a single blr each): debug code that the retail build stripped. */
void fn_8009D99C(void);
void fn_8009D9A0(void);
void fn_8009D9A4(void);

/* Fade screen logo or loading text, drawn at the end of the HUD pass while a scene switch is fading (scene debug menu, fade state). */
void fn_8009D9A8(void);

/* Pause overlay and disc error screen (drawn instead of the scene while paused or the disc is not ready). */
void fn_8009DB5C(void);
void fn_8009DD88(int disc_status);

/*
 * 0x8009E018: maps the DVD drive state (dvd_drive_status) to a small code:
 * -1 = fine, 0 = fatal, 1 = busy, 2..6 = the different disc error screens
 * (4 = no disk ... see fn_8009DD88).
 */
int fn_8009E018(void);

/* 0x8009E094: waits (VIWaitForRetrace) until at least GameSysState.min_retraces retraces passed since start (and, with SYSFLAG_LOCKSTEP, a multiple of it); returns how many. */
u32 fn_8009E094(u32 start);

void fn_8009E100(void); /* end of frame: invalidates the HSD GX state, starts and finishes the XFB copy */
void fn_8009E130(void); /* end of frame: HSD_Init_803755A8 */
void fn_8009E150(void); /* begins a frame: render-to-texture pre-pass (fn_800A2C40) when allowed, then HSD_StartRender */

/* Debug option values (GameSysState.debug_var). */
int fn_8009E1A8(void);                 /* debug_var[12] != 0 (debug option: main draws an extra rectangle) */
void fn_8009E1C4(int level);           /* sets debug_var[11] when 0 <= level < debug_max[11] */
int fn_8009E1E8(void);                 /* debug_var[11]: debug overlay level 0..6, main draws a dark full-screen quad of alpha level * 8 + 0x30 */
int fn_8009E1F8(int index, int value); /* debug_var[index] = value (index 0..15), 0 when out of range */
int fn_8009E22C(int index);            /* debug_var[index], -1 when out of range */
int fn_8009E25C(void);                 /* GameSysState.save_busy */
int fn_8009E26C(void);                 /* draws the memory card screen when active (save_busy != 0); returns whether it did */

/* Debug menu (scene -1) and its memory card flow. */
int fn_8009E2AC(void);                 /* advances the card screen state machine; non-zero while it is active (0 inactive, 1 busy, 2..4 finished) */
void fn_8009E440(int mode);            /* starts a card screen mode (2 = load, 3 = save) */
void fn_8009E4CC(void);                /* scene -1/-2 update: debug menu input and the scene switch hand-over */
void fn_8009EC5C(int index, int size, char* buf); /* formats debug_var[index] in its base and digit count */
void fn_8009ED44(void);                /* scene -1 HUD pass: draws the debug menu */
void fn_8009EEB4(void);                /* initialises the system state and installs the VI retrace callback */

#endif /* GAME_UNIT_8009C110_H */

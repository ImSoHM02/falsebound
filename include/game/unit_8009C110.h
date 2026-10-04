/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Callees from game/unit_8009C110.c (0x8009C110-0x8009F10C): the scene state
 * machine, the system flag accessors and the frame wait. GameSysState (the
 * state these functions read and write, at 0x801BBC70) is in game.h.
 */
#ifndef GAME_UNIT_8009C110_H
#define GAME_UNIT_8009C110_H

#include <dolphin/types.h>

/* Scene dispatchers (switch on the current scene id). */
void fn_8009C268(void); /* update, one logic tick */
void fn_8009C598(void); /* 2D / HUD pass */
void fn_8009C6E0(void); /* second 3D pass (HUD camera) */
void fn_8009C72C(void); /* 3D pass */

/* GameSysState.flags accessors: each tests or sets one SYSFLAG_* bit. */
int fn_8009D7F4(void);    /* SYSFLAG_PAUSED (0x08) */
void fn_8009D814(int on); /* sets SYSFLAG_PAUSED */
int fn_8009D834(void);    /* SYSFLAG_DISC_ERROR (0x10) */
void fn_8009D854(int on); /* sets SYSFLAG_DISC_ERROR */
int fn_8009D874(void);    /* SYSFLAG_STEP (0x20) */
int fn_8009D8B4(void);    /* SYSFLAG_LOCKSTEP (0x40) */
void fn_8009D8D4(int on); /* sets SYSFLAG_LOCKSTEP */
int fn_8009D8F4(void);    /* SYSFLAG_UNK80 (0x80) */

/* Frame bookkeeping. */
void fn_8009D924(int elapsed); /* GameSysState.frame_retraces = max(elapsed, min_retraces) */
void fn_8009D948(void);        /* GameSysState.frame_count++ */

/* Empty hooks (a single blr each): debug code that the retail build stripped. */
void fn_8009D99C(void);
void fn_8009D9A0(void);
void fn_8009D9A4(void);

/* Debug overlay drawn at the end of the HUD pass (scene debug menu, fade state). */
void fn_8009D9A8(void);

/* Pause overlay and disc error screen (drawn instead of the scene while paused or the disc is not ready). */
void fn_8009DB5C(void);
void fn_8009DD88(int disc_status);

/*
 * 0x8009E018: maps the DVD drive state (fn_800928C8) to a small code:
 * -1 = fine (also for "busy, but fine"), 0 = fatal, 1 = busy, 2..6 = the different disc error screens.
 */
int fn_8009E018(void);

/* 0x8009E094: waits (VIWaitForRetrace) until at least GameSysState.min_retraces retraces passed since start; returns how many. */
u32 fn_8009E094(u32 start);

void fn_8009E100(void); /* end of frame: invalidates the HSD GX state, starts and finishes the XFB copy */
void fn_8009E130(void); /* end of frame: HSD_Init_803755A8 */
void fn_8009E150(void); /* begins a frame: render-to-texture pre-pass (fn_800A2C40) when allowed, then HSD_StartRender */

int fn_8009E1A8(void); /* GameSysState.debug_var[12] != 0 (debug option: main draws an extra rectangle) */
int fn_8009E1E8(void); /* GameSysState.debug_var[11]: debug overlay level 0..6, main draws a dark full-screen quad of alpha level * 8 + 0x30 */
int fn_8009E25C(void); /* GameSysState.save_busy */

#endif /* GAME_UNIT_8009C110_H */

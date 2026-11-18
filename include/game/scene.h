/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Functions of game/scene.c (0x8009C110-0x8009F10C). They are the scene
 * switcher and its per-scene dispatchers, the system flag accessors, the debug
 * menu, the pause and disc error screens and the frame present/wait functions
 * that main() calls every frame. GameSysState (the state these functions read
 * and write, at 0x801BBC70, g_sys) is in game.h.
 *
 * Timing summary (see docs/game-structs.md section 2): one pass of main()'s
 * loop is one frame.
 *   - scene_update is the logic tick.
 *   - scene_draw_3d / scene_draw_3d_hudcam draw the 3D layers.
 *   - scene_draw_hud draws the HUD layer (and, through the map scene's HUD
 *     handler, advances the map clock).
 *   - vi_wait_frame waits for GameSysState.min_retraces vertical retraces.
 *   - sys_frame_retraces_set records how many actually passed
 *     (GameSysState.frame_retraces).
 */
#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include <dolphin/types.h>

/*
 * Scene on the stack. which > 0: the scene shown (scene_stack[stack_depth]).
 * which < 0: the scene that the last switch left (prev_scene). 0: the scene being
 * updated (cur_scene, SCENE_TRANSITION (-2) while a switch is pending). The
 * result is a sign-extended scene id (declared int: callers do not extend it).
 */
int sys_scene_get(int which);

/* Scene exit (releases the model slots of the second group, then the scene's own exit handler) and its exit sound. */
void scene_exit(int scene);
void scene_switch_sound(int scene, int unused);

/* Scene dispatchers (switch on the current scene id). */
/* update, one logic tick: fade state machine, then the scene's update handler, then the model slot update */
void scene_update(void);
void scene_draw_hud(void); /* 2D / HUD pass */
void scene_draw_3d_hudcam(void); /* second 3D pass (HUD camera) */
void scene_draw_3d(void); /* 3D pass (also draws the movie frame of scene 10 and a placeholder for empty stage slots) */

/* Stage set-up for the map scene (debug_var[SCENE_MAP]): loads the scenery models into slots 0x14.. and the units into
   slots 0..0xF. */
void map_stage_setup(int arg);

/* Scene switching. scene_switch(scene, op) runs the exit of the old scene, the common reset (scene_reset_common) and
   the enter function of the new one. */
void scene_unload_assets(int scene);
void scene_register_assets(int scene);
void scene_enter(int scene); /* scene enter handler dispatch */
void scene_reset_common(void);      /* common scene reset: camera, lights, every model slot back to its defaults */
void scene_switch(int scene, int op);
void scene_request_pop(void);                 /* request: pop to the scene below (through SCENE_TRANSITION) */
void scene_request_push(int scene, int arg);   /* request: push scene (argument stored one level up) */
/* request: replace the current scene (arg < 0: keep the level's argument) */
void scene_request_replace(int scene, int arg);

/* GameSysState.flags accessors: each tests or sets one SYSFLAG_* bit. */
int sys_paused_get(void);    /* SYSFLAG_PAUSED (0x08) */
void sys_paused_set(int on); /* sets SYSFLAG_PAUSED */
int sys_disc_error_get(void);    /* SYSFLAG_DISC_ERROR (0x10) */
void sys_disc_error_set(int on); /* sets SYSFLAG_DISC_ERROR */
int sys_step_get(void);    /* SYSFLAG_STEP (0x20) */
void sys_step_set(int on); /* sets SYSFLAG_STEP */
int sys_lockstep_get(void);    /* SYSFLAG_LOCKSTEP (0x40) */
void sys_lockstep_set(int on); /* sets SYSFLAG_LOCKSTEP */
int sys_flag80_get(void);    /* SYSFLAG_UNK80 (0x80) */

/* Frame bookkeeping. */
s32 sys_frame_retraces_get(void);          /* GameSysState.frame_retraces */
int sys_frame_retraces_set(int elapsed);   /* GameSysState.frame_retraces = max(elapsed, min_retraces), returns it */
u32 sys_frame_count_inc(void);          /* GameSysState.frame_count++, returns the new value */
u32 sys_frame_count_get(void);          /* GameSysState.frame_count */
/* VI post-retrace callback: stores the retrace count, advances HSD_Rand and rand once per retrace */
void vi_retrace_callback(u32 retrace);

/* Empty hooks (each an empty function): debug code that the retail build stripped. */
void dbg_nop1(void);
void dbg_nop2(void);
void dbg_nop3(void);

/* Fade screen logo or loading text, drawn at the end of the HUD pass while a scene switch is fading (scene debug menu,
   fade state). */
void fade_screen_text(void);

/* Pause overlay and disc error screen (drawn instead of the scene while paused or the disc is not ready). */
void pause_overlay_draw(void);
void disc_error_draw(int disc_status);

/*
 * 0x8009E018: maps the DVD drive state (dvd_drive_status) to a small code.
 * -1 = fine, 0 = fatal, 1 = busy, 2..6 = the different disc error screens
 * (4 = no disk ... see disc_error_draw).
 */
int disc_status_map(void);

/* 0x8009E094: waits (VIWaitForRetrace) until at least GameSysState.min_retraces retraces passed since start (and, with
   SYSFLAG_LOCKSTEP, a multiple of it); returns how many. */
u32 vi_wait_frame(u32 start);

void frame_end_xfb(void); /* end of frame: invalidates the HSD GX state, starts and finishes the XFB copy */
void frame_end_hsd(void); /* end of frame: HSD_Init_803755A8 */
/* begins a frame: render-to-texture pre-pass (light_shadow_prepass) when allowed, then HSD_StartRender */
void frame_begin(void);

/* Debug option values (GameSysState.debug_var). */
/* The debug menu's rows: debug_var[i] is row i's value, and the game passes scene arguments through them. */
#define DBG_VAR_PREVIEW_ARENA 0  /* PREVIEW: arena of scene 0 */
#define DBG_VAR_CARD_MENU_ARG 1  /* TEAM-EDIT: argument of scene 1 */
#define DBG_VAR_CHALLENGE_LEVEL 2 /* CHALLENGE: challenge level 0..5 */
#define DBG_VAR_ARENA 3          /* BATTLE: arena of scene 3 */
#define DBG_VAR_STORY 4          /* ROUTE */
#define DBG_VAR_MISSION 5        /* WORLD-MAP */
#define DBG_VAR_STAGE 6          /* LOCAL-MAP: map stage of scene 6 */
#define DBG_VAR_TIME 7           /* TIME: time of day 0..2 */
#define DBG_VAR_TITLE_ARG 8      /* TITLE: argument of scene 8 */
#define DBG_VAR_EVENT 9
#define DBG_VAR_MOVIE 10
#define DBG_VAR_AUTOBLUR 11
#define DBG_VAR_SOFTFOCUS 12
#define DBG_VAR_SOUND 13         /* SE&BGM: sound id */
#define DBG_VAR_LOAD 14
#define DBG_VAR_SAVE 15
int dbg_rect_enabled(void);                 /* debug_var[12] != 0 (debug option: main draws an extra rectangle) */
void dbg_overlay_set(int level);           /* sets debug_var[11] when 0 <= level < debug_max[11] */
/* debug_var[11]: debug overlay level 0..6, main draws a dark full-screen quad of alpha level * 8 + 0x30 */
int dbg_overlay_get(void);
int dbg_var_set(int index, int value); /* debug_var[index] = value (index 0..15), 0 when out of range */
int dbg_var_get(int index);            /* debug_var[index], -1 when out of range */
int sys_save_busy(void);                 /* GameSysState.save_busy */
/* draws the memory card screen when active (save_busy != 0); returns whether it did */
int card_screen_draw(void);

/* Debug menu (scene -1) and its memory card flow. */
/* advances the card screen state machine; non-zero while it is active (0 inactive, 1 busy, 2..4 finished) */
int card_screen_step(void);
void card_screen_start(int mode);            /* starts a card screen mode (2 = load, 3 = save) */
void scene_neg_update(void);                /* scene -1/-2 update: debug menu input and the scene switch hand-over */
void dbg_format_value(int index, int size, char* buf); /* formats debug_var[index] in its base and digit count */
void dbg_menu_draw(void);                /* scene -1 HUD pass: draws the debug menu */
void sys_core_init(void);                /* initialises the system state and installs the VI retrace callback */

#endif /* GAME_SCENE_H */

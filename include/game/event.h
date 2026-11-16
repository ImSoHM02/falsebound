/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Event script player (src/game/event.c, 0x800CFFBC-0x800D380C): the
 * story scenes run short byte-code scripts that open dialogue windows (up to
 * three portrait windows plus 13 free ones), show full-screen pictures, fade
 * the screen, load and run effect modules and models, set camera animations
 * and play movies. One script runs at a time. The unit owns the whole state
 * (EvtState, 0x801D10B8), a per-frame update (evt_update), the 2D draw pass
 * (evt_draw_2d) and the 3D draw pass with its lights (evt_draw_3d).
 *
 * The scripts are bytes in the rodata block at 0x8017AFE8 (0x60D0 bytes; the
 * table of 51 script offsets is at 0x8017AF80). Both blocks sit inside the
 * neighbouring unit's rodata window in splits.txt but only this unit reads
 * them (they are `extern` here). The script id of a movie or message request
 * is looked up in the 51 entry id table at the start of this unit's rodata
 * (evt_start_id): scripts are started by id, not by index.
 *
 * The script data is a byte stream, not a struct overlay: every command is
 * read byte by byte (16-bit values are big-endian pairs), so nothing here
 * depends on the host byte order.
 */
#ifndef GAME_EVENT_H
#define GAME_EVENT_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <game/card.h> /* GAME_STATIC_ASSERT, GAME_OFFSETOF */

#define EVT_WINDOW_COUNT 16
#define EVT_SCREEN_COUNT 10
#define EVT_MODEL_COUNT 10
#define EVT_STACK_DEPTH 4
#define EVT_SCRIPT_COUNT 51 /* ids in the table at the start of the rodata, offsets in evt_offsets */

/*
 * One dialogue window, 0x14 bytes. Slots 0..2 are the portrait windows of the
 * story scenes (default positions in lbl_80181184: top-left corners at x = 16,
 * y = 368, 192 and 16), the other 13 are free windows. A window shows up to
 * two portraits and two messages at the same time while it cross-fades from
 * the old to the new one: `face` / `text` are the new ones, the `old_` copies
 * the previous ones, and `*_xfade` is the remaining weight (0x80 = just
 * changed, counts down by 8 per frame, the old one is dropped at 0).
 * A value of 0xFFFF (text) or 0xFF (face) means "none".
 */
typedef struct EvtWindow {
    /* 0x00 */ s16 x; /* screen pixels, origin top-left of the 640 x 480 HUD */
    /* 0x02 */ s16 y;
    /* 0x04 */ u16 text;     /* message id (text_get_message), 0xFFFF none */
    /* 0x06 */ u16 old_text;
    /* 0x08 */ u8 face;      /* portrait index inside the image group `kind`, 0xFF none */
    /* 0x09 */ u8 old_face;
    /* 0x0A */ u8 face_alpha;      /* 0..0x80, moves towards face_goal by 8 per frame */
    /* 0x0B */ u8 face_goal;
    /* 0x0C */ u8 face_xfade;
    /* 0x0D */ u8 text_alpha;      /* the same for the text */
    /* 0x0E */ u8 text_goal;
    /* 0x0F */ u8 text_xfade;
    /* 0x10 */ u8 color[3];        /* text colour */
    /* 0x13 */ u8 wide : 1;        /* 608 pixel wide frame instead of 128 */
    u8 closing : 1;                /* the window slides up (y -= 2 per frame) and is freed above y = -0x22 */
    u8 wrap : 1;                   /* word-wrap the text (evt_draw_msg_wrapped) instead of one line */
    u8 kind : 5;                   /* portrait image group (asset_get_image kind); 1 = the dark frame with a pointer */
} EvtWindow;                       /* size 0x14 */

/* A full-screen picture (320 x 240 centre), 5 bytes. */
typedef struct EvtScreen {
    /* 0x00 */ u8 kind;  /* image group (< 9 valid) */
    /* 0x01 */ u8 sub;   /* asset sub id, 0xFF none */
    /* 0x02 */ u8 index; /* image index in the asset */
    /* 0x03 */ u8 alpha; /* 0..0x80, moves towards goal by 8 per frame */
    /* 0x04 */ u8 goal;
} EvtScreen;

/* A model or effect the script started: the arguments of effect_start_simple and the slot it returned. */
typedef struct EvtModel {
    /* 0x00 */ u8 kind; /* 3 = free */
    /* 0x01 */ u8 id;
    /* 0x02 */ u8 arg;
    /* 0x03 */ u8 handle; /* effect slot, 0xFF none */
} EvtModel;

/* A full-screen colour curtain: alpha moves towards goal by 8 per frame, the colour is RGB00. */
typedef struct EvtCurtain {
    u8 alpha;
    u8 goal;
} EvtCurtain;

/* Script state, one instance at 0x801D10B8 (0x1D8 bytes, the last four are padding). */
typedef struct EvtState {
    /* 0x000 */ u8* ret[EVT_STACK_DEPTH];       /* return addresses of the script call stack */
    /* 0x010 */ EvtWindow win[EVT_WINDOW_COUNT];
    /* 0x150 */ EvtScreen screen[EVT_SCREEN_COUNT];
    /* 0x182 */ EvtModel model[EVT_MODEL_COUNT];
    /* 0x1AA */ u8 anim[EVT_MODEL_COUNT];       /* model slots (< 0x28) that are updated and drawn with the scene */
    /* 0x1B4 */ EvtCurtain curtain[2];
    /* 0x1B8 */ u32 curtain_color[2];           /* RGB00 */
    /* 0x1C0 */ u8 sel;                         /* window waiting for a command, 0xFF none */
    /* 0x1C1 */ u8 wait;                        /* frame counter of the wait command */
    /* 0x1C2 */ u8 depth;                       /* call stack depth */
    /* 0x1C3 */ u8 script;                      /* index of the running script (0..50) */
    /* 0x1C4 */ s32 no_shadow;                  /* script flag: the shadow pre-pass is skipped while set */
    /* 0x1C8 */ u8* pc;                         /* next command, NULL = no script running */
    /* 0x1CC */ u8* mark;                       /* last position set by the "mark" command, never read */
    /* 0x1D0 */ uintptr_t arena;                /* downward cursor in the arena for archive members read by the load
                                                   command */
    /* 0x1D4 */ u8 pad1D4[4];
} EvtState;                                     /* size 0x1D8 */

extern EvtState evt_state;

/* A script command: reads its arguments at pc, stores the wait kind (0 go on, 1 stop after this, 2 stop and stay, 3
   end) in *wait and returns the next pc. */
typedef u8* (*EvtCmdFn)(u8* pc, int* wait);

/* 0x800CFFBC: 1 when a script runs and the selected window is one of the three portrait windows. */
int evt_portrait_selected(void);
/* 0x800CFFE8: 1 when a script runs and window sel (>= 16: all) is still showing or fading something. */
int evt_window_busy(int sel);
/* 0x800D00D8: shows message text in window slot (0..2) with portrait face of group kind; a slot outside 0..2 clears all
   windows. Returns 0 when no script runs. */
int evt_talk(int slot, int text, int kind, int face, int wide);
/* 0x800D02CC: 1 when a script runs and its no_shadow flag is set. */
int evt_no_shadow(void);
/* 0x800D02FC: 1 when a script runs. */
int evt_is_running(void);
/* 0x800D0318: fills the whole 640 x 480 screen with colour (RGBA, one word). */
void evt_fill_screen(u32 color, f32 x, f32 y, f32 w, f32 h);
/* 0x800D0464: draws an image of an asset (kind, sub, index) centred at (x, y) with size w x h and the source rectangle
   (sx0, sy0)-(sx1, sy1) (negative = the whole image). */
int evt_draw_image(u8 kind, AssetSub sub, int index, int x, int y, int w, int h, int sx0, int sy0, int sx1, int sy1, u32 color);
/* 0x800D0784: draws count glyphs centred at x with a dark shadow; returns 0 when there is nothing to draw. */
int evt_draw_codes_centred(int count, u16* codes, GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 spacing);
/* 0x800D0900: the same for a left aligned line, squeezed to fit 440 pixels. */
int evt_draw_codes_left(int count, u16* codes, GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 spacing);
/* 0x800D0A88: draws message msg on one line (framed = left aligned, else centred). */
void evt_draw_msg_line(int framed, int msg, GXColor* color, f32 x, f32 y);
/* 0x800D0B58: draws message msg word-wrapped to 40 glyphs per line. */
void evt_draw_msg_wrapped(int framed, int msg, GXColor* color, f32 x, f32 y);
/* 0x800D0F5C: 2D pass: curtains, pictures, windows. Returns 0 when no script runs. */
int evt_draw_2d(void);
/* 0x800D176C: 3D pass: lights of the scene and the models the script started. Returns 0 when no script runs. */
int evt_draw_3d(void);
/* 0x800D1BE4: runs the sound cues of effect slot i. */
int evt_run_cues(int i);
/* 0x800D1CEC: per-frame update. Returns 0 when no script runs. */
int evt_update(void);
/* 0x800D2FA0 is the load command; 0x800D33C8 runs the script until it waits. */
int evt_run(void);
/* 0x800D3480: stops the script. Returns 1 when one was running. */
int evt_stop(void);
/* 0x800D34AC: starts script `index` (< 51). Returns 0 when the index is out of range. */
int evt_start(int index);
/* 0x800D378C: starts the script whose id is `id`. Returns 0 when there is none. */
int evt_start_id(u32 id);

#endif /* GAME_EVENT_H */

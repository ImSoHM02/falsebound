/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Title menu (scene 8, src/game/title.c, 0x800CCF1C-0x800CFFBC). It has the
 * opening screen with the game logo, the three 3D title models (model slots
 * 0x11..0x13), the "press start" intro, the main menu (new game / continue)
 * and the sub menus. It also has the attract mode that plays the opening movie
 * when the title is left alone. The scene dispatch calls title_enter as the enter
 * handler, title_update as the update, title_draw_hud as the HUD pass, title_draw_3d
 * as the (empty) 3D pass and title_exit as the exit handler.
 *
 * The unit owns three words of state and the TitleState record behind them
 * (0x801D1080). Everything is drawn from fade levels. Every image of the
 * screen has an alpha byte in TitleState.alpha[]. The update function moves it
 * towards 0 or 0x80 by 8 or 16 per frame (30 Hz), and the draw pass
 * shows the image while its alpha is nonzero.
 */
#ifndef GAME_TITLE_H
#define GAME_TITLE_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <game/card.h> /* GAME_STATIC_ASSERT, GAME_OFFSETOF */
#include <game/gxstate.h>

/* States of the title menu (TitleState.state). */
typedef enum TitleStep {
    TITLE_START = 0,     /* start the title jingle, then wait for it */
    TITLE_WAIT_JINGLE = 1,
    TITLE_FADE_IN = 2,   /* fade the 3D models in (arrives here when coming back from a sub menu) */
    TITLE_LOGO = 3,      /* logo animation; any START press skips to the menu after TITLE_MENU_TIME frames */
    TITLE_MENU = 4,      /* main menu: first level, entries 0 (new game) and 1 (continue) */
    TITLE_MENU_NEW = 5,  /* second level of "new game": two entries (sel[1]) */
    TITLE_CARD_LOAD = 6, /* open the memory card screen (load) */
    TITLE_CARD_LOAD_WAIT = 7,
    TITLE_MENU_CONT = 8, /* second level of "continue": two entries (sel[1]) */
    TITLE_CARD_A = 9,    /* memory card screen mode 1, then wait */
    TITLE_CARD_A_WAIT = 10,
    TITLE_CARD_B = 11,   /* memory card screen mode 5, then wait */
    TITLE_CARD_B_WAIT = 12,
    TITLE_STORY_PICK = 13, /* story / difficulty list of five entries (sel[3]) */
    TITLE_PICK = 14,     /* the selection screen with the three models (sel[2]) */
    TITLE_GO = 15,       /* picked: fade the screen and the unused models out */
    TITLE_GO_ANIM = 16,  /* wait for the picked model's animation */
    TITLE_GO_FADE = 17,
    TITLE_START_GAME = 18,
    TITLE_NO_SAVE = 19,
    TITLE_START_CARD = 20,
    TITLE_DEMO = 21      /* attract mode: start a demo battle (or leave the movie) */
} TitleStep;

/* A fade keyframe of the logo animation (table of 15, indexed by the frame timer). */
typedef struct TitleKey {
    /* 0x0 */ u16 start; /* first frame */
    /* 0x2 */ u16 end;   /* last frame */
    /* 0x4 */ u8 from;   /* alpha at `start` */
    /* 0x5 */ u8 to;     /* alpha at `end` (kept after it) */
    /* 0x6 */ u8 index;  /* TitleState.alpha[] entry that is driven */
    /* 0x7 */ u8 pad;
} TitleKey;

/* Number of alpha levels in TitleState.alpha. */
#define TITLE_ALPHA_COUNT 0x11
/* TitleState.alpha[] entries with one job (2-4 and 6-9 are the logo layers the keyframes drive). */
#define TITLE_ALPHA_FADE_IN 0     /* fade from black: 0 black, 0x80 fully in */
#define TITLE_ALPHA_BACKDROP 1    /* the backdrop shows darkened by 0x80 - level */
#define TITLE_ALPHA_ZOOM 5        /* the zooming logo layers */
#define TITLE_ALPHA_PRESS_START 0xA
#define TITLE_ALPHA_MENU 0xB      /* main menu, slides in from the sides */
#define TITLE_ALPHA_SUBMENU 0xC   /* second-level menu */
#define TITLE_ALPHA_PICK 0xD      /* hero select with the three models */
#define TITLE_ALPHA_LIST 0xE      /* story / difficulty list */
#define TITLE_ALPHA_BLACK 0xF     /* black overlay (movie and scene fades) */
#define TITLE_ALPHA_WHITE 0x10    /* white overlay */

/* Frames of the logo animation (TitleState.timer). */
#define TITLE_LOGO_SKIP_TIME 0xE6 /* START during the logo jumps here (the last layers start fading in) */
#define TITLE_MENU_TIME 0x104     /* from here START opens the main menu */
#define TITLE_LOGO_LOOP_TIME 0x122 /* the animation loops back to this frame */
#define TITLE_LOGO_END_TIME 0x15E
#define TITLE_ATTRACT_LOOPS 15    /* logo loops before the attract mode */

/*
 * The state of the title menu, 0x2C bytes (0x801D108C). alpha[] is the fade level
 * of the screen's images:
 *   [0] black fade-in, [1] backdrop, [2]..[4] and [6]..[9] logo parts and menu frames,
 *   [5] the logo zoom, [0xA] caption, [0xB] first menu, [0xC] second menu,
 *   [0xD] / [0xE] the other menus, [0xF] black overlay (the movie / scene fade),
 *   [0x10] white overlay.
 */
typedef struct TitleState {
    /* 0x00 */ u8 alpha[TITLE_ALPHA_COUNT];
    /* 0x11 */ u8 pad11[3];
    /* 0x14 */ s32 pad14;     /* cleared on entering, never read */
    /* 0x18 */ u16 timer;     /* frames of the logo animation */
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ f32 scroll_a;  /* texture scroll offsets of the two animated layers, wrap at 1.0 */
    /* 0x20 */ f32 scroll_b;
    /* 0x24 */ u8 loops;      /* how often the logo animation looped (the attract mode starts at 0xF) */
    /* 0x25 */ u8 state;      /* TitleStep */
    /* 0x26 */ u8 sel[4];     /* selections: [0] first menu, [1] second menu, [2] model, [3] list */
    /* 0x2A */ u8 models_on : 1;  /* the three title models are visible (title_show_models) */
    u8 camera_on : 1;         /* the model camera of the picked model runs (title_start_model_cam) */
    u8 movie_playing : 1;     /* 0x20: the opening movie is shown */
    u8 movie_fullscreen : 1;  /* 0x10: ... and not yet interrupted */
    u8 movie_stopping : 1;    /* 0x08: the movie is fading out */
    u8 pad2A : 3;
    /* 0x2B */ u8 pad2B;
} TitleState;                 /* size 0x2C */
GAME_STATIC_ASSERT(assert_sizeof_TitleState, sizeof(TitleState) == 0x2C);
GAME_STATIC_ASSERT(assert_TitleState_state, GAME_OFFSETOF(TitleState, state) == 0x25);

/*
 * The unit's other state is three words in .bss (statics in the unit):
 *   - title_game_backup is the copy of the saved skill cards made when a sub menu is opened (u8*, NULL = none);
 *   - title_movie_ready is non-zero when the movie player is set up (the opening movie exists);
 *   - title_demo_running is set once the demo battle was started from the attract mode.
 * title_state is the TitleState.
 */

/*
 * A textured rectangle prim with a second texture layer (GfxRectLayer after the
 * first texture block), as title_draw_blend_image builds it. It is the same record as
 * DrawQuad up to +0x3C, then the blend / texture block and the layer. The record is
 * 0x90 bytes (tag 0x90) of which 0x5C are used.
 */
typedef struct DrawQuadLayered {
    /* 0x00 */ u32 tag : 8;
    /* 0x00 */ u32 layers : 2;
    /* 0x00 */ u32 extra : 2;
    /* 0x00 */ u32 flags : 20;
    /* 0x04 */ u32 next;     /* ordering-table link (GfxPrim.next), 0 when built */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;
#endif
    /* 0x10 */ DrawQuadTex tex0;
    /* 0x1C */ f32 x0;
    /* 0x20 */ f32 y0;
    /* 0x24 */ f32 z0;
    /* 0x28 */ DrawQuadUV uv1;
    /* 0x30 */ f32 x1;
    /* 0x34 */ f32 y1;
    /* 0x38 */ f32 z1;
    /* 0x3C */ u32 unk3C;
    /* 0x40 */ u32 unk40;
    /* 0x44 */ GfxRectLayer layer;
    /* 0x5C */ u8 spare[0x34]; /* room for more layers, the prim's tag says 0x90 bytes */
} ATTRIBUTE_ALIGN(8) DrawQuadLayered; /* size 0x90 */

/*
 * Struct parameters are passed by value. The EABI passes them by reference to a caller-made copy, which is why every
 * call site has its own stack slot for them. 0x800CCF1C: draws image `base` of the title asset (kind 0, sub 5) as a
 * rectangle and blends image `top` over it with the TEV inputs `tev`. The second image's texture coordinates follow the
 * screen position and are shifted by (ox, oy). Position and size are screen pixels. A negative w / h / sx0 / sy0 / sx1
 * / sy1 selects the natural values (the image size). Does nothing when an image is missing.
 */
void title_draw_blend_image(int base, int top, GameBlend blend, GameTevIn tev, u32 color, f32 x, f32 y, f32 w, f32 h, f32 sx0, f32 sy0, f32 sx1,
                 f32 sy1, f32 ox, f32 oy);
/* 0x800CD2D4: draws image `index` (kind 0, sub 5) at (x, y), size (w, h) from the source rectangle (sx0, sy0)-(sx1,
   sy1); returns 0 when the image is missing. */
int title_draw_image(int index, GameBlend blend, u32 color, f32 x, f32 y, f32 w, f32 h, f32 sx0, f32 sy0, f32 sx1, f32 sy1);
/* 0x800CD5C8: fills the rectangle (x, y, w, h) with an RGBA colour. Returns 1. */
int title_fill_rect(GameBlend blend, u32 color, f32 x, f32 y, f32 w, f32 h);
/* 0x800CD720: draws count glyphs centred at (x, y) with a dark shadow, squeezed to fit 180 pixels. */
void title_draw_codes_shadow(int count, u16* codes, u32 color, f32 x, f32 y);
/* 0x800CD8A0: the same for message msg. */
void title_draw_msg_shadow(int msg, u32 color, f32 x, f32 y);
/* 0x800CD904: the HUD pass (scene 8): fades, movie overlay, logo and menus. */
void title_draw_hud(void);
/* 0x800CE6E8: the (empty) 3D pass. */
void title_draw_3d(void);
/* 0x800CE6EC: starts the model camera of the selected model once. */
void title_start_model_cam(void);
/* 0x800CE758: shows or hides the three title models. */
void title_show_models(s32 on);
/* 0x800CE7F0: 1 when the ranking holds an entry (a game was cleared). */
int title_has_ranking(void);
/* 0x800CE854: the update pass (scene 8): the menu state machine. */
void title_update(void);
/* 0x800CFBC0: the exit handler (scene 8). */
void title_exit(void);
/* 0x800CFC70: sets the two lights of the title scene. */
void title_setup_lights(void);
/* 0x800CFD84: the enter handler (scene 8); arg < 0 comes back from a sub menu, odd arg skips the jingle. */
void title_enter(int arg);

#endif /* GAME_TITLE_H */

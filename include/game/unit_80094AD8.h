/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project (docs/game-structs.md).
 *
 * Screen fade overlay (src/game/unit_80094AD8.c, 0x80094AD8-0x80094F68): two
 * independent fade layers (slot 0 and slot 1) that tint the whole HUD screen
 * with a colour whose alpha ramps up or down over a number of frames. The
 * 2D pass draws them last (fade_draw, from main()); the scene switcher
 * arms them (fade_start) and polls them (fade_is_active, fade_frames_left).
 */
#ifndef GAME_UNIT_80094AD8_H
#define GAME_UNIT_80094AD8_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <game/card.h>

#define FADE_SLOT_COUNT 2

/*
 * One fade layer, 0xC bytes, two of them at 0x801BA990 (g_fade). The overlay
 * colour is `color` with its alpha scaled by the progress: `cur` counts from 0
 * up to `max`, advancing by `speed` per tick (0 = the retrace count of the
 * previous frame, sys_frame_retraces_get), and the alpha that is drawn is
 *   mode == 0:  color.a * (max - cur) / max   (fade in: the cover clears)
 *   mode != 0:  color.a * cur / max           (fade out: the screen is covered)
 * Slot 0 is the scene switcher's fade out (mode 1), slot 1 its fade in
 * (mode 0); both start black and last 60 (or at start-up 90) retrace units.
 */
typedef struct FadeSlot {
    /* 0x00 */ GXColor color;    /* overlay colour; a is the peak alpha */
    /* 0x04 */ u8 mode;          /* 0 = alpha counts down, else up */
    /* 0x05 */ u8 speed;         /* progress per tick, 0 = frame_retraces */
    /* 0x06 */ u8 cur;           /* progress, 0..max */
    /* 0x07 */ u8 max;           /* length of the fade; the alpha divides by it */
    /* 0x08 */ u8 idle : 1;      /* slot unused: nothing is drawn or advanced */
    /* 0x08 */ u8 auto_idle : 1; /* the tick that finds cur >= max draws a last frame and makes the slot idle */
    /* 0x08 */ u8 paused : 1;    /* progress frozen, the slot is still drawn */
    /* 0x09 */ u8 pad[3];
} FadeSlot;                      /* size 0xC */
GAME_STATIC_ASSERT(assert_sizeof_FadeSlot, sizeof(FadeSlot) == 0xC);

extern FadeSlot g_fade[FADE_SLOT_COUNT];

/*
 * 0x80094AD8: 1 when some slot is running (fade_frames_left(slot) >= 0), or, with
 * `unfinished` non-zero, running with frames left (>= 1); else 0.
 */
int fade_is_active(int unfinished);

/* 0x80094B3C: frames left (max - cur) of a slot, or -1 for an idle or invalid slot. */
int fade_frames_left(int slot);

/* 0x80094B88: freezes (pause != 0) or resumes a slot; 0 if the slot is idle or invalid, else 1. */
int fade_set_paused(int slot, int pause);

/* 0x80094BD4: makes the slot go idle once it has reached its end; 0 if the slot is idle or invalid, else 1. */
int fade_set_auto_idle(int slot);

/*
 * 0x80094C24: draws one full-screen rectangle (HUD space -320..320 x -240..240) with the given colour
 * under blend mode `blend` (prim_set_blend_mode) at the depth of layer `priority` (cam_hud_depth).
 */
void fade_draw_rect(int blend, GXColor* color, u32 priority);

/* 0x80094D1C: draws one slot and advances its progress by one tick. Returns 0 for an idle or invalid slot, else 1. */
int fade_update_slot(int slot);

/* 0x80094E50: draws and advances both fade slots (the last thing of the HUD pass). */
void fade_draw(void);

/* 0x80094E8C: makes a slot idle (no range check). Returns 1. */
int fade_clear(int slot);

/*
 * 0x80094EB4: starts a fade on an idle slot (returns 0 if the slot is not idle, else 1); the slot is left running,
 * not paused and not set to go idle. color == NULL is opaque black.
 */
int fade_start(int slot, int mode, int speed, int cur, int max, GXColor* color);

/* 0x80094F40: makes both slots idle (called once from game_init). */
void fade_init(void);

#endif /* GAME_UNIT_80094AD8_H */

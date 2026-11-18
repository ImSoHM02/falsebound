/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The 2D (HUD) drawing layer. Every screen builds its HUD from sprites that
 * are drawn by hud_draw_sprite and gfx_draw_prim. This is the place to hook for
 * widescreen anchoring: all HUD placement goes through these coordinates.
 */
#ifndef GAME_HUD_TYPES_H
#define GAME_HUD_TYPES_H

#include <dolphin/types.h>
#include <game/card.h>

/*
 * The HUD camera is slot 1 of the camera table (CamSlot at 0x801BA8B4 + 0x6C).
 * Its descriptor template (0x800EC328) is an orthographic camera with
 * viewport and scissor 640 x 480, near 0.1 and far 16384. Its bounds are
 * left -320, right 320, top 240, bottom -240: the 4:3 screen is fixed at
 * build time. The bounds live at CamSlot[1] + 0x30 (top), +0x34 (bottom),
 * +0x38 (left) and +0x3C (right) as f32 after initialisation by cam_init_hud_slot.
 */
#define HUD_WIDTH 640
#define HUD_HEIGHT 480

/*
 * Textured quad of the HUD (the "sprite" the game builds on the stack or keeps
 * inside widgets). hud_draw_sprite reads it: it sets up the GX state and then
 * calls the draw primitive gfx_draw_prim. Only the fields read by the draw
 * function are listed. Widgets embed it at the start (their first word, bit 0,
 * is tested as "active" everywhere) and add their own state after +0x3C.
 * Field meanings are inferred from the single consumer.
 */
/* Bits of the flags word that starts every HUD record (Sprite2D, HubBar, HudTrail, HudSparks), as the draw functions
   in hud.c read them. */
#define HUD_LINEAR 0x8000          /* Sprite2D: the texture is filtered (linear min and mag filter) */
#define HUD_BIT_LINEAR 15
#define HUD_SCREEN 0x80000         /* Sprite2D, HubBar: drawn at once in screen space (else queued, a bar through the
                                      view matrix) */
#define HUD_BAR_MIRROR 0x100000    /* HubBar in screen space: a mirrored copy below it */
#define HUD_SPARK_IN_VIEW 0x100000 /* HudSparks: set while drawing, the current particle projected into the view */
#define HUD_SPARKS_GROW 0x8000000  /* HudSparks: particles grow with age */
#define HUD_TRAIL_SCROLL 0x10000000 /* HudTrail: the texture scrolls along the ribbon */
#define HUD_SPARKS_ROTATE 0x10000000 /* HudSparks: rotate the particles once by rot */
#define HUD_FROZEN 0x20000000      /* HudTrail, HudSparks: no scroll or ageing (draw_count not counted) */

typedef struct Sprite2D {
    /* 0x00 */ u32 flags;          /* 0x80000: drawn through gfx_draw_prim; bit 15: second argument of prim_set_tex; bit
                                      0 on widgets: active */
    /* 0x04 */ u32 draw_count;     /* incremented every time the sprite is drawn */
    /* 0x08 */ void* image;        /* image descriptor from asset_get_image(group, index, ...), width/height u16 at
                                      +0/+2 of the pointee */
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 blend;           /* blend mode id for prim_set_blend_mode */
    /* 0x0E */ u8 group;          /* image lookup arguments of asset_get_image(group, index, sub) */
    /* 0x0F */ u8 index;
    /* 0x10 */ s32 sub;
    /* 0x14 */ f32 u0;             /* texture coordinates */
    /* 0x18 */ f32 v0;
    /* 0x1C */ f32 u1;
    /* 0x20 */ f32 v1;
    /* 0x24 */ u8 color[4];        /* RGBA, 0x80 = neutral */
    /* 0x28 */ f32 x;              /* top-left corner */
    /* 0x2C */ f32 y;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 w;
    /* 0x38 */ f32 h;
} Sprite2D;
GAME_STATIC_ASSERT(assert_Sprite2D_color, GAME_OFFSETOF(Sprite2D, color) == 0x24);
GAME_STATIC_ASSERT(assert_Sprite2D_w, GAME_OFFSETOF(Sprite2D, w) == 0x34);

#endif /* GAME_HUD_TYPES_H */

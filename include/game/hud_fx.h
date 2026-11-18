/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Particle effects of the HUD layer: the spark emitter, its particles and the
 * billboard batch. They are drawn by hud_draw_sparks and hud_draw_billboards
 * (hud.c) and embedded in the map scene state (map_types.h), which is why
 * they have a header of their own (moved out of hud.h).
 */
#ifndef GAME_HUD_FX_H
#define GAME_HUD_FX_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXStruct.h>
#include <game/gxstate.h>
#include <game/hud_types.h>

/* A batch of count textured quads that share a colour, texture rectangle and corner offsets, each rotated by its own
   Euler angles (hud_draw_billboards). */
typedef struct HudBillboards {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ GameTexBuf* tex;
    /* 0x0C */ int count;
    /* 0x10 */ f32 unk10;  /* 3.0 and 20.0 in the map scene, not read by the draw function */
    /* 0x14 */ f32 unk14;
    /* 0x18 */ union {
        u32 color;       /* the colour as one word (hud_draw_billboards copies it into the vertices) */
        GXColor rgba;    /* and as bytes (the map scene sets them one by one) */
    };
    /* 0x1C */ f32 u0;
    /* 0x20 */ f32 v0;
    /* 0x24 */ f32 u1;
    /* 0x28 */ f32 v1;
    /* 0x2C */ Vec corners[4];
    /* 0x5C */ Vec* rots;
} HudBillboards;

/* One particle of a HudSparks: position, fade alpha and age in frames (negative = not started). */
typedef struct HudParticle {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 alpha;
    /* 0x0D */ u8 padD;
    /* 0x0E */ s16 age;
} HudParticle; /* size 0x10 */

/*
 * A particle emitter: count sprites of one texture rectangle, drawn as screen-facing quads of size
 * (sx, sy) * 0.1. They grow with age when bit 27 of flags is set (hud_draw_sparks).
 */
typedef struct HudSparks {
    /* 0x00 */ u32 flags;          /* bit 28: rotate the particles once by rot, bit 29: frozen, bit 27: grow */
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ GameTexBuf* tex;
    /* 0x0C */ u8 count;
    /* 0x0D */ u8 blend;
    /* 0x0E */ u8 group;   /* image lookup arguments of asset_get_image(group, index, sub), as in HudTrail */
    /* 0x0F */ u8 index;
    /* 0x10 */ s32 sub;
    /* 0x14 */ f32 sx;
    /* 0x18 */ f32 sy;
    /* 0x1C */ f32 grow;
    /* 0x20 */ GfxUV uv0;
    /* 0x28 */ GfxUV uv1;
    /* 0x30 */ GXColor color;
    /* 0x34 */ Vec rot;
    /* 0x40 */ HudParticle* parts;
} HudSparks;

/* A Sprite2D that is drawn rotated by angle (radians) around its (x, y), w and h being the full size
   (hud_draw_rot_sprite). */
typedef struct HudRotSprite {
    /* 0x00 */ Sprite2D s;
    /* 0x3C */ f32 angle;
} HudRotSprite;

/*
 * A textured ribbon through count points (hud_draw_trail draws it directly, hud_draw_trail_3d through a view
 * matrix). Bit 28 of flags scrolls the texture along the ribbon (phase advances by 0.1 per frame unless
 * bit 29 freezes it).
 */
typedef struct HudTrail {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ GameTexBuf* tex;
    /* 0x0C */ u16 count;
    /* 0x0E */ u8 width;
    /* 0x0F */ u8 blend;
    /* 0x10 */ u8 group;   /* image lookup arguments of asset_get_image(group, index, sub) */
    /* 0x11 */ u8 index;
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ s32 sub;
    /* 0x18 */ f32 length;  /* distance covered by one texture repeat */
    /* 0x1C */ f32 phase;   /* v offset of the scroll */
    /* 0x20 */ f32 u0;
    /* 0x24 */ f32 v0;
    /* 0x28 */ f32 u1;
    /* 0x2C */ f32 v1;
    /* 0x30 */ GXColor color;
    /* 0x34 */ Vec* pts;
} HudTrail;

/* A polyline of count points with a colour at each end, drawn as count - 1 coloured segments (hud_draw_polyline). */
typedef struct HudPolyline {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ u16 count;
    /* 0x0A */ u8 width;
    /* 0x0B */ u8 blend;
    /* 0x0C */ GXColor c0;
    /* 0x10 */ GXColor c1;
    /* 0x14 */ Vec* pts;
} HudPolyline;

/* A polyline of 32 points drawn as 31 segments of one colour and width (hud_draw_line_strip). */
typedef struct HudLineStrip {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ u8 blend;
    /* 0x09 */ u8 width;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ GXColor color;
    /* 0x10 */ Vec pt[32];
} HudLineStrip; /* size 0x190 */

/*
 * A rectangle outline made of a HudTrail through five corner points. hud_frame_init builds it, hud_frame_draw moves
 * it and draws the trail. x, y, w, h are the pixel position (centre-origin x, y) as floats. The original integers
 * are kept twice.
 */
typedef struct HudFrame {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 w;
    /* 0x14 */ f32 h;
    /* 0x18 */ int ix, iy, iw, ih;
    /* 0x28 */ int jx, jy, jw, jh;
    /* 0x38 */ HudTrail trail;
    /* 0x70 */ Vec pts[5];
} HudFrame; /* size 0xAC */
GAME_STATIC_ASSERT(assert_HudFrame_trail, GAME_OFFSETOF(HudFrame, trail) == 0x38);
GAME_STATIC_ASSERT(assert_HudFrame_pts, GAME_OFFSETOF(HudFrame, pts) == 0x70);
/* Bit of HudFrame.flags: the frame moves towards jx..jh (map_frame_step), cleared when it arrives. */
#define HUD_FRAME_MOVING 2
#define HUD_FRAME_BIT_MOVING 1

/* A transform record: a matrix followed by the scale, rotation and translation vectors it is built from
 * (hud_xform_build / hud_xform_reset). Here rather than in hud.h because MapUnit (map_types.h) embeds three of them. */
typedef struct HudXform {
    /* 0x00 */ Mtx m;
    /* 0x30 */ Vec scale;
    /* 0x3C */ Vec rot;
    /* 0x48 */ Vec pos;
} HudXform; /* size 0x54 */
GAME_STATIC_ASSERT(assert_sizeof_HudXform, sizeof(HudXform) == 0x54);

#endif /* GAME_HUD_FX_H */

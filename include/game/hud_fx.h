/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Particle effects of the HUD layer: the spark emitter, its particles and the
 * billboard batch. They are drawn by fn_8002A7B0 and fn_80029EA4
 * (unit_80026718.c) and embedded in the map scene state (map.h), which is why
 * they have a header of their own (moved out of unit_80026718.h).
 */
#ifndef GAME_HUD_FX_H
#define GAME_HUD_FX_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXStruct.h>
#include <game/gxstate.h>
#include <game/hud.h>

/* A batch of count textured quads that share a colour, texture rectangle and corner offsets, each rotated by its own Euler angles (fn_80029EA4). */
typedef struct HudBillboards {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ GameTexBuf* tex;
    /* 0x0C */ int count;
    /* 0x10 */ f32 unk10;  /* 3.0 and 20.0 in the map scene, not read by the draw function */
    /* 0x14 */ f32 unk14;
    /* 0x18 */ union {
        u32 color;       /* the colour as one word (fn_80029EA4 copies it into the vertices) */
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
 * (sx, sy) * 0.1 that grow with age when bit 27 of flags is set (fn_8002A7B0).
 */
typedef struct HudSparks {
    /* 0x00 */ u32 flags;          /* bit 28: rotate the particles once by rot, bit 29: frozen, bit 27: grow */
    /* 0x04 */ u32 draw_count;
    /* 0x08 */ GameTexBuf* tex;
    /* 0x0C */ u8 count;
    /* 0x0D */ u8 blend;
    /* 0x0E */ u8 group;   /* image lookup arguments of fn_8008FC84(group, index, sub), as in HudTrail */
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

/* A Sprite2D that is drawn rotated by angle (radians) around its (x, y), w and h being the full size (fn_8002AE84). */
typedef struct HudRotSprite {
    /* 0x00 */ Sprite2D s;
    /* 0x3C */ f32 angle;
} HudRotSprite;

#endif /* GAME_HUD_FX_H */

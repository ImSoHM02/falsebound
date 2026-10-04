/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * Callees from game/gxstate.c (0x8009F10C-0x800A1FB8): the 2D render layer,
 * a shadow of the GX state plus the "quad" draw primitive fn_800A0C3C.
 */
#ifndef GAME_GXSTATE_H
#define GAME_GXSTATE_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <game/card.h>

/* Colour of a quad vertex layer followed by its texture coordinate (0x0C bytes). */
typedef struct DrawQuadTex {
    /* 0x00 */ GXColor color; /* 0x80 per channel is neutral */
    /* 0x04 */ f32 u;
    /* 0x08 */ f32 v;
} DrawQuadTex;

/* Texture coordinate of the second corner (0x08 bytes). */
typedef struct DrawQuadUV {
    /* 0x00 */ f32 u;
    /* 0x04 */ f32 v;
} DrawQuadUV;

/*
 * Textured screen-space rectangle that the 2D layer draws (fn_800A0C3C), built
 * on the caller's stack. The layout is only fixed for the textured variant
 * with flags bit 11 set (the one used by every caller found so far);
 * fn_800A0C3C reads other layouts from the same bytes when other flag bits are
 * set (the first word selects the vertex layout, so the struct is really a
 * variable-length record). The first word is a bit field set by assignment
 * (the compiler emits one rlwimi/stb per member), most significant member
 * first. Confidence: high for offsets and widths (identical set-up code in
 * main, fn_8009DB5C, fn_8009DD88, fn_8009FB84 and fn_8009FCE8), medium for
 * the meanings.
 */
typedef struct DrawQuad {
    /* 0x00 */ u32 tag : 8;      /* 0x48 from main, 0x30 from the scene helpers (draw order / owner id) */
    /* 0x00 */ u32 layers : 2;   /* number of colour layers minus one, 1 = two layers */
    /* 0x00 */ u32 extra : 2;    /* number of additional texture layers, 0 */
    /* 0x00 */ u32 flags : 20;   /* low nibble 7 = quad, bit 11 textured, bit 18 (0x40000) and 0x4000 used by callers */
    /* 0x04 */ u32 unk4;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u32 unkC;         /* 0x9D9DB from main, 0x99B from the scene helpers */
    /* 0x10 */ DrawQuadTex tex0; /* colour and (u0, v0) */
    /* 0x1C */ f32 x0;           /* top-left corner, screen space (HUD camera: 640 x 480 centred on the origin) */
    /* 0x20 */ f32 y0;
    /* 0x24 */ f32 z0;
    /* 0x28 */ DrawQuadUV uv1;   /* (u1, v1) */
    /* 0x30 */ f32 x1;           /* bottom-right corner */
    /* 0x34 */ f32 y1;
    /* 0x38 */ f32 z1;
    /* 0x3C */ u32 unk3C[3];     /* not touched by the quad variant; main's stack slots are 0x48 apart */
} ATTRIBUTE_ALIGN(8) DrawQuad;     /* size 0x48, 8-aligned on the stack */
GAME_STATIC_ASSERT(assert_sizeof_DrawQuad, sizeof(DrawQuad) == 0x48);
GAME_STATIC_ASSERT(assert_DrawQuad_tex0, GAME_OFFSETOF(DrawQuad, tex0) == 0x10);
GAME_STATIC_ASSERT(assert_DrawQuad_x0, GAME_OFFSETOF(DrawQuad, x0) == 0x1C);
GAME_STATIC_ASSERT(assert_DrawQuad_uv1, GAME_OFFSETOF(DrawQuad, uv1) == 0x28);
GAME_STATIC_ASSERT(assert_DrawQuad_x1, GAME_OFFSETOF(DrawQuad, x1) == 0x30);

/* 0x8009F69C: binds the snapshot texture (global at 0x801BC07C, see fn_8009F6CC) to the quad. */
void fn_8009F69C(DrawQuad* quad, int arg);
/* 0x8009F6CC: the snapshot texture object, NULL until one was allocated. */
void* fn_8009F6CC(void);
/* 0x8009F6DC: copies the frame buffer into the snapshot texture (GXCopyTex); returns 0 when there is no snapshot texture, else 1. */
int fn_8009F6DC(int arg0, int arg1);
/* 0x8009FAD4: sets the 3-bit field at bits 4..6 of quad->flags (0..7, the blend mode); returns 0 for an invalid quad or value. */
void fn_8009FAD4(DrawQuad* quad, int mode);
/* 0x8009FB84: draws a rectangle (a debug option); a NULL color uses the default colour. */
int fn_8009FB84(GXColor* color, f32 arg1, f32 arg2);
/* 0x8009FCE8: draws a full-screen quad of the given colour (the debug overlay); arg0 is passed on to fn_8009FA6C. */
int fn_8009FCE8(int arg0, GXColor color);
/* 0x800A0C3C: the quad draw primitive: reads quad->flags to pick the layout and calls the GX vertex writers. */
void fn_800A0C3C(DrawQuad* quad);
void fn_800A1A44(int arg); /* ends a 2D layer pass; a non-zero argument first runs fn_800A1940 on the pass state (0x801BC08C) */
void fn_800A1E80(int arg); /* begins a 2D layer pass; a non-zero argument first rewinds the command buffer (game_arena_base + 0xC0000) */

#endif /* GAME_GXSTATE_H */

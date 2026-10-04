/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The 2D / immediate-mode render layer (src/game/gxstate.c): EFB copy
 * textures, the packed "prim" descriptors the HUD code builds on the stack and
 * hands to fn_800A0C3C, and the shadow copy of the GX state that avoids
 * redundant GX calls.
 */
#ifndef GAME_GXSTATE_H
#define GAME_GXSTATE_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>

/*
 * TEV combiner inputs of one stage (colour a..d, alpha a..d) packed in 32
 * bits, the layout of the entries of the table at 0x800EC934. Colour inputs
 * are GXTevColorArg (0xA = GX_CC_RASC), alpha inputs GXTevAlphaArg
 * (5 = GX_CA_RASA). Returned by value in r3.
 */
typedef struct GameTevIn {
    u32 c_op : 2; /* GXTevOp of the colour stage */
    u32 c_a : 4;
    u32 c_b : 4;
    u32 c_c : 4;
    u32 c_d : 4;
    u32 a_op : 2; /* GXTevOp of the alpha stage */
    u32 a_a : 3;
    u32 a_b : 3;
    u32 a_c : 3;
    u32 a_d : 3;
} GameTevIn; /* size 4 */

/* Packed blend mode (GXSetBlendMode inputs), the entries of the table at 0x800EC928. */
typedef struct GameBlend {
    u8 type : 4; /* GXBlendMode */
    u8 src : 4;  /* GXBlendFactor */
    u8 dst : 4;  /* GXBlendFactor */
    u8 op : 4;   /* GXLogicOp */
} GameBlend;     /* size 2 */

/*
 * Header of an EFB copy texture buffer. The pixel data follows at +0x40.
 * Allocated by fn_8009F350 (game_alloc); the HUD keeps four of them in
 * lbl_801BC07C: [0] the main copy target, [1..3] scratch targets (RGB565,
 * Z16 and RGB5A3, all 640x480 when created with fn_8009F404).
 */
typedef struct GameTexImage {
    /* 0x00 */ u16 height;
    /* 0x02 */ u16 width;
    /* 0x04 */ u32 format; /* GXTexFmt */
    /* 0x08 */ void* pixels;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 mip_lo; /* GXSetTexCopyDst mipmap flag is (mip_lo != mip_hi) */
    /* 0x22 */ u8 mip_hi;
} GameTexImage;

typedef struct GameTexBuf {
    /* 0x00 */ GameTexImage* image; /* &this->img */
    /* 0x04 */ u32 unk4;
    /* 0x08 */ GameTexImage img;
} GameTexBuf; /* size 0x40 + pixel data */

/*
 * Immediate-mode primitive descriptor ("prim"): the HUD builds one on the
 * stack (header plus a data area that grows with the vertex count) and
 * hands it to fn_800A0C3C, which sets up the GX state from the flag bits and
 * emits the vertices. All the flag bits live in a 20 bit field.
 *
 * flags (bit numbers are LSB = 0):
 *   0..3   primitive type: index into the GX primitive table (0 points,
 *          1 lines, 2 line strip, 3 triangles, 4 strip, 5 fan, 6 quads),
 *          7 = axis-aligned rectangle (two corners), 0xF = empty/invalid
 *   4..6   position matrix index (fn_8009FAD4)
 *   7      one colour per vertex (otherwise a single colour)
 *   8..10  TEV stage mode id (fn_8009F7DC, bits 0x2700 are rewritten there)
 *   11     textured
 *   12     blend mode present (fn_8009F9EC)
 *   13     texture bound (set by fn_8009F7DC)
 *   14     copy the EFB into texture slot 3 before drawing
 *   15     extra texture layers present (see tex_layers)
 *   16, 18 depth mode bits (fn_8009FF10)
 * Data area at +0x10: positions (12 bytes each), colours (4 bytes, one or
 * one per vertex), texture coordinates (8 bytes each, when textured), then
 * the GfxPrimTex block. vtx_prog is a stream of nibbles, lowest first:
 * 0xB colour, 0xD texture coordinate, 0x9 position (emits a vertex), 0 ends.
 */
typedef struct GfxPrim {
    /* 0x00 */ u32 tag : 8; /* size of the whole prim in bytes (header + data) */
    u32 count_m1 : 2;       /* vertex count - 1 */
    u32 tex_layers : 2;     /* extra texture layers (0..2) */
    u32 flags : 20;
    /* 0x04 */ struct GfxPrim* next; /* next prim of the same ordering table bucket */
    /* 0x08 */ u64 vtx_prog;
} GfxPrim; /* size 0x10, the data area follows */

#define GFX_PRIM_DATA(p) ((u8*)((p) + 1))

typedef struct GfxUV {
    f32 u, v;
} GfxUV;

typedef struct GfxPos {
    f32 x, y, z;
} GfxPos;

/* Default colour and texture coordinates the HUD helpers fall back to (read-only objects in .rodata). */
typedef struct GfxDefaults {
    GXColor color;
    GfxUV uv0;
    GfxUV uv1;
} GfxDefaults; /* size 0x14 */

/* A textured rectangle prim as the helpers build it: header, colour, then (uv, corner) twice. */
typedef struct GfxQuadPrim {
    GfxPrim hdr;
    GXColor color;
    GfxUV uv0;
    GfxPos p0;
    GfxUV uv1;
    GfxPos p1;
} GfxQuadPrim; /* size 0x40 */

/* An untextured rectangle prim: header, colour, two corners. */
typedef struct GfxRectPrim {
    GfxPrim hdr;
    GXColor color;
    GfxPos p0;
    GfxPos p1;
} GfxRectPrim; /* size 0x30 */

typedef struct GameSwap {
    u8 r : 4;
    u8 g : 4;
    u8 b : 4;
    u8 a : 4;
} GameSwap; /* TEV swap table entry (GXSetTevSwapModeTable channels), size 2 */

typedef struct GfxNib {
    u8 hi : 4;
    u8 lo : 4;
} GfxNib;

/* Block that follows the texture coordinates inside GfxPrim.data. */
typedef struct GfxPrimTex {
    /* 0x00 */ GameBlend blend;
    /* 0x02 */ GfxNib nib0;
    /* 0x03 */ GfxNib nib1;
    /* 0x04 */ GameTexBuf* tex;
} GfxPrimTex;

/*
 * Ordering table the HUD submits prims to: 1 << shift buckets of 8 bytes.
 * Every bucket starts like an empty prim (header word with type 0xF, then
 * the next pointer); the buckets are chained from the highest index down to
 * index 0 and a sentinel (next = -1) sits in front of bucket 0, so a walk
 * from the last bucket visits the prims of the highest bucket first.
 */
typedef struct GfxBucket {
    u32 hdr;
    GfxPrim* next;
} GfxBucket;

typedef struct GfxOT {
    /* 0x00 */ GfxBucket* buckets;
    /* 0x04 */ s32 shift;
    /* 0x08 */ u32 unk8;
} GfxOT; /* size 0xC, one instance at 0x801BC08C */

/* A deferred call recorded in the command list (prim type 9): fn(arg) runs when the list is flushed. */
typedef struct GfxCmd {
    GfxPrim hdr;
    void (*fn)(u32);
    u32 arg;
} GfxCmd; /* size 0x18 */

/* The matrices the HUD layer shadows (0x801BBD74, 0x308 bytes). */
typedef struct GfxState {
    /* 0x000 */ Mtx pos[8];
    /* 0x180 */ Mtx tex[8];
    /* 0x300 */ u8 pos_mode;
    /* 0x301 */ u8 tex_mode;
    /* 0x304 */ s32 in_3d; /* non-zero while HSD state code ran since the last 2D draw */
} GfxState;               /* size 0x308 */

s32 fn_8009F43C(GfxPrim* prim, s32 slot, u32 mode, u32 a, u32 b, u32 c, u32 d);
s32 fn_8009F4A0(GfxPrim* prim, s32 slot, u32 arg);
GameTexBuf* fn_8009F4EC(s32 slot);
s32 fn_8009F69C(GfxPrim* prim, u32 arg);
s32 fn_8009F774(GfxPrim* prim, s32 n);
s32 fn_8009F7DC(GfxPrim* prim, GameTexBuf* tex, u32 mode, u32 a, u32 b, u32 c, u32 d);
s32 fn_8009F914(GfxPrim* prim, GameTexBuf* tex, u32 arg);

#endif /* GAME_GXSTATE_H */

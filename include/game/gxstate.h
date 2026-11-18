/*
 * Yu-Gi-Oh! The Falsebound Kingdom (USA, GYFEA4) decompilation.
 *
 * Original work for this project: types recovered from the game's own code
 * (docs/game-structs.md lists the evidence for every structure). No game data
 * is reproduced here, only layouts, offsets and field meanings.
 *
 * The 2D / immediate-mode render layer (src/game/gxstate.c). It holds EFB copy
 * textures and the packed "prim" descriptors the HUD code builds on the stack
 * and hands to gfx_draw_prim. It also keeps a shadow copy of the GX state that
 * avoids redundant GX calls.
 */
#ifndef GAME_GXSTATE_H
#define GAME_GXSTATE_H

#include <dolphin/types.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <game/card.h>

/*
 * TEV combiner inputs of one stage (colour a..d, alpha a..d) packed in 32
 * bits, the layout of the entries of the table at 0x800EC934. Colour inputs
 * are GXTevColorArg (0xA = GX_CC_RASC), alpha inputs GXTevAlphaArg
 * (5 = GX_CA_RASA). Returned by value.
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
 * Allocated by tex_buf_alloc (game_alloc); the HUD keeps four of them in
 * g_efb_tex_slots: [0] the main copy target, [1..3] scratch targets (RGB565,
 * Z16 and RGB5A3, all 640x480 when created with tex_buf_alloc_screen).
 */
typedef struct GameTexImage {
    /* 0x00 */ u16 height;
    /* 0x02 */ u16 width;
    /* 0x04 */ u32 format; /* GXTexFmt */
    /* 0x08 */ void* pixels;
    /* 0x0C */ u32 wrap_s;     /* GXTexWrapMode; the layout is TplImage's (asset_path.h): asset_bind_texture binds a
                                  GameTexBuf as a TplDescriptor */
    /* 0x10 */ u32 wrap_t;
    /* 0x14 */ u32 min_filter; /* GXTexFilter */
    /* 0x18 */ u32 mag_filter;
    /* 0x1C */ f32 lod_bias;
    /* 0x20 */ u8 edge_lod;
    /* 0x21 */ u8 mip_lo; /* GXSetTexCopyDst mipmap flag is (mip_lo != mip_hi) */
    /* 0x22 */ u8 mip_hi;
} GameTexImage;

typedef struct GameTexBuf {
    /* 0x00 */ GameTexImage* image; /* &this->img */
    /* 0x04 */ u32 clut;  /* TplDescriptor.clut: 0, EFB copies have no palette */
    /* 0x08 */ GameTexImage img;
} GameTexBuf; /* size 0x40 + pixel data */

#ifdef TARGET_PC
/* PC: pointer slots in the prim stream are 32-bit handles; links are offsets from game_arena_base (GFX_LINK_*). */
typedef u32 GfxLink;
#define GFX_LINK_NULL 0u
#define GFX_LINK_END 0xFFFFFFFFu
#define GFX_LINK_BIAS 8u
/* PC: a texture slot in the stream is an index (plus one, 0 = none) into a per-frame table of host pointers. */
typedef u32 GfxTexRef;

#endif
/*
 * Immediate-mode primitive descriptor ("prim"). The HUD builds one on the
 * stack (header plus a data area that grows with the vertex count) and
 * hands it to gfx_draw_prim. That sets up the GX state from the flag bits and
 * emits the vertices. All the flag bits live in a 20 bit field.
 *
 * flags (bit numbers are LSB = 0):
 *   0..3   primitive type: index into the GX primitive table (0 points,
 *          1 lines, 2 line strip, 3 triangles, 4 strip, 5 fan, 6 quads),
 *          7 = axis-aligned rectangle (two corners), 0xF = empty/invalid
 *   4..6   position matrix index (prim_set_mtx)
 *   7      one colour per vertex (otherwise a single colour)
 *   8..10  TEV stage mode id (prim_set_tex, bits 0x2700 are rewritten there)
 *   11     textured
 *   12     blend mode present (prim_set_blend)
 *   13     texture bound (set by prim_set_tex)
 *   14     copy the EFB into texture slot 3 before drawing
 *   15     extra texture layers present (see tex_layers)
 *   16, 18 depth mode bits (gxcache_z_mode)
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
#ifdef TARGET_PC
    /* 0x04 */ GfxLink next; /* PC build: 32-bit handle */
#else
    /* 0x04 */ struct GfxPrim* next; /* next prim of the same ordering table bucket */
#endif
    /* 0x08 */ u64 vtx_prog;
} GfxPrim; /* size 0x10, the data area follows */

#define GFX_PRIM_DATA(p) ((u8*)((p) + 1))

/* Primitive types (GfxPrim.flags bits 0..3) and the flag bits the draw code sets with them. */
#define GFX_PRIM_POINTS 0
#define GFX_PRIM_LINES 1
#define GFX_PRIM_LINE_STRIP 2
#define GFX_PRIM_TRIANGLES 3
#define GFX_PRIM_TRI_STRIP 4
#define GFX_PRIM_TRI_FAN 5
#define GFX_PRIM_QUADS 6
#define GFX_PRIM_RECT 7          /* axis-aligned rectangle given by two corners */
#define GFX_PRIM_GROUP 0xA       /* group header (gfx_group_begin_at) */
#define GFX_PRIM_EMPTY 0xF       /* empty or invalid prim */
#define GFX_PRIM_TYPE_MASK 0xF
#define GFX_PRIM_VTX_COLOR 0x80  /* one colour per vertex (otherwise one colour for the prim) */
#define GFX_PRIM_TEXTURED 0x800  /* texture coordinates and a GfxPrimTex block */
#define GFX_PRIM_BLEND 0x1000    /* a blend mode is set (prim_set_blend) */
#define GFX_PRIM_TEX_BOUND 0x2000 /* a texture is bound (prim_set_tex) */
#define GFX_PRIM_EFB_COPY 0x4000 /* copy the EFB into texture slot 3 before drawing */
#define GFX_PRIM_TEX_LAYERS 0x8000 /* extra texture layers follow (tex_layers) */
#define GFX_PRIM_Z_WRITE 0x10000 /* the prim writes depth */
#define GFX_PRIM_OVERLAY 0x20000 /* goes into the last two ordering table buckets, which other prims never reach */
#define GFX_PRIM_Z_ALWAYS 0x40000 /* depth test always passes: drawn over the 3D scene */

/*
 * Vertex programs (GfxPrim.vtx_prog) of the common prim shapes. COLOR_..._Xn: n vertices of their own
 * colour; ONE_COLOR_..._Xn: one colour for the prim, then n vertices. Each literal keeps the type the
 * draw code writes (int, or unsigned long long where the program needs more than 32 bits).
 */
#define GFX_VTX_PROG_COLOR_POS_X1 0x9B
#define GFX_VTX_PROG_COLOR_POS_X2 0x9B9B
#define GFX_VTX_PROG_COLOR_POS_X3 0x9B9B9B
#define GFX_VTX_PROG_COLOR_POS_X4 0x9B9B9B9Bull
#define GFX_VTX_PROG_COLOR_UV_POS_X3 0x9DB9DB9DBull
#define GFX_VTX_PROG_COLOR_UV_POS_X4 0x9DB9DB9DB9DBull
#define GFX_VTX_PROG_ONE_COLOR_POS_X2 0x99B
#define GFX_VTX_PROG_ONE_COLOR_POS_X3 0x999B
#define GFX_VTX_PROG_ONE_COLOR_POS_X4 0x9999Bull
#define GFX_VTX_PROG_ONE_COLOR_UV_POS_X2 0x9D9DB
#define GFX_VTX_PROG_ONE_COLOR_UV_POS_X4 0x9D9D9D9DBull

/*
 * Record sizes (GfxPrim.tag) of the prims with those vertex programs, as the draw code builds them:
 * header, vertex data and the texture block when textured, rounded up to 8 bytes. The one-vertex
 * COLOR_POS_X1 record also has room for a texture coordinate (FxPrim1).
 */
#define GFX_PRIM_SIZE_COLOR_POS_X1 0x28
#define GFX_PRIM_SIZE_COLOR_POS_X2 0x38
#define GFX_PRIM_SIZE_COLOR_POS_X3 0x48
#define GFX_PRIM_SIZE_COLOR_POS_X4 0x58
#define GFX_PRIM_SIZE_COLOR_UV_POS_X3 0x60
#define GFX_PRIM_SIZE_COLOR_UV_POS_X4 0x78
#define GFX_PRIM_SIZE_ONE_COLOR_POS_X2 0x30
#define GFX_PRIM_SIZE_ONE_COLOR_POS_X3 0x40
#define GFX_PRIM_SIZE_ONE_COLOR_POS_X4 0x48
#define GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2 0x48
#define GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4 0x70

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
#ifdef TARGET_PC
    /* 0x04 */ GfxTexRef tex; /* PC build: 32-bit handle */
#else
    /* 0x04 */ GameTexBuf* tex;
#endif
} GfxPrimTex;

/*
 * One extra texture layer of a prim: the texture, its TEV stage inputs and the
 * texture coordinates of the two corners (rectangle prims, 0x18 bytes). Prims
 * with more than two vertices lay the layers out with a stride of
 * 8 + 8 * vertex count (table at 0x800EC948) and one (u, v) per vertex.
 */
typedef struct GfxRectLayer {
#ifdef TARGET_PC
    /* 0x00 */ GfxTexRef tex; /* PC build: 32-bit handle */
#else
    /* 0x00 */ GameTexBuf* tex;
#endif
    /* 0x04 */ GameTevIn in;
    /* 0x08 */ GfxUV uv0;
    /* 0x10 */ GfxUV uv1;
} GfxRectLayer; /* size 0x18 */

/*
 * Ordering table the HUD submits prims to: 1 << shift buckets of 8 bytes.
 * Every bucket starts like an empty prim (header word with type 0xF, then
 * the next pointer). The buckets are chained from the highest index down to
 * index 0. A sentinel (next = -1) sits in front of bucket 0. So a walk
 * from the last bucket visits the prims of the highest bucket first.
 */
typedef struct GfxBucket {
    u32 hdr;
#ifdef TARGET_PC
    GfxLink next; /* PC build: 32-bit handle */
#else
    GfxPrim* next;
#endif
} GfxBucket;

typedef struct GfxOT {
    /* 0x00 */ GfxBucket* buckets;
    /* 0x04 */ s32 shift;
    /* 0x08 */ u32 unk8;
} GfxOT; /* size 0xC, one instance at 0x801BC08C */

#ifdef TARGET_PC
/* PC build: 32-bit handle. Defined in gxstate.c. */
GfxLink gfx_link_encode(const GfxPrim* prim);  /* NULL -> GFX_LINK_NULL; a prim must lie inside the arena */
GfxPrim* gfx_link_decode(GfxLink link);        /* GFX_LINK_NULL -> NULL; GFX_LINK_END is not a prim */
GfxTexRef gfx_tex_ref(const void* tex);        /* intern a texture pointer for the frame; NULL -> 0 */
GameTexBuf* gfx_tex_deref(GfxTexRef ref);      /* 0 or an unknown reference -> NULL */
void gfx_tex_table_reset(void);                /* frame begin (gfx_begin_frame with init): the buffer is rewound */

#endif
/* A deferred call recorded in the command list (prim type 9): fn(arg) runs when the list is flushed. */
typedef struct GfxCmd {
    GfxPrim hdr;
    void (*fn)(uintptr_t);
    uintptr_t arg; /* an integer or a pointer (model_draw_queued_cb) */
} GfxCmd; /* size 0x18 */

/* The matrices the HUD layer shadows (0x801BBD74, 0x308 bytes). */
typedef struct GfxState {
    /* 0x000 */ Mtx pos[8];
    /* 0x180 */ Mtx tex[8];
    /* 0x300 */ u8 pos_mode;
    /* 0x301 */ u8 tex_mode;
    /* 0x304 */ s32 in_3d; /* non-zero while HSD state code ran since the last 2D draw */
} GfxState;               /* size 0x308 */

/* Shadow-cached GX setters (the cache lives in 0x801BBD38..0x801BBD74): a negative argument restores the default. */
void gfx_set_z_mode(s32 mode);               /* gxcache_z_mode */
void gxcache_z_mode(s32 mode);               /* depth mode: bit 0 update, bit 1 no test */
void gxcache_dst_alpha(s32 enable, s32 alpha);  /* GXSetDstAlpha */
void gfx_set_dither(s32 dither);             /* gxcache_dither */
void gxcache_dither(s32 dither);
void gxcache_point_size(s32 size, s32 offs);     /* GXSetPointSize */
void gfx_set_line_width(s32 width, s32 offs);    /* gxcache_line_width */
void gxcache_line_width(s32 width, s32 offs);    /* GXSetLineWidth */
void gfx_cmd_alpha_update(uintptr_t alpha);        /* gxcache_alpha_update */
void gxcache_alpha_update(s32 alpha);              /* GXSetAlphaUpdate */
void gfx_cmd_color_update(uintptr_t color);        /* gxcache_color_update */
void gxcache_color_update(s32 color);              /* GXSetColorUpdate */
void gxcache_tev_swap_mode(s32 stage, s32 ras, s32 tex); /* GXSetTevSwapMode */
void gxcache_tev_swap_table(s32 table, GameSwap* sel);    /* GXSetTevSwapModeTable, NULL = identity */
void gxcache_blend_mode(GameBlend* blend);       /* GXSetBlendMode, NULL = entry 1 of the blend table */
void gxcache_alpha_compare(s32 mode);               /* bit 0 alpha test (> 0), bit 1 early z off */
void gxcache_tev_order(s32 stage, s32 coord, s32 map); /* TEV order + tex coord gen, -1 = none */
void gfx_set_tex_coord_gen(GXTexCoordID coord, GXTexGenType type, GXTexGenSrc src, u32 mtx);
void gxcache_tev_stage(s32 stage, GameTevIn* in);      /* TEV stage inputs, NULL = vertex colour only */
void gxcache_tex_count(s32 count);              /* number of textures: tex coord vtx descs, TEV stages, tex gens */
void gxcache_current_mtx(s32 mtx);                /* GXSetCurrentMtx via the pos matrix id table */
void gxcache_chan_mat_color(GXColor* color);         /* GXSetChanMatColor, NULL = default */
void gxcache_vtx_color(s32 vtxColor);           /* vertex colour on/off (vtx desc and channel control) */

/* Command buffer / ordering table (record and replay). */
u8* gfx_cmd_line_width_record(u8* cursor, s16 width, s16 offs, GfxOT* ot, u32 prio);
void gfx_queue_line_width(s16 width, s16 offs, GfxOT* ot, u32 prio);
u8* gfx_cmd_alpha_update_record(u8* cursor, u32 alpha, GfxOT* ot, u32 prio);
void gfx_queue_alpha_update(u32 alpha, GfxOT* ot, u32 prio);
u8* gfx_cmd_color_update_record(u8* cursor, u32 color, GfxOT* ot, u32 prio);
void gfx_queue_color_update(u32 color, GfxOT* ot, u32 prio);
u8* gfx_cmd_tex_capture_record(u8* cursor, s32 slot, GfxOT* ot, u32 prio);
void gfx_queue_tex_capture(s32 slot, GfxOT* ot, u32 prio);
u8* gfx_group_end_at(u8* cursor, GfxPrim* prim, GfxOT* ot, u32 prio);
void gfx_group_end(GfxPrim* prim, GfxOT* ot, u32 prio);
u8* gfx_group_begin_at(u8* cursor);
u8* gfx_group_begin(void);
/* copy a prim into the buffer at cursor and link it into ot; returns the new cursor */
u8* gfx_submit_at(u8* cursor, GfxPrim* prim, GfxOT* ot, u32 prio);
void gfx_submit(GfxPrim* prim, GfxOT* ot, u32 prio);            /* the usual submit call */
void gfx_draw_prim(GfxPrim* prim);                                  /* draw one prim */
void gfx_replay_node(GfxPrim* node);                                  /* replay one list node */
void gfx_replay_ot(GfxOT* ot);
GfxOT* gfx_get_ot(void);                                         /* &g_gfx_ot */
void gfx_ot_init(GfxOT* ot, GfxBucket* table, s32 shift);
void gfx_end_frame(s32 flush);
void gfx_invalidate_hsd_state(void);                                           /* HSD_StateInvalidate(-1) */
void gfx_set_2d_state(void);                                           /* put the 2D GX state in place */
/* frame begin; init != 0 also (re)creates the buffer and ordering table */
void gfx_begin_frame(s32 init);
s32 gfx_load_tex_mtx(s32 i, Mtx m, s32 load);                          /* shadow texture matrix i */
s32 gfx_load_pos_mtx(s32 i, Mtx m, s32 load);                          /* shadow position matrix i */
/* copies `words` 32-bit words, returns the end of dst */
u8* mem_copy_words(u8* dst, u8* src, u32 words);

GameTevIn game_tev_get_stage(s32 mode, s32 a, s32 b);
GameBlend game_blend_get(s32 mode);
void efb_tex_capture(GameTexBuf* buf, u8 clear, u8 sync);
void tex_buf_free(GameTexBuf* buf);
GameTexBuf* tex_buf_alloc(u32 format, u16 width, u16 height, u32 a, u32 b, u32 c, u32 d);
GameTexBuf* tex_buf_alloc_screen(u32 format);
s32 prim_set_slot_tex(GfxPrim* prim, s32 slot, u32 mode, u32 a, u32 b, u32 c, u32 d);
s32 prim_set_slot_tex_keep_mode(GfxPrim* prim, s32 slot, u32 arg);
GameTexBuf* tex_slot_get(s32 slot);
s32 tex_slot_capture(s32 slot, u8 clear, u8 sync);
void tex_slots_free_scratch(void);
s32 tex_slots_init_scratch(void);
s32 prim_set_main_tex(GfxPrim* prim, u32 arg);
GameTexBuf* tex_slot_main_get(void);
s32 tex_slot_main_capture(u8 clear, u8 sync);
s32 tex_slot_main_init(u32 format);
s32 prim_set_layers(GfxPrim* prim, s32 n);
s32 prim_set_tex(GfxPrim* prim, GameTexBuf* tex, u32 mode, u32 a, u32 b, u32 c, u32 d);
s32 prim_set_tex_keep_mode(GfxPrim* prim, GameTexBuf* tex, u32 mode);
s32 prim_set_blend(GfxPrim* prim, GameBlend* blend);
s32 prim_set_blend_mode(GfxPrim* prim, s32 mode);
s32 prim_set_mtx(GfxPrim* prim, s32 mtx);
s32 prim_set_flag_bits(GfxPrim* prim, s32 bits);
s32 gfx_draw_screen_copy(GXColor* color, f32 x, f32 y);
/* Full-screen overlay quad of the given colour (NULL selects the default colour). */
s32 gfx_draw_main_tex_fullscreen(s32 blend, GXColor* color);
void gfx_fill_backdrop(void);

/*
 * main.c's view of the textured rectangle prim (the same record as GfxQuadPrim,
 * with u32 halves of vtx_prog and the 8-aligned 0x48-byte stack slot main uses).
 * Kept because main() only matches with these field types.
 */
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
 * Textured screen-space rectangle that the 2D layer draws (gfx_draw_prim), built
 * on the caller's stack. The layout is only fixed for the textured variant
 * with flags bit 11 set (the one used by every caller found so far).
 * Gfx_draw_prim reads other layouts from the same bytes when other flag bits are
 * set (the first word selects the vertex layout, so the struct is really a
 * variable-length record). The first word is a bit field set by assignment
 * (the compiler writes each member separately), most significant member
 * first. The same set-up code is in main, pause_overlay_draw, disc_error_draw, gfx_draw_screen_copy and
 * gfx_draw_main_tex_fullscreen.
 */
typedef struct DrawQuad {
    /* 0x00 */ u32 tag : 8;      /* record size in bytes: 0x48 from main, 0x30 from the scene helpers */
    /* 0x00 */ u32 layers : 2;   /* number of colour layers minus one, 1 = two layers */
    /* 0x00 */ u32 extra : 2;    /* number of additional texture layers, 0 */
    /* 0x00 */ u32 flags : 20;   /* low nibble 7 = quad, bit 11 textured, bit 18 (0x40000) and 0x4000 used by callers */
    /* 0x04 */ u32 next;              /* link of the ordering table, 0 when built (GfxPrim.next) */
#ifdef TARGET_PC
    /* PC: vtx_prog is a u64 read by the host, low word first (the console stores the high word at 0x08) */
    /* 0x08 */ u32 vtx_prog_lo;         /* 0x9D9DB from main, 0x99B from the scene helpers */
    /* 0x0C */ u32 vtx_prog_hi;
#else
    /* 0x08 */ u32 vtx_prog_hi;
    /* 0x0C */ u32 vtx_prog_lo;         /* 0x9D9DB from main, 0x99B from the scene helpers */
#endif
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

#endif /* GAME_GXSTATE_H */

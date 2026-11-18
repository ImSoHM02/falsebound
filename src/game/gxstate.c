#include <dolphin/gx.h>
#include <game/gxstate.h>
#include <game/sys_init.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/state.h>
#include <game/asset_path.h>
#include <game/camera.h>
#ifdef TARGET_PC
#include <dolphin/os.h> /* PC build: 32-bit handle (OSPanic, OSReport) */
#endif

/* Development-build debug print, compiled out of the retail game: `if (c) GX_DPRINT((...));` leaves an empty
 * `if` behind. The retail binary keeps such remains elsewhere: map_draw_sel_panel's empty loop, the unread
 * dbg_format_flags buffer, the empty dbg_nop1-3 calls in main. Reconstructed: the original's macro name, message
 * and exact condition are unknown.
 * Matching shape: docs/hard-functions.md, prim_set_blend. */
#define GX_DPRINT(args)

/* Constant tables, in the order of the unit's .rodata (0x800EC928..). */
const GameBlend s_blend_modes[5] = { { 1, 4, 5, 0 }, { 1, 4, 1, 0 }, { 3, 1, 1, 0 }, { 1, 3, 0, 0 }, { 0, 0, 0, 0 } };
const GameTevIn s_tev_stage_inputs[5] = {
    { 0, 15, 8, 10, 15, 0, 7, 4, 5, 7 },
    { 0, 10, 8, 9, 15, 0, 7, 7, 7, 5 },
    { 0, 10, 12, 8, 15, 0, 7, 4, 5, 7 },
    { 0, 15, 15, 15, 8, 0, 7, 7, 7, 4 },
    { 0, 15, 15, 15, 10, 0, 7, 7, 7, 5 },
};

const u8 s_tex_layer_strides[5] = { 0x08, 0x10, 0x18, 0x20, 0x28 }; /* bytes of one extra texture layer, by vertex count */
const u32 s_gx_prim_types[7] = { 0xB8, 0xA8, 0xB0, 0x90, 0x98, 0xA0, 0x80 };
const u32 s_gx_pos_mtx_ids[8] = { 0, 3, 6, 9, 12, 15, 18, 21 };
const u32 s_gx_tex_mtx_ids[8] = { 30, 33, 36, 39, 42, 45, 48, 51 };
const GXColor s_gx_default_mat_color = { 0, 0, 0, 0 };
const GXColor s_backdrop_color = { 0, 0, 0, 0 };
const GXColor s_fullscreen_tex_color = { 0x80, 0x80, 0x80, 0x40 };
const GfxUV s_fullscreen_tex_uv0 = { 0.0f, 0.0f };
const GfxUV s_fullscreen_tex_uv1 = { 1.0f, 1.0f };
const GXColor s_screen_copy_color = { 0x80, 0x80, 0x80, 0x40 };
const GfxUV s_screen_copy_uv0 = { 0.0f, 0.0f };
const GfxUV s_screen_copy_uv1 = { 1.0f, 1.0f };
const GXColor s_gx_copy_clear_color = { 0, 0, 0, 0 };

/* Functions of this unit used before their definition. */
void gfx_draw_prim(GfxPrim* prim);
void gxcache_z_mode(s32 mode);
void gxcache_dither(s32 dither);
void gxcache_line_width(s32 width, s32 offs);
void gxcache_alpha_update(s32 alpha);
void gxcache_color_update(s32 color);
void gfx_set_tex_coord_gen(GXTexCoordID coord, GXTexGenType type, GXTexGenSrc src, u32 mtx);
u8* gfx_submit_at(u8* cursor, GfxPrim* prim, GfxOT* ot, u32 prio);
u8* mem_copy_halfwords(u8* dst, u8* src, u32 halfwords);
void gfx_invalidate_hsd_state(void);
void gfx_set_2d_state(void);
f32 (*gfx_get_tex_mtx(s32 i))[4];
u8* mem_copy_words(u8* dst, u8* src, u32 words);
f32 (*gfx_get_pos_mtx(s32 i))[4];
#ifdef TARGET_PC
static void gfx_tex_missing(int layer); /* PC build: 32-bit handle */
#endif

/* Shadow copies of GX state. */
u8 g_gxcache_vtx_color;
u8 g_gxcache_current_mtx;
u8 g_gxcache_tex_count;
u8 g_gxcache_color_update;
u8 g_gxcache_alpha_update;
u8 g_gxcache_dither;
u8 g_gxcache_dst_alpha_enable;
u8 g_gxcache_dst_alpha;
u8 g_gxcache_z_mode;
u8 g_gxcache_alpha_compare;
u8 g_gxcache_line_width;
u8 g_gxcache_point_size;
GameBlend g_gxcache_blend;
u8 g_gxcache_swap_tex[4];
u8 g_gxcache_swap_ras[4];
GameSwap g_gxcache_swap_table[4];
u8 g_gxcache_tex_map[4];
u8 g_gxcache_tex_coord[4];
GameTevIn g_gxcache_tev_in[4];
GXColor g_gxcache_mat_color;
GfxState g_gfx_state;

/* Initialised data. */
u8 gxcache_line_offs = 5;
u8 gxcache_point_offs = 5;

/* Bss of the unit. */
GameTexBuf* g_efb_tex_slots[4];
GfxOT g_gfx_ot;

/*
 * The original unit has an earlier function that the linker stripped. It
 * references the state caches in address order, which is what lays out .bss
 * (objects are placed in order of first use). Kept here so the layout matches.
 * Extend it with every further cache object of the unit (g_gxcache_tex_map ..
 * g_gfx_state) before g_efb_tex_slots is first used.
 */
void gxstate_bss_order(void)
{
    g_gxcache_vtx_color = 0;
    g_gxcache_current_mtx = 0;
    g_gxcache_tex_count = 0;
    g_gxcache_color_update = 0;
    g_gxcache_alpha_update = 0;
    g_gxcache_dither = 0;
    g_gxcache_dst_alpha_enable = 0;
    g_gxcache_dst_alpha = 0;
    g_gxcache_z_mode = 0;
    g_gxcache_alpha_compare = 0;
    g_gxcache_line_width = 0;
    g_gxcache_point_size = 0;
    g_gxcache_blend.type = 0;
    g_gxcache_swap_tex[0] = 0;
    g_gxcache_swap_ras[0] = 0;
    g_gxcache_swap_table[0].r = 0;
    g_gxcache_tex_map[0] = 0;
    g_gxcache_tex_coord[0] = 0;
    g_gxcache_tev_in[0].c_op = 0;
    g_gxcache_mat_color.r = 0;
    g_gfx_state.pos_mode = 0;
}

/* TEV stage inputs of preset `mode` (0..4, else 4); `a` and `b` replace colour input 10 and alpha input 5 by 0. */
GameTevIn game_tev_get_stage(s32 mode, s32 a, s32 b)
{
    GameTevIn inputs;

    if (mode < 0 || mode >= 5) {
        mode = 4;
    }
    inputs = s_tev_stage_inputs[mode];
    if (a != 0) {
        if (inputs.c_a == 10) {
            inputs.c_a = 0;
        }
        if (inputs.c_b == 10) {
            inputs.c_b = 0;
        }
        if (inputs.c_c == 10) {
            inputs.c_c = 0;
        }
        if (inputs.c_d == 10) {
            inputs.c_d = 0;
        }
    }
    if (b != 0) {
        if (inputs.a_a == 5) {
            inputs.a_a = 0;
        }
        if (inputs.a_b == 5) {
            inputs.a_b = 0;
        }
        if (inputs.a_c == 5) {
            inputs.a_c = 0;
        }
        if (inputs.a_d == 5) {
            inputs.a_d = 0;
        }
    }
    return inputs;
}

/* Blend preset `mode` (0..4, anything else 4). */
GameBlend game_blend_get(s32 mode)
{
    if (mode < 0 || mode >= 5) {
        mode = 4;
    }
    return s_blend_modes[mode];
}

/* EFB copy into a texture buffer of its size and format, optional EFB clear; `sync` waits and flushes the tex cache. */
void efb_tex_capture(GameTexBuf* buf, u8 clear, u8 sync)
{
    u8* pix = (u8*)buf + 0x40;
    GameTexImage* img = buf->image;
    u32 format;
    u16 width;
    u16 height;
    u8 mipmap = 1;

    format = img->format;
    width = img->width;
    height = img->height;
    if (img->mip_lo == img->mip_hi) {
        mipmap = 0;
    }
    GXSetCopyClear(s_gx_copy_clear_color, 0xFFFFFF);
    GXSetCopyFilter(0, NULL, 0, NULL);
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, format, mipmap);
    GXCopyTex(pix, clear);
    if (sync != 0) {
        GXPixModeSync();
        GXInvalidateTexAll();
    }
}

/* Frees a texture buffer. */
void tex_buf_free(GameTexBuf* buf)
{
    game_free(buf);
}

/* Allocates a texture buffer: a 0x40-byte header, then the pixels. a..d are the wrap modes and filters. */
GameTexBuf* tex_buf_alloc(u32 format, u16 width, u16 height, u32 a, u32 b, u32 c, u32 d)
{
    /* The header (sizeof(GameTexBuf) is 0x38 with 64-bit pointers) still fits in the 0x40 before the pixels. */
    GameTexBuf* buf = game_alloc(GXGetTexBufferSize(width, height, format, 0, 0) + 0x40);

    if (buf != NULL) {
        GameTexImage* img = &buf->img;
        img->width = width;
        img->height = height;
        img->format = format;
        img->pixels = (u8*)buf + 0x40;
        img->wrap_s = a;
        img->wrap_t = b;
        img->min_filter = c;
        img->mag_filter = d;
        img->lod_bias = 0.0f;
        img->edge_lod = 0;
        img->mip_lo = 0;
        img->mip_hi = 0;
        buf->image = img;
        buf->clut = 0;
    }
    return buf;
}

/* Allocates a 640 by 480 texture buffer. */
GameTexBuf* tex_buf_alloc_screen(u32 format)
{
    return tex_buf_alloc(format, 640, 480, 0, 0, 0, 0);
}

/* Textures a prim with texture slot `slot` (see prim_set_tex). */
s32 prim_set_slot_tex(GfxPrim* prim, s32 slot, u32 mode, u32 a, u32 b, u32 c, u32 d)
{
    return prim_set_tex(prim, tex_slot_get(slot), mode, a, b, c, d);
}

/* Textures a prim with texture slot `slot`, keeping the texture's own wrap and filter settings. */
s32 prim_set_slot_tex_keep_mode(GfxPrim* prim, s32 slot, u32 arg)
{
    return prim_set_tex_keep_mode(prim, tex_slot_get(slot), arg);
}

/* Texture slot 0..3: 0 the main screen copy, 1..3 the scratch copies; NULL when out of range. */
GameTexBuf* tex_slot_get(s32 slot)
{
    if (slot < 0 || slot >= 4) {
        return NULL;
    }
    return g_efb_tex_slots[slot];
}

/* Copies the EFB into a texture slot. Returns 0 when the slot is empty. */
s32 tex_slot_capture(s32 slot, u8 clear, u8 sync)
{
    GameTexBuf* buf = tex_slot_get(slot);

    if (buf == NULL) {
        return 0;
    }
    efb_tex_capture(buf, clear, sync);
    return 1;
}

/* Frees the scratch texture slots 1..3. */
void tex_slots_free_scratch(void)
{
    if (g_efb_tex_slots[1] != NULL) {
        tex_buf_free(g_efb_tex_slots[1]);
        g_efb_tex_slots[1] = NULL;
    }
    if (g_efb_tex_slots[2] != NULL) {
        tex_buf_free(g_efb_tex_slots[2]);
        g_efb_tex_slots[2] = NULL;
    }
    if (g_efb_tex_slots[3] != NULL) {
        tex_buf_free(g_efb_tex_slots[3]);
        g_efb_tex_slots[3] = NULL;
    }
}

/* Allocates the three scratch screen copies (slots 1..3), all or none; 0 when they exist already or memory runs out. */
s32 tex_slots_init_scratch(void)
{
    s32 ok = 0;

    if (g_efb_tex_slots[1] != NULL) {
        return 0;
    }
    g_efb_tex_slots[1] = tex_buf_alloc_screen(4);
    if (g_efb_tex_slots[1] != NULL) {
        g_efb_tex_slots[2] = tex_buf_alloc_screen(0x13);
        if (g_efb_tex_slots[2] != NULL) {
            g_efb_tex_slots[3] = tex_buf_alloc_screen(5);
            if (g_efb_tex_slots[3] != NULL) {
                ok = 1;
                goto done;
            }
        }
    }
    tex_slots_free_scratch();
done:
    return ok;
}

/* Textures a prim with the main screen copy (slot 0). */
s32 prim_set_main_tex(GfxPrim* prim, u32 arg)
{
    return prim_set_tex_keep_mode(prim, g_efb_tex_slots[0], arg);
}

/* The main screen copy (slot 0). */
GameTexBuf* tex_slot_main_get(void)
{
    return g_efb_tex_slots[0];
}

/* Copies the EFB into the main screen copy. Returns 0 when it does not exist. */
s32 tex_slot_main_capture(u8 clear, u8 sync)
{
    if (g_efb_tex_slots[0] == NULL) {
        return 0;
    }
    efb_tex_capture(g_efb_tex_slots[0], clear, sync);
    return 1;
}

/* Allocates the main screen copy in a texture format. Returns 0 when it exists already. */
s32 tex_slot_main_init(u32 format)
{
    if (g_efb_tex_slots[0] != NULL) {
        return 0;
    }
    g_efb_tex_slots[0] = tex_buf_alloc_screen(format);
    return g_efb_tex_slots[0] != NULL;
}

/* Sets the texture layer count (0..2) of a multi-layer textured prim. */
s32 prim_set_layers(GfxPrim* prim, s32 n)
{
    u32 flags = prim->flags;

    if ((flags & GFX_PRIM_TYPE_MASK) == GFX_PRIM_EMPTY) {
        return 0;
    }
    if (!(flags & GFX_PRIM_TEXTURED)) {
        return 0;
    }
    if (!(flags & GFX_PRIM_TEX_LAYERS)) {
        return 0;
    }
    if (n < 0 || n >= 3) {
        return 0;
    }
    prim->tex_layers = n;
    return 1;
}

/* Textures a prim (texture mode, wrap and filter nibbles a..d); 0 for an empty or untextured prim or a NULL texture. */
s32 prim_set_tex(GfxPrim* prim, GameTexBuf* tex, u32 mode, u32 a, u32 b, u32 c, u32 d)
{
    u32 tm;
    u8* data = GFX_PRIM_DATA(prim);
    u32 flags = prim->flags;
    u32 count = prim->count_m1 + 1;
    int hc = (flags >> 7) & 1;
    u8* q;
    tm = flags & GFX_PRIM_TEXTURED;
    q = data + count * 12 + (hc ? count : 1) * 4 + (((flags >> 11) & 1) ? count : 0) * 8 + 2;
    if ((flags & GFX_PRIM_TYPE_MASK) == GFX_PRIM_EMPTY) {
        return 0;
    }
    if (!tm) {
        return 0;
    }
    if (tex == NULL) {
        return 0;
    }
    ((GfxNib*)q)[0].hi = a;
    ((GfxNib*)q)[0].lo = b;
    ((GfxNib*)q)[1].hi = c;
    ((GfxNib*)q)[1].lo = d;
#ifdef TARGET_PC
    /* PC build: 32-bit handle */
    *(GfxTexRef*)(q + 2) = gfx_tex_ref(tex);
#else
    *(GameTexBuf**)(q + 2) = tex;
#endif
    prim->flags &= ~0x2700;
    prim->flags |= (mode << 8) | GFX_PRIM_TEX_BOUND;
    if (flags & GFX_PRIM_TEX_LAYERS) {
        prim->tex_layers = 0;
    }
    return 1;
}

/* Textures a prim, keeping the wrap and filter nibbles. */
s32 prim_set_tex_keep_mode(GfxPrim* prim, GameTexBuf* tex, u32 mode)
{
    u32 tm;
    u8* data = GFX_PRIM_DATA(prim);
    u32 flags = prim->flags;
    u32 count = prim->count_m1 + 1;
    int hc = (flags >> 7) & 1;
    u8* q;
    tm = flags & GFX_PRIM_TEXTURED;
    q = data + count * 12 + (hc ? count : 1) * 4 + (((flags >> 11) & 1) ? count : 0) * 8 + 4;
    if ((flags & GFX_PRIM_TYPE_MASK) == GFX_PRIM_EMPTY) {
        return 0;
    }
    if (!tm) {
        return 0;
    }
    if (tex == NULL) {
        return 0;
    }
#ifdef TARGET_PC
    /* PC build: 32-bit handle */
    *(GfxTexRef*)q = gfx_tex_ref(tex);
#else
    *(GameTexBuf**)q = tex;
#endif
    prim->flags &= ~0x2700;
    prim->flags |= mode << 8;
    if (flags & GFX_PRIM_TEX_LAYERS) {
        prim->tex_layers = 0;
    }
    return 1;
}

/* Stores a blend mode in a prim and turns blending on for it. */
s32 prim_set_blend(GfxPrim* prim, GameBlend* blend)
{
    u8* data = GFX_PRIM_DATA(prim);
    u32 flags = prim->flags;
    u32 count = prim->count_m1 + 1;
    int hc = (flags >> 7) & 1;
    u32 size;
    u32 off;
    u32 tex_count;

    tex_count = ((flags >> 11) & 1) ? count : 0;
    size = (hc ? count : 1) * 4 + count * 12;
    if (count < 1 || count > 4) GX_DPRINT(("prim_set_blend: bad vertex count %d\n", count));
    off = size + tex_count * 8;
    if ((flags & GFX_PRIM_TYPE_MASK) == GFX_PRIM_EMPTY) {
        return 0;
    }
    prim->flags |= GFX_PRIM_BLEND;
    *(GameBlend*)(data + off) = *blend;
    return 1;
}

/* Sets a blend preset on a prim; mode 4 turns blending off. */
s32 prim_set_blend_mode(GfxPrim* prim, s32 mode)
{
    if (mode == 4) {
        prim->flags &= ~GFX_PRIM_BLEND;
        return 1;
    } else {
        GameBlend blend = game_blend_get(mode);
        return prim_set_blend(prim, &blend);
    }
}

/* Position matrix 0..7 of a prim (gfx_begin_frame loads 0 camera view, 1 identity for view space, 2 screen flip). */
s32 prim_set_mtx(GfxPrim* prim, s32 mtx)
{
    u32 flags = prim->flags;

    if ((flags & GFX_PRIM_TYPE_MASK) == GFX_PRIM_EMPTY) {
        return 0;
    }
    if (mtx < 0 || mtx >= 8) {
        return 0;
    }
    prim->flags &= ~0x70;
    prim->flags |= mtx << 4;
    return 1;
}

/* Sets flag bits of a prim; a negative value clears the bits 0xF7000. */
s32 prim_set_flag_bits(GfxPrim* prim, s32 bits)
{
    if ((prim->flags & GFX_PRIM_TYPE_MASK) == GFX_PRIM_EMPTY) {
        return 0;
    }
    if (bits < 0) {
        prim->flags &= ~0xF7000;
    } else {
        prim->flags |= bits;
    }
    return 1;
}

/* Draws the screen copy in texture slot 3 full screen, shifted by (x, y); a NULL colour takes the default. */
s32 gfx_draw_screen_copy(GXColor* color, f32 x, f32 y)
{
    struct {
        GfxQuadPrim q;
        u8 tail[0x10];
    } w;

    if (color == NULL) {
        color = (GXColor*)&s_screen_copy_color;
    }
    w.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    w.q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    w.q.hdr.count_m1 = 1;
    w.q.hdr.tex_layers = 0;
    w.q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
#ifdef TARGET_PC
    w.q.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    w.q.hdr.next = NULL;
#endif
    w.q.hdr.flags |= GFX_PRIM_EFB_COPY;
    prim_set_blend_mode(&w.q.hdr, 0);
    prim_set_slot_tex_keep_mode(&w.q.hdr, 3, 0);
    prim_set_mtx(&w.q.hdr, 2);
    {
        f32 z = cam_hud_depth(0);
        w.q.color = *color;
        w.q.uv0 = s_screen_copy_uv0;
        w.q.p0.x = -320.0f + x;
        w.q.p0.y = -240.0f + y;
        w.q.p0.z = z;
        w.q.uv1 = s_screen_copy_uv1;
        w.q.p1.x = 320.0f + x;
        w.q.p1.y = 240.0f + y;
        w.q.p1.z = z;
    }
    gfx_draw_prim(&w.q.hdr);
    return 1;
}

/* Draws the main screen copy over the whole screen with a blend preset. Returns 0 when it does not exist. */
s32 gfx_draw_main_tex_fullscreen(s32 blend, GXColor* color)
{
#ifdef TARGET_PC
    /* PC: the textured quad is 0x44 bytes (texture reference at 0x40); the console's 0x40-byte local puts that store
     * in the frame padding. Room for the whole prim, as in gfx_draw_screen_copy. */
    struct {
        GfxQuadPrim q;
        u8 tail[0x10];
    } w;
#define q w.q
#else
    GfxQuadPrim q;
#endif

    if (tex_slot_main_get() == NULL) {
        return 0;
    }
    if (color == NULL) {
        color = (GXColor*)&s_fullscreen_tex_color;
    }
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    q.hdr.next = NULL;
#endif
    prim_set_blend_mode(&q.hdr, blend);
    prim_set_main_tex(&q.hdr, 0);
    prim_set_mtx(&q.hdr, 2);
    {
        f32 z = cam_hud_depth(8);
        q.color = *color;
        q.uv0 = s_fullscreen_tex_uv0;
        q.p0.x = -320.0f;
        q.p0.y = -240.0f;
        q.p0.z = z;
        q.uv1 = s_fullscreen_tex_uv1;
        q.p1.x = 320.0f;
        q.p1.y = 240.0f;
        q.p1.z = z;
    }
    gfx_draw_prim(&q.hdr);
#ifdef TARGET_PC
#undef q
#endif
    return 1;
}

/* Fills the screen with the backdrop colour. */
void gfx_fill_backdrop(void)
{
    GfxRectPrim q;
    f32 w = 8282.59f;
    f32 h = 6211.943f;
    f32 z = 16383.999f;

    q.hdr.flags = GFX_PRIM_RECT;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X2;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X2;
    q.hdr.flags |= GFX_PRIM_Z_ALWAYS | GFX_PRIM_Z_WRITE;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    q.hdr.next = NULL;
#endif
    prim_set_mtx(&q.hdr, 2);
    q.color = s_backdrop_color;
    q.p0.x = -w;
    q.p0.y = -h;
    q.p0.z = z;
    q.p1.x = w;
    q.p1.y = h;
    q.p1.z = z;
    gfx_draw_prim(&q.hdr);
}

/* Sets the depth mode through the cache. */
void gfx_set_z_mode(s32 mode)
{
    gxcache_z_mode(mode);
}

/* Cached depth mode: bit 0 update, bit 1 no test, negative resets. gxcache_* below also skip unchanged values. */
void gxcache_z_mode(s32 mode)
{
    if (g_gxcache_z_mode != mode) {
        u32 update;

        if (mode < 0) {
            mode = 0;
        }
        update = mode & 1;
        GXSetZMode(1, (mode & 2) ? GX_ALWAYS : GX_LEQUAL, update);
        g_gxcache_z_mode = mode;
    }
}

/* Destination alpha, cached. */
void gxcache_dst_alpha(s32 enable, s32 alpha)
{
    if (g_gxcache_dst_alpha_enable != enable || g_gxcache_dst_alpha != alpha) {
        if (enable < 0) {
            enable = 0;
        }
        if (alpha < 0) {
            alpha = 0;
        }
        GXSetDstAlpha(enable, alpha);
        g_gxcache_dst_alpha_enable = enable;
        g_gxcache_dst_alpha = alpha;
    }
}

/* Sets dithering through the cache. */
void gfx_set_dither(s32 dither)
{
    gxcache_dither(dither);
}

/* Dithering, cached. */
void gxcache_dither(s32 dither)
{
    if (g_gxcache_dither != dither) {
        if (dither < 0) {
            dither = 1;
        }
        GXSetDither(dither);
        g_gxcache_dither = dither;
    }
}

/* Point size, cached. */
void gxcache_point_size(s32 size, s32 offs)
{
    if (g_gxcache_point_size != size || gxcache_point_offs != offs) {
        if (size < 0) {
            size = 8;
        }
        if (offs < 0) {
            offs = 5;
        }
        GXSetPointSize(size, offs);
        g_gxcache_point_size = size;
        gxcache_point_offs = offs;
    }
}

/* Sets the line width through the cache. */
void gfx_set_line_width(s32 width, s32 offs)
{
    gxcache_line_width(width, offs);
}

/* Line width, cached. */
void gxcache_line_width(s32 width, s32 offs)
{
    if (g_gxcache_line_width != width || gxcache_line_offs != offs) {
        if (width < 0) {
            width = 6;
        }
        if (offs < 0) {
            offs = 5;
        }
        GXSetLineWidth(width, offs);
        g_gxcache_line_width = width;
        gxcache_line_offs = offs;
    }
}

/* Queued command: sets the line width packed as offs << 16 | width. */
void gfx_cmd_line_width(uintptr_t packed)
{
    gxcache_line_width((s16)(packed & 0xFFFF), (s16)(packed >> 16));
}

/* Records a line width command in the command buffer and the ordering table; the record functions below do likewise. */
u8* gfx_cmd_line_width_record(u8* cursor, s16 width, s16 offs, GfxOT* ot, u32 prio)
{
    GfxCmd cmd;

    if (cursor + 0x18 > game_arena_base + 0xC0000) {
        return cursor;
    }
    cmd.hdr.flags = 9;
    cmd.hdr.tag = 0x18;
    cmd.hdr.count_m1 = 0;
    cmd.hdr.tex_layers = 0;
    cmd.hdr.vtx_prog = 0;
#ifdef TARGET_PC
    cmd.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = gfx_cmd_line_width;
    cmd.arg = (offs << 16) | width;
    return gfx_submit_at(game_cmdbuf_get_cursor(), &cmd.hdr, ot, prio);
}

/* Queues a line width change at a priority of the ordering table. */
void gfx_queue_line_width(s16 width, s16 offs, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(gfx_cmd_line_width_record(game_cmdbuf_get_cursor(), width, offs, ot, prio));
}

/* Queued command: alpha update. */
void gfx_cmd_alpha_update(uintptr_t alpha)
{
    gxcache_alpha_update(alpha);
}

/* Alpha update, cached. */
void gxcache_alpha_update(s32 alpha)
{
    if (g_gxcache_alpha_update != alpha) {
        if (alpha < 0) {
            alpha = 0;
        }
        GXSetAlphaUpdate(alpha);
        g_gxcache_alpha_update = alpha;
    }
}

/* Records an alpha update command. */
u8* gfx_cmd_alpha_update_record(u8* cursor, u32 alpha, GfxOT* ot, u32 prio)
{
    GfxCmd cmd;

    if (cursor + 0x18 > game_arena_base + 0xC0000) {
        return cursor;
    }
    cmd.hdr.flags = 9;
    cmd.hdr.count_m1 = 0;
    cmd.hdr.tex_layers = 0;
    cmd.hdr.tag = 0x18;
    cmd.hdr.vtx_prog = 0;
#ifdef TARGET_PC
    cmd.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = gfx_cmd_alpha_update;
    cmd.arg = alpha;
    return gfx_submit_at(game_cmdbuf_get_cursor(), &cmd.hdr, ot, prio);
}

/* Queues an alpha update change. */
void gfx_queue_alpha_update(u32 alpha, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(gfx_cmd_alpha_update_record(game_cmdbuf_get_cursor(), alpha, ot, prio));
}

/* Queued command: colour update. */
void gfx_cmd_color_update(uintptr_t color)
{
    gxcache_color_update(color);
}

/* Colour update, cached. */
void gxcache_color_update(s32 color)
{
    if (g_gxcache_color_update != color) {
        if (color < 0) {
            color = 1;
        }
        GXSetColorUpdate(color);
        g_gxcache_color_update = color;
    }
}

/* Records a colour update command. */
u8* gfx_cmd_color_update_record(u8* cursor, u32 color, GfxOT* ot, u32 prio)
{
    GfxCmd cmd;

    if (cursor + 0x18 > game_arena_base + 0xC0000) {
        return cursor;
    }
    cmd.hdr.flags = 9;
    cmd.hdr.count_m1 = 0;
    cmd.hdr.tex_layers = 0;
    cmd.hdr.tag = 0x18;
    cmd.hdr.vtx_prog = 0;
#ifdef TARGET_PC
    cmd.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = gfx_cmd_color_update;
    cmd.arg = color;
    return gfx_submit_at(game_cmdbuf_get_cursor(), &cmd.hdr, ot, prio);
}

/* Queues a colour update change. */
void gfx_queue_color_update(u32 color, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(gfx_cmd_color_update_record(game_cmdbuf_get_cursor(), color, ot, prio));
}

/* TEV swap mode of a stage, cached; negative takes the stage's own table. */
void gxcache_tev_swap_mode(s32 stage, s32 ras, s32 tex)
{
    if (g_gxcache_swap_ras[stage] != ras || g_gxcache_swap_tex[stage] != tex) {
        if (ras < 0) {
            ras = stage;
        }
        if (tex < 0) {
            tex = stage;
        }
        GXSetTevSwapMode(stage, ras, tex);
        g_gxcache_swap_ras[stage] = ras;
        g_gxcache_swap_tex[stage] = tex;
    }
}

/* TEV swap table, cached; NULL is the identity. */
void gxcache_tev_swap_table(s32 table, GameSwap* sel)
{
    GameSwap* cache = &g_gxcache_swap_table[table];

    if (sel != NULL) {
        if (*(u32*)cache == *(u32*)sel) {
            return;
        }
        *cache = *sel;
    } else {
        cache->r = 0;
        cache->g = 1;
        cache->b = 2;
        cache->a = 3;
    }
    GXSetTevSwapModeTable(table, cache->r, cache->g, cache->b, cache->a);
}

/* Queued command: copies the EFB into a texture slot. */
void gfx_cmd_tex_capture(uintptr_t slot)
{
    tex_slot_capture(slot, 0, 1);
}

/* Records an EFB copy into texture slot 0..3. */
u8* gfx_cmd_tex_capture_record(u8* cursor, s32 slot, GfxOT* ot, u32 prio)
{
    GfxCmd cmd;

    if (slot < 0 || slot >= 4) {
        return cursor;
    }
    if (cursor + 0x18 > game_arena_base + 0xC0000) {
        return cursor;
    }
    cmd.hdr.flags = 9;
    cmd.hdr.count_m1 = 0;
    cmd.hdr.tex_layers = 0;
    cmd.hdr.tag = 0x18;
    cmd.hdr.vtx_prog = 0;
#ifdef TARGET_PC
    cmd.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = gfx_cmd_tex_capture;
    cmd.arg = slot;
    return gfx_submit_at(game_cmdbuf_get_cursor(), &cmd.hdr, ot, prio);
}

/* Queues an EFB copy into a texture slot. */
void gfx_queue_tex_capture(s32 slot, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(gfx_cmd_tex_capture_record(game_cmdbuf_get_cursor(), slot, ot, prio));
}

/* Closes a group: links it into the ordering table at prio and writes the end marker. */
u8* gfx_group_end_at(u8* cursor, GfxPrim* prim, GfxOT* ot, u32 prio)
{
    GfxPrim* empty = (GfxPrim*)cursor;

    if (cursor + 0x10 > game_arena_base + 0xC0000) {
        return cursor;
    }
    if (ot != NULL) {
        s32 n = 1 << ot->shift;
        u32 off;

        if (prio == 0xFFFFFFFF) {
            prio = n - 3;
        } else if (prio > n - 4) {
            prio = n - 4;
        }
        off = prio * 8 + 4;
#ifdef TARGET_PC
        /* PC build: 32-bit handle */
        prim->next = *(GfxLink*)((u8*)ot->buckets + off);
        *(GfxLink*)((u8*)ot->buckets + off) = gfx_link_encode(prim);
#else
        prim->next = *(GfxPrim**)((u8*)ot->buckets + off);
        *(GfxPrim**)((u8*)ot->buckets + off) = prim;
#endif
    }
    empty->flags = GFX_PRIM_EMPTY;
    empty->tag = 0;
    empty->count_m1 = 0;
    empty->tex_layers = 0;
    empty->vtx_prog = 0;
#ifdef TARGET_PC
    empty->next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    empty->next = NULL;
#endif
    return GFX_PRIM_DATA(empty);
}

/* Closes the group started by gfx_group_begin. */
void gfx_group_end(GfxPrim* prim, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(gfx_group_end_at(game_cmdbuf_get_cursor(), prim, ot, prio));
}

/* Writes a group header; prims submitted after it without an ordering table belong to the group. */
u8* gfx_group_begin_at(u8* cursor)
{
    GfxPrim* p = (GfxPrim*)cursor;

    if (cursor + 0x20 > game_arena_base + 0xC0000) {
        return cursor;
    }
    p->flags = GFX_PRIM_EMPTY;
    p->tag = 0;
    p->count_m1 = 0;
    p->tex_layers = 0;
    p->vtx_prog = 0;
#ifdef TARGET_PC
    p->next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    p->next = NULL;
#endif
    p->flags = GFX_PRIM_GROUP;
    return GFX_PRIM_DATA(p);
}

/* Starts a group in the command buffer. Returns its header for gfx_group_end. */
u8* gfx_group_begin(void)
{
    u8* cursor = game_cmdbuf_get_cursor();

    game_cmdbuf_set_cursor(gfx_group_begin_at(cursor));
    return cursor;
}

/* Copies a prim into the command buffer at cursor and links it into a bucket of the ordering table (flag 0x20000: the two overlay buckets). Returns the new cursor. */
u8* gfx_submit_at(u8* cursor, GfxPrim* prim, GfxOT* ot, u32 prio)
{
    GfxPrim* dst = (GfxPrim*)cursor;
    u32 size;
    u32 flags = prim->flags;

    size = prim->tag;
#ifdef TARGET_PC
    /* PC build: 32-bit handle. A GfxCmd (type 8, 9) holds host pointers: 0x20 bytes, not the 0x18 of its tag. */
    if ((flags & 0xE) == 8) {
        size = sizeof(GfxCmd);
    }
#endif
    if ((flags & GFX_PRIM_TYPE_MASK) == GFX_PRIM_EMPTY) {
        return cursor;
    }
    if (cursor + size > game_arena_base + 0xC0000) {
        return cursor;
    }
    cursor = mem_copy_halfwords(cursor, (u8*)prim, (size & 0xFE) >> 1);
#ifdef TARGET_PC
    if ((flags & 0xE) == 8) {
        dst->tag = size; /* the list walk (gfx_replay_node, type 0xA) steps by the stored tag */
    }
#endif
    if (ot != NULL) {
        s32 n = 1 << ot->shift;
        u32 off;

        if (flags & GFX_PRIM_OVERLAY) {
            if (prio == 0xFFFFFFFF) {
                prio = n - 1;
            } else {
                prio = n - 2;
            }
        } else {
            if (prio == 0xFFFFFFFF) {
                prio = n - 3;
            } else if (prio > n - 4) {
                prio = n - 4;
            }
        }
        off = prio * 8 + 4;
#ifdef TARGET_PC
        /* PC build: 32-bit handle */
        dst->next = *(GfxLink*)((u8*)ot->buckets + off);
        *(GfxLink*)((u8*)ot->buckets + off) = gfx_link_encode(dst);
#else
        dst->next = *(GfxPrim**)((u8*)ot->buckets + off);
        *(GfxPrim**)((u8*)ot->buckets + off) = dst;
#endif
    }
    return cursor;
}

/* Copies n halfwords. Returns the end of dst. */
u8* mem_copy_halfwords(u8* dst, u8* src, u32 n)
{
    u16* dst16 = (u16*)dst;
    u16* src16 = (u16*)src;
    while (n--) {
        *dst16++ = *src16++;
    }
    return (u8*)dst16;
}

/* Copies a prim into the command buffer and links it into the ordering table. */
void gfx_submit(GfxPrim* prim, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(gfx_submit_at(game_cmdbuf_get_cursor(), prim, ot, prio));
}

/*
 * Draw one prim. The compiler emits the out-of-line copies of the SDK's GXColor4u8,
 * GXEnd, GXTexCoord2f32 and GXPosition3f32 right after it.
 */
void gfx_draw_prim(GfxPrim* prim)
{
    int hc;
    int tm;
    u8* data;
    u32 count;
    u64 prog = prim->vtx_prog;
    u8* extra = NULL;
    u32 type;
    s32 zfmt = 0;
    u8* cur;
    u32 stride = 0;
    s32 layers;
    int ntex;
    u8* col;
    int ext;
    u8* uv;
    u32 flags;

    flags = prim->flags;
    type = flags & GFX_PRIM_TYPE_MASK;
    count = prim->count_m1 + 1;
    hc = (flags >> 7) & 1;
    tm = (flags >> 11) & 1;
    ext = (flags >> 15) & 1;
    data = GFX_PRIM_DATA(prim);
    layers = 0;
    col = NULL;
    uv = NULL;
    if (type != 0xF) {
        if (flags & GFX_PRIM_EFB_COPY) {
            tex_slot_capture(3, 0, 1);
        }
        if (hc) {
            gxcache_vtx_color(1);
        } else {
            gxcache_vtx_color(0);
            gxcache_chan_mat_color((GXColor*)data);
        }
        gxcache_current_mtx((flags >> 4) & 7);
        gxcache_z_mode(((flags & GFX_PRIM_Z_ALWAYS) ? 2 : 0) | ((flags >> 16) & 1));
        if (tm) {
            int tidx;
            int i;
            u8* p;
            GameTexBuf* tex;
            GameTexImage* img;
            GameTevIn* tev;
            GfxNib* nib = (GfxNib*)(data + count * 12 + (hc ? count : 1) * 4 + (tm ? count : 0) * 8 + 2);
            s32 mtx;

            p = (u8*)(nib + 2);
            mtx = (flags >> 8) & 7;
#ifdef TARGET_PC
            /* PC build: 32-bit handle */
            tex = gfx_tex_deref(*(GfxTexRef*)p);
            img = (tex != NULL) ? tex->image : NULL;
            if (img == NULL) {
                gfx_tex_missing(0);
                return;
            }
#else
            tex = *(GameTexBuf**)p;
            img = tex->image;
#endif
            if (!(flags & GFX_PRIM_TEX_BOUND)) {
                nib = NULL;
            }
            if (img->format & 0x10) {
                zfmt = 1;
            }
            tidx = 0;
            if (zfmt) {
                tidx = 4;
            }
            tev = (GameTevIn*)&s_tev_stage_inputs[tidx];
            ntex = 1;
            if (ext) {
                layers = prim->tex_layers;
                if (layers > 0) {
                    extra = p + 4;
                    stride = s_tex_layer_strides[count];
                    ntex = layers + 1;
                }
            }
            gxcache_tex_count(ntex);
            asset_bind_texture((TplDescriptor*) tex, 0, (AssetTexMode*) nib);
            gxcache_tev_stage(0, tev);
            gxcache_tev_order(0, mtx, 0);
            cur = extra;
            for (i = 1; i < ntex; i++) {
#ifdef TARGET_PC
                {
                    GameTexBuf* ltex = gfx_tex_deref(*(GfxTexRef*)cur);

                    if (ltex == NULL) {
                        gfx_tex_missing(i);
                        return;
                    }
                    asset_bind_texture((TplDescriptor*) ltex, i, (AssetTexMode*) nib);
                }
#else
                asset_bind_texture((TplDescriptor*) *(GameTexBuf**)cur, i, (AssetTexMode*) nib);
#endif
                gxcache_tev_stage(i, (GameTevIn*)(cur + 4));
                gxcache_tev_order(i, mtx, i);
                cur += stride;
            }
        } else {
            gxcache_tex_count(0);
            gxcache_tev_stage(0, (GameTevIn*)&s_tev_stage_inputs[4]);
            gxcache_tev_order(0, 0xFF, 0xFF);
        }
        if (flags & GFX_PRIM_BLEND) {
            u32 cb = tm ? count : 0;
            u32 ca = hc ? count : 1;

            gxcache_alpha_compare(3);
            gxcache_blend_mode((GameBlend*)(data + count * 12 + ca * 4 + cb * 8));
        } else {
            gxcache_alpha_compare(zfmt ? 2 : 0);
            gxcache_blend_mode((GameBlend*)&s_blend_modes[4]);
        }
        if (type == 7) {
            if (tm) {
                /* The extra texture layers of a rectangle: one (u, v) per corner and layer. The last corner walks
                 * `base` itself. */
                GfxQuadPrim* rect = (GfxQuadPrim*)prim;
                GfxRectLayer* base;
                GfxRectLayer* l;

                base = (extra != NULL) ? (GfxRectLayer*)extra : NULL;
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(rect->p0.x, rect->p0.y, rect->p0.z);
                GXTexCoord2f32(rect->uv0.u, rect->uv0.v);
                {
                    int k;

                    l = base;
                    for (k = 0; k < layers; l++, k++) {
                        GXTexCoord2f32(l->uv0.u, l->uv0.v);
                    }
                }
                GXPosition3f32(rect->p1.x, rect->p0.y, rect->p1.z);
                GXTexCoord2f32(rect->uv1.u, rect->uv0.v);
                {
                    int k;

                    l = base;
                    for (k = 0; k < layers; l++, k++) {
                        GXTexCoord2f32(l->uv1.u, l->uv0.v);
                    }
                }
                GXPosition3f32(rect->p1.x, rect->p1.y, rect->p1.z);
                GXTexCoord2f32(rect->uv1.u, rect->uv1.v);
                {
                    int k;

                    l = base;
                    for (k = 0; k < layers; l++, k++) {
                        GXTexCoord2f32(l->uv1.u, l->uv1.v);
                    }
                }
                GXPosition3f32(rect->p0.x, rect->p1.y, rect->p1.z);
                GXTexCoord2f32(rect->uv0.u, rect->uv1.v);
                {
                    int k;

                    for (k = 0; k < layers; base++, k++) {
                        GXTexCoord2f32(base->uv0.u, base->uv1.v);
                    }
                }
                GXEnd();
            } else {
                GfxRectPrim* rect = (GfxRectPrim*)prim;

                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(rect->p0.x, rect->p0.y, rect->p0.z);
                GXPosition3f32(rect->p1.x, rect->p0.y, rect->p1.z);
                GXPosition3f32(rect->p1.x, rect->p1.y, rect->p1.z);
                GXPosition3f32(rect->p0.x, rect->p1.y, rect->p1.z);
                GXEnd();
            }
            return;
        }
        {
            u32 off = 0;

            GXBegin(s_gx_prim_types[type], GX_VTXFMT0, count);
            while ((prog & 0xF) != 0) {
                switch (prog & 0xF) {
                case 9: {
                    GfxPos* pos = (GfxPos*)data;
                    GXPosition3f32(pos->x, pos->y, pos->z);
                    if (hc) {
                        GXColor4u8(col[0], col[1], col[2], col[3]);
                    }
                    if (tm) {
                        GXTexCoord2f32(((GfxUV*)uv)->u, ((GfxUV*)uv)->v);
                        if (extra != NULL) {
                            int i;
                            u8* layer_uv = extra + 8 + off;

                            off += 8;
                            for (i = 0; i < layers; i++) {
                                GXTexCoord2f32(((GfxUV*)layer_uv)->u, ((GfxUV*)layer_uv)->v);
                                layer_uv += stride;
                            }
                        }
                    }
                    data += 12;
                    break;
                }
                case 0xB:
                    col = data;
                    data += 4;
                    break;
                case 0xD:
                    uv = data;
                    data += 8;
                    break;
                }
                prog >>= 4;
            }
            GXEnd();
        }
    }
}

/* Blend mode, cached; NULL is blend preset 1. */
void gxcache_blend_mode(GameBlend* blend)
{
    if (blend != NULL) {
        if (g_gxcache_blend.type == blend->type && g_gxcache_blend.src == blend->src && g_gxcache_blend.dst == blend->dst && g_gxcache_blend.op == blend->op) {
            return;
        }
        g_gxcache_blend = *blend;
    } else {
        g_gxcache_blend = s_blend_modes[1];
    }
    GXSetBlendMode(g_gxcache_blend.type, g_gxcache_blend.src, g_gxcache_blend.dst, g_gxcache_blend.op);
}

/* Alpha compare, cached: bit 0 alpha test, bit 1 early depth off. */
void gxcache_alpha_compare(s32 mode)
{
    if (g_gxcache_alpha_compare != mode) {
        u8 zloc;

        if (mode < 0) {
            mode = 0;
        }
        zloc = (mode >> 1) & 1;
        zloc ^= 1;
        GXSetZCompLoc(zloc);
        GXSetAlphaCompare((mode & 1) ? GX_GREATER : GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        g_gxcache_alpha_compare = mode;
    }
}

/* TEV order and texture coordinate generation of a stage, cached; -1 is none. */
void gxcache_tev_order(s32 stage, s32 coord, s32 map)
{
    if (g_gxcache_tex_coord[stage] != coord || g_gxcache_tex_map[stage] != map) {
        if (coord < 0) {
            coord = 0xFF;
        }
        if (map < 0) {
            map = 0xFF;
        }
        if (coord < 0xFF && map < 0xFF) {
            gfx_set_tex_coord_gen(stage, GX_TG_MTX2x4, GX_TG_TEX0 + stage, s_gx_tex_mtx_ids[coord]);
            GXSetTevOrder(stage, stage, map, GX_COLOR0A0);
        } else {
            GXSetTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        }
        g_gxcache_tex_coord[stage] = coord;
        g_gxcache_tex_map[stage] = map;
    }
}

/* GXSetTexCoordGen2 with the default normalisation and post matrix. */
void gfx_set_tex_coord_gen(GXTexCoordID coord, GXTexGenType type, GXTexGenSrc src, u32 mtx)
{
    GXSetTexCoordGen2(coord, type, src, mtx, 0, 0x7D);
}

/* TEV stage inputs, cached; NULL is vertex colour only. */
void gxcache_tev_stage(s32 stage, GameTevIn* in)
{
    GameTevIn* cache = &g_gxcache_tev_in[stage];
    s32 scale = 1;

    if (in != NULL) {
        if (*(u32*)cache == *(u32*)in) {
            return;
        }
        *cache = *in;
    } else {
        *cache = s_tev_stage_inputs[4];
    }
    if (stage != 0) {
        scale = 0;
    }
    GXSetTevColorOp(stage, cache->c_op, 0, scale, 1, 0);
    GXSetTevAlphaOp(stage, cache->a_op, 0, scale, 1, 0);
    GXSetTevColorIn(stage, cache->c_a, cache->c_b, cache->c_c, cache->c_d);
    GXSetTevAlphaIn(stage, cache->a_a, cache->a_b, cache->a_c, cache->a_d);
}

/* Texture count, cached: texture coordinate descriptors, TEV stages and texture generations. */
void gxcache_tex_count(s32 count)
{
    if (g_gxcache_tex_count != count) {
        s32 i;

        if (count < 0) {
            count = 0;
        }
        for (i = 0; i < count; i++) {
            GXSetVtxDesc(GX_VA_TEX0 + i, GX_DIRECT);
        }
        for (i = count; i < 4; i++) {
            GXSetVtxDesc(GX_VA_TEX0 + i, GX_NONE);
        }
        GXSetNumTevStages((count > 1) ? count : 1);
        GXSetNumTexGens(count);
        g_gxcache_tex_count = count;
    }
}

/* Current position matrix 0..7, cached. */
void gxcache_current_mtx(s32 mtx)
{
    if (g_gxcache_current_mtx != mtx) {
        if (mtx < 0) {
            mtx = 0;
        }
        GXSetCurrentMtx(s_gx_pos_mtx_ids[mtx]);
        g_gxcache_current_mtx = mtx;
    }
}

/* Channel material colour, cached; NULL is the default. */
void gxcache_chan_mat_color(GXColor* color)
{
    if (color != NULL) {
        if (color->r == g_gxcache_mat_color.r && color->g == g_gxcache_mat_color.g && color->b == g_gxcache_mat_color.b && color->a == g_gxcache_mat_color.a) {
            return;
        }
        g_gxcache_mat_color = *color;
    } else {
        g_gxcache_mat_color = s_gx_default_mat_color;
    }
    GXSetChanMatColor(GX_COLOR0A0, g_gxcache_mat_color);
}

/* Vertex colour on or off, cached. */
void gxcache_vtx_color(s32 vtxColor)
{
    if (g_gxcache_vtx_color != vtxColor) {
        if (vtxColor < 0) {
            vtxColor = 0;
        }
        GXSetVtxDesc(GX_VA_CLR0, vtxColor != 0);
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_REG, vtxColor != 0, 0, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_COLOR1A1, GX_DISABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
        g_gxcache_vtx_color = vtxColor;
    }
}

/* Replays one node of the ordering table: a group, a 3D command (HSD state), a 2D command or a prim, switching the GX state between 3D and 2D as needed. */
void gfx_replay_node(GfxPrim* node)
{
    GfxState* st = &g_gfx_state;
    GfxCmd* cmd;

    switch (node->flags & GFX_PRIM_TYPE_MASK) {
    case GFX_PRIM_GROUP: {
        GfxPrim* p = (GfxPrim*)GFX_PRIM_DATA(node);

        while (p->flags != GFX_PRIM_EMPTY) {
            gfx_replay_node(p);
            p = (GfxPrim*)((u8*)p + p->tag);
        }
        break;
    }
    case 8:
        cmd = (GfxCmd*)node;
        if (cmd->fn != NULL) {
            if (st->in_3d == 0) {
                gfx_invalidate_hsd_state();
                st->in_3d = 1;
            }
            cmd->fn(cmd->arg);
        }
        break;
    case 9:
        cmd = (GfxCmd*)node;
        if (cmd->fn != NULL) {
            if (st->in_3d != 0) {
                gfx_set_2d_state();
                st->in_3d = 0;
            }
            cmd->fn(cmd->arg);
        }
        break;
    case 0xF:
        break;
    default:
        if (st->in_3d != 0) {
            gfx_set_2d_state();
            st->in_3d = 0;
        }
        gfx_draw_prim(node);
        break;
    }
}

/* Replays the ordering table from the last bucket to the first. */
void gfx_replay_ot(GfxOT* ot)
{
    GfxPrim* node = (GfxPrim*)((u8*)ot->buckets + (((1 << ot->shift) - 1) << 3));
#ifdef TARGET_PC
    /* PC build: 32-bit handle */
    GfxLink next;

    do {
        next = node->next;
        gfx_replay_node(node);
        node = gfx_link_decode(next);
    } while (next != GFX_LINK_END);
#else
    GfxPrim* next;

    do {
        next = node->next;
        gfx_replay_node(node);
        node = next;
    } while (next != (GfxPrim*)-1);
#endif
}

/* The frame's ordering table. */
GfxOT* gfx_get_ot(void)
{
    return &g_gfx_ot;
}

/* Sets up an ordering table of 2^shift empty buckets linked in a chain. */
void gfx_ot_init(GfxOT* ot, GfxBucket* table, s32 shift)
{
    s32 n = 1 << shift;
    u8* entry;
    GfxPrim* p;

    ot->shift = shift;
    ot->buckets = table;
    entry = (u8*)table + ((n - 1) << 3);
    while (--n != 0) {
        p = (GfxPrim*)entry;
        p->flags = GFX_PRIM_EMPTY;
        p->tag = 0;
        p->count_m1 = 0;
        p->tex_layers = 0;
#ifdef TARGET_PC
        /* PC build: 32-bit handle */
        p->next = gfx_link_encode((GfxPrim*)(entry - 8));
#else
        p->next = (GfxPrim*)(entry - 8);
#endif
        entry -= 8;
    }
    p = (GfxPrim*)entry;
    p->flags = GFX_PRIM_EMPTY;
    p->tag = 0;
    p->count_m1 = 0;
    p->tex_layers = 0;
#ifdef TARGET_PC
    p->next = GFX_LINK_END; /* PC build: 32-bit handle */
#else
    p->next = (GfxPrim*)-1;
#endif
}

/* End of the frame's 2D layer: replays the ordering table when `flush` is set, then invalidates the HSD state. */
void gfx_end_frame(s32 flush)
{
    if (flush != 0) {
        gfx_replay_ot(&g_gfx_ot);
    }
    gfx_invalidate_hsd_state();
}

/* Invalidates the cached HSD GX state. */
void gfx_invalidate_hsd_state(void)
{
    HSD_StateInvalidate(-1);
}

/* Puts the GX state of the 2D layer in place and resets every gxstate cache. */
void gfx_set_2d_state(void)
{
    s32 i;

    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 4; i++) {
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0 + i, GX_TEX_ST, GX_F32, 0);
    }
    GXSetNumChans(1);
    gxcache_vtx_color(-1);
    gxcache_chan_mat_color(NULL);
    for (i = 0; i < 8; i++) {
        GXLoadPosMtxImm(gfx_get_pos_mtx(i), s_gx_pos_mtx_ids[i]);
    }
    for (i = 0; i < 8; i++) {
        GXLoadTexMtxImm(gfx_get_tex_mtx(i), s_gx_tex_mtx_ids[i], GX_MTX2x4);
    }
    gxcache_current_mtx(-1);
    gxcache_tex_count(-1);
    for (i = 0; i < 4; i++) {
        gxcache_tev_stage(i, NULL);
        gxcache_tev_order(i, -1, -1);
        gxcache_tev_swap_table(i, NULL);
    }
    for (i = 0; i < 4; i++) {
        gxcache_tev_swap_mode(i, -1, -1);
    }
    gxcache_color_update(-1);
    gxcache_alpha_update(-1);
    gxcache_dither(-1);
    gxcache_dst_alpha(-1, -1);
    gxcache_z_mode(-1);
    gxcache_alpha_compare(-1);
    gxcache_blend_mode(NULL);
    GXEnableTexOffsets(GX_TEXCOORD0, 1, 1);
    gxcache_line_width(-1, -1);
    gxcache_point_size(-1, -1);
}

f32 (*gfx_get_tex_mtx(s32 i))[4]
{
    GfxState* st = &g_gfx_state;

    if (i < 0 || i >= 8) {
        return NULL;
    }
    return st->tex[i];
}

/* Stores texture matrix i (0..7), loading it into GX when `load` is set. */
s32 gfx_load_tex_mtx(s32 i, Mtx m, s32 load)
{
    GfxState* st = &g_gfx_state;

    if (i < 0 || i >= 8) {
        return 0;
    }
    if (load != 0) {
        GXLoadTexMtxImm(m, s_gx_tex_mtx_ids[i], GX_MTX2x4);
    }
    mem_copy_words((u8*)st->tex[i], (u8*)m, 0xC);
    return 1;
}

/* Copies 32-bit words. Returns the end of dst. */
u8* mem_copy_words(u8* dst, u8* src, u32 words)
{
    u32* dst32 = (u32*)dst;
    u32* src32 = (u32*)src;

    while (words-- != 0) {
        *dst32++ = *src32++;
    }
    return (u8*)dst32;
}

f32 (*gfx_get_pos_mtx(s32 i))[4]
{
    GfxState* st = &g_gfx_state;

    if (i < 0 || i >= 8) {
        return NULL;
    }
    return st->pos[i];
}

/* Stores position matrix i (0..7), loading it into GX when `load` is set. */
s32 gfx_load_pos_mtx(s32 i, Mtx m, s32 load)
{
    GfxState* st = &g_gfx_state;

    if (i < 0 || i >= 8) {
        return 0;
    }
    if (load != 0) {
        GXLoadPosMtxImm(m, s_gx_pos_mtx_ids[i]);
    }
    mem_copy_words((u8*)st->pos[i], (u8*)m, 0xC);
    return 1;
}

/* Begins the frame's 2D layer: init (re)creates the command buffer and the 4096-bucket ordering table; then the texture maps are reset and the standard position and texture matrices stored. */
void gfx_begin_frame(s32 init)
{
    Mtx ident;
    Mtx flip;
    Mtx cam;
    s32 i;
    GfxState* st = &g_gfx_state;

    if (init != 0) {
        game_cmdbuf_init(game_arena_base, game_arena_base + 0xC0000);
        gfx_ot_init(&g_gfx_ot, (GfxBucket*)(game_arena_base + 0xC0000), 12);
#ifdef TARGET_PC
        gfx_tex_table_reset(); /* PC build: 32-bit handle */
#endif
    }
    asset_reset_tex_maps();
    i = 3;
    PSMTXIdentity(ident);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), cam);
    PSMTXIdentity(flip);
    flip[1][1] *= -1.0f;
    flip[2][2] *= -1.0f;
    gfx_load_pos_mtx(0, cam, 0);
    gfx_load_pos_mtx(1, ident, 0);
    gfx_load_pos_mtx(2, flip, 0);
    for (; i < 8; i++) {
        gfx_load_pos_mtx(i, ident, 0);
    }
    st->pos_mode = 3;
    for (i = 0; i < 8; i++) {
        gfx_load_tex_mtx(i, ident, 0);
    }
    st->tex_mode = 1;
    gfx_set_2d_state();
    st->in_3d = 0;
}
#ifdef TARGET_PC

/*
 * PC build: 32-bit handle.
 *
 * The records of the prim buffer keep the GameCube layout (the callers hard-code tags and offsets), so a
 * pointer slot in them is 32 bits wide. Links between prims are byte offsets from game_arena_base (every
 * linked prim lies in the 0xC0000-byte buffer or is an ordering table bucket after it). Texture slots are
 * indices into a small table that is emptied whenever the buffer is rewound.
 */
#define GFX_TEX_TABLE_SIZE 256

static void* gfx_tex_table[GFX_TEX_TABLE_SIZE];
static u32 gfx_tex_count;

/* PC build: a prim's 32-bit link, its offset in the arena; NULL is GFX_LINK_NULL. */
GfxLink gfx_link_encode(const GfxPrim* prim)
{
    uintptr_t off;

    if (prim == NULL) {
        return GFX_LINK_NULL;
    }
    off = (uintptr_t)prim - (uintptr_t)game_arena_base;
    if (off >= (uintptr_t)(GFX_LINK_END - GFX_LINK_BIAS)) {
        OSPanic(__FILE__, __LINE__, "gxstate: prim outside the arena cannot be linked");
    }
    return (GfxLink)off + GFX_LINK_BIAS;
}

/* PC build: the prim of a 32-bit link; GFX_LINK_NULL is NULL. */
GfxPrim* gfx_link_decode(GfxLink link)
{
    if (link == GFX_LINK_NULL || link == GFX_LINK_END) {
        return NULL;
    }
    return (GfxPrim*)(game_arena_base + (link - GFX_LINK_BIAS));
}

/* PC build: a 32-bit reference to a texture, interned for the frame; NULL is 0. */
GfxTexRef gfx_tex_ref(const void* tex)
{
    u32 i;

    if (tex == NULL) {
        return 0;
    }
    for (i = 0; i < gfx_tex_count; i++) {
        if (gfx_tex_table[i] == tex) {
            return i + 1;
        }
    }
    if (gfx_tex_count == GFX_TEX_TABLE_SIZE) {
        OSPanic(__FILE__, __LINE__, "gxstate: more than %d textures in one frame", GFX_TEX_TABLE_SIZE);
    }
    gfx_tex_table[gfx_tex_count] = (void*)tex;
    return ++gfx_tex_count;
}

/* PC build: the texture of a reference; 0 or an unknown reference is NULL. */
GameTexBuf* gfx_tex_deref(GfxTexRef ref)
{
    if (ref == 0 || ref > gfx_tex_count) {
        return NULL;
    }
    return (GameTexBuf*)gfx_tex_table[ref - 1];
}

/* PC build: empties the texture reference table at frame begin. */
void gfx_tex_table_reset(void)
{
    gfx_tex_count = 0;
}

/* A prim whose texture slot holds no valid handle (the texture was NULL when the slot was filled) is skipped. */
static void gfx_tex_missing(int layer)
{
    static int reported;

    if (reported < 8) {
        reported++;
        OSReport("gxstate: prim skipped, texture %d is not a valid handle\n", layer);
    }
}
#endif

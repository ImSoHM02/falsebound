/*
 * HUD drawing helpers (selection rectangles, dialog text block, analog clock,
 * icon sprites and icon-font text, window frames, palette helpers), see
 * ui.h.
 *
 * The functions are written in descending address order. The unit is built
 * with -inline off,deferred, which emits functions in reverse source order and
 * creates the local aggregate templates in source order (docs/matching-notes.md).
 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
/*
 * text_draw_codes (text.c) takes the colour, the code count and the codes first. ui_text_block_draw's calls evaluate
 * every float argument before the count (the count is loaded right before the call). So the console build sees it with
 * the floats first (the same argument registers either way), and the calls are written TEXT_CODES(color, x, y, sx, sy,
 * spacing, count, codes). The PC build uses text.h and TEXT_CODES puts the arguments back in the definition's order.
 * ui_text_block_draw is the only caller in this unit.
 */
#ifdef TARGET_PC
#include <game/text.h>
#define TEXT_CODES(color, x, y, sx, sy, sp, count, codes) text_draw_codes(color, count, codes, x, y, sx, sy, sp)
#else
#define text_draw_codes text_draw_codes_hdr
#include <game/text.h>
#undef text_draw_codes
int text_draw_codes(GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 spacing, int count, u16* codes);
#define TEXT_CODES text_draw_codes
#endif
#include <game/math.h>
/*
 * ui_draw_frame (defined below) takes the style and the colour first. ui_text_block_draw's calls evaluate every float
 * argument before the colour pointer, so the console build defines and calls it with the colour last. The argument
 * registers are the same either way, so other units' int-first declaration still fits the calling convention. The
 * calls are written FRAME_BOX(style, color, x, y, w, h); the PC build keeps the header's order.
 */
#ifdef TARGET_PC
#include <game/ui.h>
#define FRAME_BOX ui_draw_frame
#else
#define ui_draw_frame ui_draw_frame_hdr
#include <game/ui.h>
#undef ui_draw_frame
void ui_draw_frame(int style, f32 x, f32 y, f32 w, f32 h, GXColor* color);
#define FRAME_BOX(style, color, x, y, w, h) ui_draw_frame(style, x, y, w, h, color)
#endif

/*
 * Palette entries (RGB5A3 halfwords) inside a TPL's palette data. On the console a halfword store is the data's own
 * byte order. The PC build keeps texel and palette data in the disc's big-endian byte order for its GX layer. So
 * there these four functions store and read the entries as big-endian halfwords (the console expansion is the plain
 * store and load).
 */
#ifdef TARGET_PC
#define PAL_ENTRY(v) ((u16) (((u16) (v) >> 8) | ((u16) (v) << 8)))
#else
#define PAL_ENTRY(v) (v)
#endif

SelRectState ui_boxes;

/*
 * Shift-JIS hiragana and katakana, two bytes each, in the order of the cells of the icon font
 * (cell = byte offset / 2); ui_cells_format searches it for every double-byte character.
 */
static const u8 kana_sjis[] =
    "\x82\xA0\x82\xA2\x82\xA4\x82\xA6\x82\xA8\x83\x41\x83\x43\x83\x45"
    "\x83\x47\x83\x49\x82\xA9\x82\xAB\x82\xAD\x82\xAF\x82\xB1\x83\x4A"
    "\x83\x4C\x83\x4E\x83\x50\x83\x52\x82\xB3\x82\xB5\x82\xB7\x82\xB9"
    "\x82\xBB\x83\x54\x83\x56\x83\x58\x83\x5A\x83\x5C\x82\xBD\x82\xBF"
    "\x82\xC2\x82\xC4\x82\xC6\x83\x5E\x83\x60\x83\x63\x83\x65\x83\x67"
    "\x82\xC8\x82\xC9\x82\xCA\x82\xCB\x82\xCC\x83\x69\x83\x6A\x83\x6B"
    "\x83\x6C\x83\x6D\x82\xCD\x82\xD0\x82\xD3\x82\xD6\x82\xD9\x83\x6E"
    "\x83\x71\x83\x74\x83\x77\x83\x7A\x82\xDC\x82\xDD\x82\xDE\x82\xDF"
    "\x82\xE0\x83\x7D\x83\x7E\x83\x80\x83\x81\x83\x82\x82\xE2\x81\x40"
    "\x82\xE4\x81\x40\x82\xE6\x83\x84\x81\x40\x83\x86\x81\x40\x83\x88"
    "\x82\xE7\x82\xE8\x82\xE9\x82\xEA\x82\xEB\x83\x89\x83\x8A\x83\x8B"
    "\x83\x8C\x83\x8D\x82\xED\x81\x40\x82\xF0\x81\x40\x82\xF1\x83\x8F"
    "\x81\x40\x83\x92\x81\x40\x83\x93\x82\x9F\x82\xA1\x82\xA3\x82\xA5"
    "\x82\xA7\x83\x40\x83\x42\x83\x44\x83\x46\x83\x48\x82\xAA\x82\xAC"
    "\x82\xAE\x82\xB0\x82\xB2\x83\x4B\x83\x4D\x83\x4F\x83\x51\x83\x53"
    "\x82\xB4\x82\xB6\x82\xB8\x82\xBA\x82\xBC\x83\x55\x83\x57\x83\x59"
    "\x83\x5B\x83\x5D\x82\xBE\x82\xC0\x82\xC3\x82\xC5\x82\xC7\x83\x5F"
    "\x83\x61\x83\x64\x83\x66\x83\x68\x82\xCE\x82\xD1\x82\xD4\x82\xD7"
    "\x82\xDA\x83\x6F\x83\x72\x83\x75\x83\x78\x83\x7B\x82\xCF\x82\xD2"
    "\x82\xD5\x82\xD8\x82\xDB\x83\x70\x83\x73\x83\x76\x83\x79\x83\x7C"
    "\x82\xE1\x81\x40\x82\xE3\x81\x40\x82\xE5\x83\x83\x81\x40\x83\x85"
    "\x81\x40\x83\x87\x82\xC1\x81\x5E\x81\x40\x81\x40\x81\x40\x83\x62"
    "\x81\x5B\x83\x94\x81\x45\x81\x40\x82\x60\x82\x61\x82\x62\x82\x63"
    "\x82\x64\x82\x65\x82\x66\x82\x67\x82\x68\x82\x69\x82\x6A\x82\x6B"
    "\x82\x6C\x82\x6D\x82\x6E\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73"
    "\x82\x74\x82\x75\x82\x76\x82\x77\x82\x78\x82\x79\x81\x44\x81\x48"
    "\x81\x49\x81\x7C\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54"
    "\x82\x55\x82\x56\x82\x57\x82\x58\x82\x4F\x82\x50\x82\x51\x82\x52"
    "\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58";

/*
 * Not referenced by the retail binary (the linker dropped it). Recreates the
 * float 2.0 that ends the unit's .rodata pool (0x8017A6BC): nothing in
 * main.dol loads it, so the original file held code around the visible
 * functions that the linker stripped.
 * Matching shape: docs/hard-functions.md, hud_dead_two.
 */
f32 hud_dead_two(f32 v)
{
    return v * 2.0f;
}

/* Whether the images of the clock and the window frames are loaded. */
int ui_images_loaded(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (asset_get_image(0, 0, i + 3) == NULL) {
            return 0;
        }
    }
    return asset_get_image(0, 0, 10) != NULL;
}

/* Sets palette entries 0..3 of a window frame image (negative: the default). Returns 0 when the image is missing. */
int ui_frame_set_palette(int style, int a, int b, int c, int d)
{
    TplDescriptor* desc;
    TplClut* clut;
    u16 v2;
    u16 v3;
    u16 v0;
    u16 v1;
    u16* pal;
    int n;

    if (style < 0 || style >= 3) {
        return 0;
    }
    desc = asset_get_image(0, 0, style);
    if (desc == NULL) {
        return 0;
    }
    clut = desc->clut;
    if (clut != NULL) {
        v3 = a >= 0 ? (u16) a : 0;
        v0 = b >= 0 ? (u16) b : 0x386C;
        v1 = c >= 0 ? (u16) c : 0xDAFA;
        v2 = d >= 0 ? (u16) d : 0xFFFF;
        pal = clut->data;
        n = clut->entries;
        GXDrawDone();
        desc->clut->format = 2;
        pal[0] = PAL_ENTRY(v0);
        pal[1] = PAL_ENTRY(v1);
        pal[2] = PAL_ENTRY(v2);
        pal[3] = PAL_ENTRY(v3);
        DCStoreRange(desc->clut, 0xC);
        DCStoreRange(desc->clut->data, n * 2);
        GXInvalidateTexAll();
    }
    return 1;
}

/* Reads palette entries 0..3 of a window frame image. Returns the palette format, or -1. */
int ui_frame_get_palette(int style, u16* p0, u16* p1, u16* p2, u16* p3)
{
    TplDescriptor* desc;
    u16* pal;

    if (style < 0 || style >= 3) {
        return -1;
    }
    desc = asset_get_image(0, 0, style);
    if (desc == NULL) {
        return -1;
    }
    if (desc->clut != NULL) {
        pal = desc->clut->data;
        if (p1 != NULL) {
            *p1 = PAL_ENTRY(pal[0]);
        }
        if (p2 != NULL) {
            *p2 = PAL_ENTRY(pal[1]);
        }
        if (p3 != NULL) {
            *p3 = PAL_ENTRY(pal[2]);
        }
        if (p0 != NULL) {
            *p0 = PAL_ENTRY(pal[3]);
        }
        return desc->clut->format;
    }
    return -1;
}

/* Draws a window frame in the neutral colour with the given alpha. */
void ui_draw_frame_alpha(int style, f32 x, f32 y, f32 w, f32 h, u8 alpha)
{
    static const GXColor tc = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tinted = tc;

    tinted.a = alpha;
    color = tinted;
    ui_draw_frame_layer(style, 0, &color, x, y, w, h);
}

#ifdef TARGET_PC
void ui_draw_frame(int style, GXColor* color, f32 x, f32 y, f32 w, f32 h)
#else
void ui_draw_frame(int style, f32 x, f32 y, f32 w, f32 h, GXColor* color)
#endif
{
    ui_draw_frame_layer(style, 0, color, x, y, w, h);
}

/* Draws a nine-patch window frame of style 0..2 with its corner at (x, y). */
int ui_draw_frame_layer(int style, int layer, GXColor* color, f32 x, f32 y, f32 w, f32 h)
{
    static const FrameStyle styles[3] = { { { 0x20, 8, 8 }, { 0x10, 8, 0x10 } }, { { 8, 8, 8 }, { 8, 8, 8 } }, { { 8, 8, 8 }, { 8, 8, 8 } } };
    const u16* rp;
    TplDescriptor* desc;
    const u16* cq;
    const u16* cp;
    TplImage* img;
    f32 tw;
    f32 th;
    f32 sh;
    f32 sw;
    int row;
    int col;
    DrawQuad q;

    if (color == NULL) {
        return 0;
    }
    if (style < 0 || style >= 3) {
        return 0;
    }
    desc = asset_get_image(0, 0, style);
    if (desc == NULL) {
        return 0;
    }
    rp = styles[style].col;
    x -= 320.0f;
    y -= 240.0f;
    img = desc->image;
    tw = (f32) img->width;
    th = (f32) img->height;
    w -= (f32) (rp[0] + styles[style].col[2]);
    h -= (f32) (styles[style].row[0] + styles[style].row[2]);
    if (w < 0.0f) {
        w = 0.0f;
    }
    if (h < 0.0f) {
        h = 0.0f;
    }
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = 0x48;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = 0x9D9DB;
    q.vtx_prog_hi = 0;
    q.next = 0;
    prim_set_blend_mode((GfxPrim*) &q, layer);
    prim_set_tex_keep_mode((GfxPrim*) &q, (GameTexBuf*) desc, 0);
    prim_set_mtx((GfxPrim*) &q, 2);
    cp = rp;
    q.tex0.color = *color;
    q.z0 = 633.0f;
    q.z1 = 633.0f;
    q.tex0.v = 0.0f;
    q.y0 = y;
    for (row = 0; row < 3; row++, rp++) {
        sh = row == 1 ? h : (f32) rp[3];
        cq = cp;
        q.uv1.v = q.tex0.v + (f32) rp[3] / th;
        q.y1 = q.y0 + sh;
        q.tex0.u = 0.0f;
        q.x0 = x;
        for (col = 0; col < 3; col++, cq++) {
            sw = col == 1 ? w : (f32) *cq;
            q.uv1.u = q.tex0.u + (f32) *cq / tw;
            q.x1 = q.x0 + sw;
            if (((q.x0 - q.x1) >= 0.0f ? (q.x0 - q.x1) : -(q.x0 - q.x1)) > 0.000001f) {
                if (((q.y0 - q.y1) >= 0.0f ? (q.y0 - q.y1) : -(q.y0 - q.y1)) > 0.000001f) {
                    gfx_draw_prim((GfxPrim*) &q);
                }
            }
            q.tex0.u = q.uv1.u;
            q.x0 = q.x1;
        }
        q.tex0.v = q.uv1.v;
        q.y0 = q.y1;
    }
    return 1;
}

/* Sets palette entries 0, 14 and 15 of a font image (negative: the default). Returns 0 when the image is missing. */
int ui_font_set_palette(int flags, int c0, int c14, int c15)
{
    int idx = flags & ~0x8000;
    TplDescriptor* desc;
    TplClut* clut;
    u16 v0;
    u16 v14;
    u16* pal;
    int n;
    u16 v15;

    if (idx < 0 || idx >= 1) {
        return 0;
    }
    desc = asset_get_image(0, 0, idx + 6);
    if (desc == NULL) {
        return 0;
    }
    clut = desc->clut;
    if (clut != NULL) {
        v0 = c0 >= 0 ? (u16) c0 : 0;
        v14 = c14 >= 0 ? (u16) c14 : 0x800C;
        v15 = c15 >= 0 ? (u16) c15 : 0xFFFF;
        pal = clut->data;
        n = clut->entries;
        GXDrawDone();
        desc->clut->format = 2;
        pal[0] = PAL_ENTRY(v0);
        pal[14] = PAL_ENTRY(v14);
        pal[15] = PAL_ENTRY(v15);
        DCStoreRange(desc->clut, 0xC);
        DCStoreRange(desc->clut->data, n * 2);
        GXInvalidateTexAll();
    }
    return 1;
}

/* Reads palette entries 0, 14 and 15 of the font image `flags & 0x7FFF`. Returns the palette format, or -1. */
int ui_font_get_palette(int flags, u16* c0, u16* c14, u16* c15)
{
    int idx = flags & ~0x8000;
    TplDescriptor* desc;
    u16* pal;

    if (idx < 0 || idx >= 1) {
        return -1;
    }
    desc = asset_get_image(0, 0, idx + 6);
    if (desc == NULL) {
        return -1;
    }
    if (desc->clut != NULL) {
        pal = desc->clut->data;
        if (c0 != NULL) {
            *c0 = PAL_ENTRY(pal[0]);
        }
        if (c14 != NULL) {
            *c14 = PAL_ENTRY(pal[14]);
        }
        if (c15 != NULL) {
            *c15 = PAL_ENTRY(pal[15]);
        }
        return desc->clut->format;
    }
    return -1;
}

/* printf in the icon font, in the neutral colour with the given alpha. */
int ui_num_printf_alpha(int flags, int alpha, const char* fmt, f32 x, f32 y, f32 w, f32 h, f32 spacing, ...)
{
    static const GXColor tc0 = { 0x80, 0x80, 0x80, 0 };
    static const GXColor tc1 = { 0x80, 0x80, 0x80, 0 };
    static const GXColor tc2 = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tinted = tc1;
    char buf[0x100];
    u8 cells[0x100];
    va_list args;

    tinted.a = alpha;
    color = tinted;
    if (fmt == NULL) {
        return 0;
    }
    va_start(args, spacing);
    vsnprintf(buf, 0x100, fmt, args);
    return ui_cells_draw_layer(flags, 0, &color, ui_cells_format(flags, 0x100, cells, buf), cells, x, y, w, h, spacing);
}

/* printf in the icon font: formats into font cells and draws them. */
int ui_num_printf(int flags, GXColor* color, const char* fmt, f32 x, f32 y, f32 w, f32 h, f32 spacing, ...)
{
    char buf[0x100];
    u8 cells[0x100];
    va_list args;

    if (color == NULL || fmt == NULL) {
        return 0;
    }
    va_start(args, spacing);
    vsnprintf(buf, 0x100, fmt, args);
    return ui_cells_draw_layer(flags, 0, color, ui_cells_format(flags, 0x100, cells, buf), cells, x, y, w, h, spacing);
}

/* Draws font cells in the neutral colour with the given alpha. */
void ui_cells_draw_alpha(int flags, u8 alpha, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing)
{
    GXColor color;
    GXColor tinted = { 0x80, 0x80, 0x80, 0 };

    tinted.a = alpha;
    color = tinted;
    ui_cells_draw_layer(flags, 0, &color, count, cells, x, y, w, h, spacing);
}

/* Draws font cells on layer 0. */
void ui_cells_draw(int flags, GXColor* color, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing)
{
    ui_cells_draw_layer(flags, 0, color, count, cells, x, y, w, h, spacing);
}

/* Draws count font cells of the icon font, right to left. */
int ui_cells_draw_layer(int flags, int layer, GXColor* color, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing)
{
    f32 bottom;
    f32 step;
    int idx;
    TplDescriptor* desc;
    TplImage* img;
    f32 tw;
    f32 th;
    int i;
    DrawQuad q;

    if (color == NULL || count == 0 || cells == NULL) {
        return 0;
    }
    idx = flags & ~0x8000;
    if (idx < 0 || idx >= 1) {
        return 0;
    }
    desc = asset_get_image(0, 0, idx + 6);
    if (desc == NULL) {
        return 0;
    }
    img = desc->image;
    x -= 320.0f;
    y -= 240.0f;
    tw = (f32) img->width;
    th = (f32) img->height;
    if (w < 0.0f) {
        w = 24.0f;
    }
    if (h < 0.0f) {
        h = 24.0f;
    }
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = 0x48;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = 0x9D9DB;
    q.vtx_prog_hi = 0;
    q.next = 0;
    prim_set_blend_mode((GfxPrim*) &q, layer);
    prim_set_tex_keep_mode((GfxPrim*) &q, (GameTexBuf*) desc, 0);
    prim_set_mtx((GfxPrim*) &q, 2);
    step = w - spacing;
    bottom = y + h;
    q.tex0.color = *color;
    q.z0 = 633.0f;
    x = (f32) (count - 1) * step + x;
    q.z1 = 633.0f;
    for (i = count - 1; i >= 0; i--) {
        int col = (cells[i] % 10) * 24;
        int row = (cells[i] / 10) * 24;

        q.x0 = x;
        q.y0 = y;
        q.x1 = x + w;
        q.y1 = bottom;
        q.tex0.u = (f32) col / tw;
        q.tex0.v = (f32) row / th;
        q.uv1.u = (f32) (col + 24) / tw;
        q.uv1.v = (f32) (row + 24) / th;
        gfx_draw_prim((GfxPrim*) &q);
        x -= step;
    }
    return 1;
}

/* Formats (fmt, ...) into cells of the icon font. Bit 0x8000 of flags selects the second digit row. Returns the cell
   count. */
int ui_cells_format(int flags, int max, u8* out, const char* fmt, ...)
{
    int base = 210;
    int n;
    int len;
    char buf[0x100];
    va_list args;
    u8 ch;
    u8 c1;
    int i;
    u8* p;
    int size;
    int cell;
    const u8* tp;
    int j;

    if (flags & 0x8000) {
        base = 220;
    }
    n = 0;
    if (max <= 0 || out == NULL || fmt == NULL) {
        return 0;
    }
    va_start(args, fmt);
    vsnprintf(buf, 0x100, fmt, args);
    len = strlen(buf);
    for (i = 0; i < len && n < max;) {
        size = 0;
        p = (u8*) buf + i;
        cell = -1;
        ch = p[0];
        if (ch >= 0x20 && ch <= 0x7E) {
            size = 1;
        }
        if ((ch >= 0x81 && ch <= 0x9F) || (ch >= 0xE0 && ch <= 0xFC)) {
            c1 = p[1];
            if ((c1 >= 0x40 && c1 <= 0x7E) || (c1 >= 0x80 && c1 <= 0xFC)) {
                size = 2;
            }
        }
        if (size == 0) {
            i += 1;
            continue;
        }
        if (size == 1) {
            if (ch >= '0' && ch <= '9') {
                cell = ch + base;
                cell -= '0';
            } else if (ch >= 'A' && ch <= 'Z') {
                cell = ch + 0x73;
            } else if (ch >= 'a' && ch <= 'z') {
                cell = ch + 0x53;
            } else if (ch == '.') {
                cell = 0xCE;
            } else if (ch == '?') {
                cell = 0xCF;
            } else if (ch == '!') {
                cell = 0xD0;
            } else if (ch == '-') {
                cell = 0xD0;
            } else if (ch == '/') {
                cell = 0xAB;
            } else if (ch == ' ') {
                cell = 0xB3;
            }
        } else {
            tp = kana_sjis;
            for (j = 0; j < sizeof(kana_sjis); j += 2, tp += 2) {
                if (ch == tp[0] && p[1] == tp[1]) {
                    break;
                }
            }
            if (j >= 0 && j < sizeof(kana_sjis)) {
                cell = j / 2;
            }
        }
        if (cell >= 0) {
            out[n] = cell;
            n++;
        }
        i += size;
    }
    return n;
}

/* Draws an icon in the neutral colour with the given alpha. */
void ui_draw_icon_alpha(int icon, f32 x, f32 y, f32 sx, f32 sy, u8 alpha)
{
    static const GXColor tc = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tinted = tc;

    tinted.a = alpha;
    color = tinted;
    ui_draw_icon_layer(icon, 0, &color, x, y, sx, sy);
}

/* Draws an icon on layer 0. */
void ui_draw_icon(int icon, GXColor* color, f32 x, f32 y, f32 sx, f32 sy)
{
    ui_draw_icon_layer(icon, 0, color, x, y, sx, sy);
}

/* Draws an icon without rotation. */
void ui_draw_icon_layer(int icon, int layer, GXColor* color, f32 x, f32 y, f32 sx, f32 sy)
{
    ui_draw_icon_rot(icon, layer, color, x, y, sx, sy, 0.0f);
}

/* Draws icon 0..0x4C of the icon atlas centred at (x, y), scaled by sx and sy (negative: natural size) and turned by
   rot radians. */
int ui_draw_icon_rot(int icon, int layer, GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 rot)
{
    static const u8 icon_cells[0x4D][4] = {
        { 0x00, 0x00, 0x20, 0x20 }, { 0x20, 0x00, 0x20, 0x20 }, { 0x40, 0x00, 0x20, 0x20 }, { 0x60, 0x00, 0x20, 0x20 },
        { 0x80, 0x00, 0x20, 0x20 }, { 0xA0, 0x00, 0x20, 0x20 }, { 0xC0, 0x00, 0x20, 0x20 }, { 0x00, 0x20, 0x20, 0x20 },
        { 0x20, 0x20, 0x20, 0x20 }, { 0x40, 0x20, 0x20, 0x20 }, { 0x60, 0x2C, 0x2C, 0x14 }, { 0x00, 0x40, 0x20, 0x20 },
        { 0x20, 0x40, 0x20, 0x20 }, { 0x40, 0x40, 0x20, 0x20 }, { 0x60, 0x40, 0x20, 0x20 }, { 0x80, 0x40, 0x20, 0x20 },
        { 0xA0, 0x40, 0x20, 0x20 }, { 0xC0, 0x40, 0x20, 0x20 }, { 0x00, 0x98, 0x18, 0x18 }, { 0x18, 0x98, 0x18, 0x18 },
        { 0x30, 0x98, 0x18, 0x18 }, { 0x48, 0x98, 0x18, 0x18 }, { 0x60, 0x98, 0x18, 0x18 }, { 0x78, 0x98, 0x18, 0x18 },
        { 0x90, 0x30, 0x10, 0x10 }, { 0xB0, 0xE0, 0x20, 0x20 }, { 0x90, 0x20, 0x10, 0x10 }, { 0xA0, 0x20, 0x10, 0x10 },
        { 0x00, 0xE0, 0x20, 0x20 }, { 0x20, 0xE0, 0x20, 0x20 }, { 0x40, 0xE0, 0x20, 0x20 }, { 0x60, 0xE0, 0x30, 0x20 },
        { 0xC0, 0x20, 0x10, 0x10 }, { 0xC0, 0x30, 0x10, 0x10 }, { 0xD0, 0x20, 0x10, 0x10 }, { 0xD0, 0x30, 0x10, 0x10 },
        { 0x50, 0x60, 0x14, 0x14 }, { 0x64, 0x60, 0x14, 0x14 }, { 0xE0, 0x20, 0x14, 0x14 }, { 0xE0, 0x48, 0x14, 0x14 },
        { 0x3C, 0x60, 0x14, 0x14 }, { 0x28, 0x60, 0x14, 0x14 }, { 0x14, 0x60, 0x14, 0x14 }, { 0x00, 0x60, 0x14, 0x14 },
        { 0x50, 0x74, 0x14, 0x14 }, { 0x64, 0x74, 0x14, 0x14 }, { 0xE0, 0x34, 0x14, 0x14 }, { 0xE0, 0x5C, 0x14, 0x14 },
        { 0x3C, 0x74, 0x14, 0x14 }, { 0x28, 0x74, 0x14, 0x14 }, { 0x14, 0x74, 0x14, 0x14 }, { 0x00, 0x74, 0x14, 0x14 },
        { 0x00, 0x98, 0x18, 0x18 }, { 0x18, 0x98, 0x18, 0x18 }, { 0x30, 0x98, 0x18, 0x18 }, { 0x48, 0x98, 0x18, 0x18 },
        { 0x60, 0x98, 0x18, 0x18 }, { 0xE0, 0xA8, 0x18, 0x18 }, { 0x90, 0x80, 0x18, 0x18 }, { 0x90, 0xE0, 0x18, 0x18 },
        { 0xE0, 0x70, 0x20, 0x20 }, { 0xA8, 0x80, 0x18, 0x18 }, { 0xE0, 0x90, 0x18, 0x18 }, { 0x80, 0x60, 0x30, 0x18 },
        { 0xB0, 0x60, 0x30, 0x18 }, { 0x90, 0x98, 0x18, 0x18 }, { 0x78, 0x98, 0x18, 0x18 }, { 0xA8, 0x98, 0x18, 0x18 },
        { 0xC0, 0xA0, 0x20, 0x20 }, { 0xC0, 0x80, 0x20, 0x20 }, { 0xC0, 0xC0, 0x20, 0x20 }, { 0x00, 0xB0, 0x30, 0x28 },
        { 0x30, 0xB0, 0x90, 0x30 }, { 0xE0, 0x00, 0x20, 0x20 }, { 0x00, 0x88, 0x10, 0x10 }, { 0x10, 0x88, 0x10, 0x10 },
        { 0x20, 0x88, 0x10, 0x10 },
    };
    TplDescriptor* desc;
    TplImage* img;
    f32 tw;
    f32 th;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    Vec pts[4];
    Mtx m;
    HudQuad4Prim p;

    if (color == NULL) {
        return 0;
    }
    if (icon < 0 || icon >= 0x4D) {
        return 0;
    }
    desc = asset_get_image(0, 0, 7);
    if (desc == NULL) {
        return 0;
    }
    img = desc->image;
    tw = (f32) img->width;
    th = (f32) img->height;
    if (sx < 0.0f) {
        sx = (f32) icon_cells[icon][2];
    }
    if (sy < 0.0f) {
        sy = (f32) icon_cells[icon][3];
    }
    sx /= 2.0f;
    sy /= 2.0f;
    x -= 320.0f;
    y -= 240.0f;
    {
        Vec corner0 = { 0.0f, 0.0f, 633.0f };

        corner0.x = -sx;
        corner0.y = -sy;
        pts[0] = corner0;
    }
    {
        Vec corner1 = { 0.0f, 0.0f, 633.0f };

        corner1.x = sx;
        corner1.y = -sy;
        pts[1] = corner1;
    }
    {
        Vec corner2 = { 0.0f, 0.0f, 633.0f };

        corner2.x = sx;
        corner2.y = sy;
        pts[2] = corner2;
    }
    {
        Vec corner3 = { 0.0f, 0.0f, 633.0f };

        corner3.x = -sx;
        corner3.y = sy;
        pts[3] = corner3;
    }
    if ((rot >= 0.0f ? rot : -rot) >= 0.000001f) {
        MTXRotRad(m, 'z', rot);
        PSMTXMultVecArray(m, pts, pts, 4);
    }
    p.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    pts[0].x += x;
    pts[0].y += y;
    pts[1].x += x;
    pts[1].y += y;
    pts[2].x += x;
    pts[2].y += y;
    pts[3].x += x;
    pts[3].y += y;
    p.hdr.count_m1 = 3;
    p.hdr.tag = 0x70;
    p.hdr.tex_layers = 0;
    p.hdr.vtx_prog = 0x9D9D9D9DBULL;
#ifdef TARGET_PC
    p.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    p.hdr.next = NULL;
#endif
    prim_set_blend_mode(&p.hdr, layer);
    prim_set_tex_keep_mode(&p.hdr, (GameTexBuf*) desc, 0);
    prim_set_mtx(&p.hdr, 2);
    u0 = (f32) icon_cells[icon][0] / tw;
    v0 = (f32) icon_cells[icon][1] / th;
    u1 = (f32) (icon_cells[icon][0] + icon_cells[icon][2]) / tw;
    v1 = (f32) (icon_cells[icon][1] + icon_cells[icon][3]) / th;
    p.color = *color;
    p.v[0].pos.z = 633.0f;
    p.v[1].pos.z = 633.0f;
    p.v[2].pos.z = 633.0f;
    p.v[3].pos.z = 633.0f;
    p.v[0].uv.u = u0;
    p.v[0].uv.v = v0;
    p.v[1].uv.u = u1;
    p.v[1].uv.v = v0;
    p.v[2].uv.u = u1;
    p.v[2].uv.v = v1;
    p.v[3].uv.u = u0;
    p.v[3].uv.v = v1;
    p.v[0].pos = pts[0];
    p.v[1].pos = pts[1];
    p.v[2].pos = pts[2];
    p.v[3].pos = pts[3];
    gfx_draw_prim(&p.hdr);
    return 1;
}

/* Draws the clock in the neutral colour with the given alpha. */
void ui_draw_clock_alpha(u32 secs, int x, int y, int alpha)
{
    static const GXColor tc = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tinted = tc;

    tinted.a = alpha;
    color = tinted;
    ui_draw_clock(secs, x, y, &color);
}

/* Draws an analog clock of secs (modulo 12 hours) with hour and minute hands, centred at (x, y). Returns 0 when an
   image is missing. */
int ui_draw_clock(u32 secs, int x, int y, GXColor* color)
{
    HudQuad4Prim p;
    HudQuad2Prim q;
    Vec corners[4];
    Mtx m;
    u32 ma[2] = { 60, 12 };
    u32 mb[3] = { 60, 3600, 43200 };
    TplDescriptor* tex[4];
    Vec pos2;
    Vec rot2;
    TplDescriptor* desc;
    TplImage* img;
    int i;
    int ang;

    if (color == NULL) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if ((tex[i] = asset_get_image(0, 0, i + 3)) == NULL) {
            return 0;
        }
    }
    if ((tex[i] = asset_get_image(0, 0, 10)) == NULL) {
        return 0;
    }
    i++;
    if ((tex[i] = asset_get_image(0, 0, 11)) == NULL) {
        return 0;
    }
    desc = tex[2];
    img = desc->image;
    x = (int) ((f32) x - (320.0f + (f32) (int) ((u32) img->width >> 1)));
    y = (int) ((f32) y - (240.0f + (f32) (int) ((u32) img->height >> 1)));
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.hdr.tag = 0x48;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9DBULL;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    q.hdr.next = NULL;
#endif
    prim_set_blend_mode(&q.hdr, 0);
    prim_set_mtx(&q.hdr, 2);
    q.color = *color;
    {
        GfxUV uv0 = { 0.0f, 0.0f };
        GfxUV uv1 = { 1.0f, 1.0f };

        q.uv0 = uv0;
        q.uv1 = uv1;
    }
    q.p0.z = 633.0f;
    q.p1.z = 633.0f;
    prim_set_tex_keep_mode(&q.hdr, (GameTexBuf*) desc, 0);
    q.p0.x = (f32) x;
    q.p0.y = (f32) y;
    q.p1.x = (f32) (x + img->width);
    q.p1.y = (f32) (y + img->height);
    gfx_draw_prim(&q.hdr);
    p.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    p.hdr.count_m1 = 3;
    p.hdr.tag = 0x70;
    p.hdr.tex_layers = 0;
    p.hdr.vtx_prog = 0x9D9D9D9DBULL;
#ifdef TARGET_PC
    p.hdr.next = GFX_LINK_NULL; /* PC build: 32-bit handle */
#else
    p.hdr.next = NULL;
#endif
    prim_set_blend_mode(&p.hdr, 0);
    prim_set_mtx(&p.hdr, 1);
    p.color = *color;
    {
        GfxUV uv0 = { 0.0f, 0.0f };
        GfxUV uv1 = { 1.0f, 0.0f };
        GfxUV uv2 = { 1.0f, 1.0f };
        GfxUV uv3 = { 0.0f, 1.0f };

        p.v[0].uv = uv0;
        p.v[1].uv = uv1;
        p.v[2].uv = uv2;
        p.v[3].uv = uv3;
    }
    {
        Vec pos = { 0.0f, 0.0f, -633.0f };

        pos.x = 64.0f + (f32) x;
        pos.y = -(54.0f + (f32) y);
        pos2 = pos;
    }
    secs %= mb[2];
    for (i = 1; i >= 0; i--) {
        Vec rt = { 0.0f, 0.0f, 0.0f };
        f32 hw;
        f32 hh;

        ang = 0x10000 - (int) ((secs << 16) / (mb[i] * ma[i]));
        rt.z = 3.1415927f * (f32) ang / 32768.0f;
        rot2 = rt;
        img = tex[i]->image;
        prim_set_tex_keep_mode(&p.hdr, (GameTexBuf*) tex[i], 0);
        hw = (f32) (int) ((u32) img->width >> 1);
        hh = (f32) (int) ((u32) img->height >> 1);
        corners[0].x = -hw;
        corners[0].y = hh;
        corners[0].z = 0.0f;
        corners[1].x = hw;
        corners[1].y = hh;
        corners[1].z = 0.0f;
        corners[2].x = hw;
        corners[2].y = -hh;
        corners[2].z = 0.0f;
        corners[3].x = -hw;
        corners[3].y = -hh;
        corners[3].z = 0.0f;
        math_build_srt(m, NULL, &rot2, &pos2);
        if (math_prim_to_view(corners, m, &p.hdr, NULL) != 0) {
            gfx_draw_prim(&p.hdr);
        }
        secs %= mb[i];
    }
    return 1;
}

/* Marks all 32 slots of a text block unused. */
void ui_text_block_clear(TextBlock* block)
{
    TextSlot* s = block->slot[0];
    int i;
    int j;

    if (block != NULL) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++, s++) {
                s->valid = 0;
            }
        }
    }
}

/* Fills a text block slot with a text pointer; slot_len packs the slot and the length (length 0: a string). */
void ui_text_block_set_text(TextBlock* block, int page, int slot_len, void* text, int style, int lit, u8 color)
{
    TextSlot* s;
    u16 len = slot_len >> 8;
    int slot;

    if (block == NULL || page < 0 || page >= 4) {
        return;
    }
    if ((slot = (u8) slot_len) < 0 || slot >= 8) {
        return;
    }
    s = &block->slot[page][slot];
    s->text = text;
    s->len = len != 0 ? len : 0x8000;
    s->color = color;
    s->style = style;
    s->lit = lit != 0;
    s->valid = 1;
}

/* Fills a text block slot with a message. */
void ui_text_block_set_msg(TextBlock* block, int page, int slot, u16 msg, int style, int lit, u8 color)
{
    TextSlot* s;

    if (block == NULL || page < 0 || page >= 4) {
        return;
    }
    if (slot < 0 || slot >= 8) {
        return;
    }
    s = &block->slot[page][slot];
    s->text = NULL;
    s->len = msg;
    s->color = color;
    s->style = style;
    s->lit = lit != 0;
    s->valid = 1;
}

#ifdef TARGET_PC
/* PC: records each prompt row's frame (x, y, width w), icon style, lit and alpha for the mouse. */
void port_text_prompt_note(const TextBlock* block, int page_k, int slot, int x, int y, int w, int style, int lit, int alpha);

#endif
/* Draws the lines of two pages of a text block with frames and shadows, cross-fading slot by slot. */
void ui_text_block_draw(TextBlock* block, int x, int y, int page_a, int page_b)
{
    GXColor shade = { 0, 0, 0x30, 0x80 };
    TextSlot* pages[2];
    int maxlen[2] = { 0, 0 };
    int indent[2] = { 0, 0 };
    TextLine lines[2][8];
    int k;
    int p;
    int s;
    TextLine* ln;

    if (block == NULL || page_a < 0 || page_a >= 4 || page_b < 0 || page_b >= 4) {
        return;
    }
    pages[0] = block->slot[page_a];
    pages[1] = block->slot[page_b];
    for (p = 0; p < 2; p++) {
        for (s = 0; s < 8; s++) {
            ln = &lines[p][s];
            ln->count = 0;
            if (pages[p][s].valid) {
                int level = pages[p][s].lit ? 0x80 : 0x20;
                TextSlot* sl;
                u16 len;

                ln->tint[0].b = level;
                ln->tint[0].g = level;
                ln->tint[0].r = level;
                ln->tint[0].a = pages[p][s].color;
                sl = &pages[p][s];
                ln->tint[1].b = level;
                ln->tint[1].g = level;
                ln->tint[1].r = level;
                ln->tint[1].a = 0x80;
                ln->scale = 24.0f;
                len = sl->len;
                if (len & 0x4000) {
                    u16* dst = ln->codes;
                    u16* src = (u16*) sl->text;
                    int i;

                    ln->count = len & 0x1FFF;
                    for (i = 0; i < ln->count; i++) {
                        *dst++ = *src++;
                    }
                } else if (len & 0x1FFF) {
                    ln->count = text_get_message(0x100, ln->codes, len);
                } else if (sl->text != NULL) {
                    ln->count = text_format_codes(0x100, ln->codes, 0, sl->text);
                }
                ln->width = ln->count * 12;
                if (ln->count > 16) {
                    ln->scale = 384.0f / (f32) ln->count;
                    ln->width = 0xC0;
                }
                if (maxlen[p] < ln->count) {
                    maxlen[p] = ln->count;
                    if (maxlen[p] > 16) {
                        maxlen[p] = 16;
                    }
                }
            }
        }
    }
    for (p = 0; p < 2; p++) {
        if (maxlen[p] > 10) {
            indent[p] = (maxlen[p] - 10) * 12;
        }
    }
    for (s = 0; s < 8; s++) {
        if (lines[0][s].count != 0 || lines[1][s].count != 0) {
            int small;
            int big = lines[0][s].count < lines[1][s].count ? 1 : 0;

            small = big ^ 1;

#ifdef TARGET_PC
            for (k = 0; k < 2; k++) {
                if (lines[k][s].count != 0) {
                    port_text_prompt_note(block, k, s, x - indent[k], y + s * 0x20, lines[k][s].width + 0x38, pages[k][s].style, pages[k][s].lit,
                                          lines[k][s].tint[0].a);
                }
            }
#endif
            if (lines[big][s].count == lines[small][s].count && pages[big][s].lit == pages[small][s].lit) {
                FRAME_BOX(0, &lines[big][s].tint[1], (f32) (x - indent[big]), (f32) (y + s * 0x20), (f32) (lines[big][s].width + 0x38), 0.0f);
            } else {
                if (lines[small][s].count != 0) {
                    int any = 0;

                    if (indent[0] != 0 || indent[1] != 0) {
                        any = 1;
                    }
                    k = any == 0;
                    if (lines[big][s].count == 0) {
                        k = 0;
                    }
                    FRAME_BOX(0, &lines[small][s].tint[k], (f32) (x - indent[small]), (f32) (y + s * 0x20), (f32) (lines[small][s].width + 0x38), 0.0f);
                }
                if (lines[big][s].count != 0) {
                    FRAME_BOX(0, &lines[big][s].tint[0], (f32) (x - indent[big]), (f32) (y + s * 0x20), (f32) (lines[big][s].width + 0x38), 0.0f);
                }
            }
            if (lines[big][s].count != 0 && lines[small][s].count != 0 && pages[big][s].lit == pages[small][s].lit && pages[big][s].style == pages[small][s].style &&
                indent[big] == indent[small]) {
                ui_draw_icon(pages[big][s].style, &lines[big][s].tint[1], (f32) (x - indent[big] + 0x10), (f32) (y + s * 0x20 + 0x10), -1.0f, -1.0f);
            } else {
                if (lines[small][s].count != 0) {
                    ui_draw_icon(pages[small][s].style, &lines[small][s].tint[0], (f32) (x - indent[small] + 0x10), (f32) (y + s * 0x20 + 0x10), -1.0f, -1.0f);
                }
                if (lines[big][s].count != 0) {
                    ui_draw_icon(pages[big][s].style, &lines[big][s].tint[0], (f32) (x - indent[big] + 0x10), (f32) (y + s * 0x20 + 0x10), -1.0f, -1.0f);
                }
            }
            if (lines[1][s].count == lines[0][s].count && pages[0][s].lit == pages[1][s].lit && indent[0] == indent[1]) {
                int same = 0;

                for (k = 0; k < lines[0][s].count; k++, same++) {
                    if (lines[1][s].codes[k] != lines[0][s].codes[k]) {
                        break;
                    }
                }
                if (same >= lines[0][s].count) {
                    shade.a = lines[0][s].tint[1].a;
                    TEXT_CODES(&shade, (f32) (x - indent[0] + 0x2A), (f32) (y + s * 0x20 + 6), lines[0][s].scale, -1.0f, 0.0f, lines[0][s].count, lines[0][s].codes);
                    TEXT_CODES(&lines[0][s].tint[1], (f32) (x - indent[0] + 0x28), (f32) (y + s * 0x20 + 4), lines[0][s].scale, -1.0f, 0.0f, lines[0][s].count,
                               lines[0][s].codes);
                    continue;
                }
            }
            for (k = 0; k < 2; k++) {
                if (lines[k][s].count != 0) {
                    shade.a = lines[k][s].tint[0].a;
                    TEXT_CODES(&shade, (f32) (x - indent[k] + 0x2A), (f32) (y + s * 0x20 + 6), lines[k][s].scale, -1.0f, 0.0f, lines[k][s].count, lines[k][s].codes);
                    TEXT_CODES(&lines[k][s].tint[0], (f32) (x - indent[k] + 0x28), (f32) (y + s * 0x20 + 4), lines[k][s].scale, -1.0f, 0.0f, lines[k][s].count,
                               lines[k][s].codes);
                }
            }
        }
    }
}

/* Frees every moving-box entry and resets the dash phase. */
void ui_boxes_reset(void)
{
    SelRectState* s = &ui_boxes;
    SelRect* box = s->rect;
    int i;

    for (i = 0; i < 32; i++, box++) {
        box->frames = 0;
    }
    s->phase = 0;
}

/* Advances the dash phase (0..3) of the dashed rectangles. */
void ui_dash_step(void)
{
    ui_boxes.phase++;
    if (ui_boxes.phase >= 4) {
        ui_boxes.phase = 0;
    }
}

/* Queues a box that moves from one rectangle to another (ui_box_queue with now 0). */
void ui_box_queue_now(int group, int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1, u32 color)
{
    ui_box_queue(0, group, x0, y0, w0, h0, x1, y1, w1, h1, color);
}

/* Queues a box that moves from one rectangle to another; with now 0 and equal rectangles it is drawn at once. Returns 0
   when all 32 entries are in use. */
int ui_box_queue(int now, int group, int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1, u32 color)
{
    SelRect* box;
    int i;

    box = ui_boxes.rect;
    if (now == 0 && x0 == x1 && y0 == y1 && w0 == w1 && h0 == h1) {
        ui_draw_dashed_rect(x0, y0, w0, h0, color);
        return 1;
    }
    for (i = 0; i < 32; i++, box++) {
        if (box->frames == 0) {
            box->from[0] = x0;
            box->from[1] = y0;
            box->from[2] = w0;
            box->from[3] = h0;
            box->to[0] = x1;
            box->to[1] = y1;
            box->to[2] = w1;
            box->to[3] = h1;
            box->color = color;
            box->frames = 5;
            box->group = group;
            return 1;
        }
    }
    return 0;
}

/* Draws and ages every box of a group (negative: all), oldest first. Returns 1 when something was drawn. */
int ui_boxes_draw(int group)
{
    int j;
    SelRectState* s = &ui_boxes;
    u8 snap[32];
    int ret = 0;
    int pass;
    int i;
    SelRect* box;
    f32 mix;
    f32 u;
    int x;
    int y;
    int w;
    int h;
    u32 color;

    box = s->rect;
    for (i = 0; i < 32; i++, box++) {
        snap[i] = box->frames;
    }
    for (pass = 1; pass <= 5; pass++) {
        box = s->rect;
        for (j = 0; j < 32; j++, box++) {
            if (snap[j] == pass && (group < 0 || box->group == group)) {
                u8 f = box->frames;

                mix = (f32) f / 5.0f;
                color = box->color;
                u = 1.0f - mix;
                x = (int) ((f32) box->from[0] * mix + (f32) box->to[0] * u);
                y = (int) ((f32) box->from[1] * mix + (f32) box->to[1] * u);
                w = (int) ((f32) box->from[2] * mix + (f32) box->to[2] * u);
                h = (int) ((f32) box->from[3] * mix + (f32) box->to[3] * u);
                box->frames--;
                if (box->from[0] == box->to[0] && box->from[1] == box->to[1] && box->from[2] == box->to[2] && box->from[3] == box->to[3]) {
                    {
                        int alpha = (int) (color & 0xFF) * box->frames / 5;

                        color &= ~0xFF;
                        color |= alpha;
                    }
                } else {
                    ui_box_queue(1, box->group, x, y, w, h, x, y, w, h, box->color);
                }
                ui_draw_dashed_rect(x, y, w, h, color);
                ret = 1;
            }
        }
    }
    return ret;
}

/* Whether a box of the group (negative: any) is still moving. */
int ui_box_moving(int group)
{
    SelRect* box = ui_boxes.rect;
    int i;

    for (i = 0; i < 32; i++, box++) {
        if (box->frames != 0 && (group < 0 || box->group == group) &&
            (box->from[0] != box->to[0] || box->from[1] != box->to[1] || box->from[2] != box->to[2] || box->from[3] != box->to[3])) {
            return 1;
        }
    }
    return 0;
}

/* Draws a dashed rectangle outline whose dashes scroll with the dash phase. */
void ui_draw_dashed_rect(int x, int y, int w, int h, u32 color)
{
    int x1;
    int y1;
    TplImage* img;
    TplDescriptor* desc = asset_get_image(0, 1, 4);
    f32 phase = (f32) ui_boxes.phase / 4.0f;
    DrawQuad q;

    if (desc != NULL) {
        img = desc->image;
        x = (int) ((f32) x - 320.0f);
        y = (int) ((f32) y - 240.0f);
        gfx_set_line_width(0x30, 5);
        q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_LINE_STRIP;
        q.tag = 0x48;
        q.layers = 1;
        q.extra = 0;
        q.vtx_prog_lo = 0x9D9DB;
        q.vtx_prog_hi = 0;
        q.next = 0;
        prim_set_blend_mode((GfxPrim*) &q, 0);
        prim_set_tex((GfxPrim*) &q, (GameTexBuf*) desc, 0, 0, 1, 0, 0);
        prim_set_mtx((GfxPrim*) &q, 2);
        q.tex0.color.r = color >> 24;
        q.tex0.color.g = color >> 16;
        q.tex0.color.b = color >> 8;
        q.tex0.color.a = color;
        q.tex0.u = 0.0f;
        q.tex0.v = phase;
        q.uv1.u = 0.0f;
        q.z0 = 633.0f;
        q.z1 = 633.0f;
        x1 = x + w;
        q.uv1.v = phase + (f32) w / (f32) img->height;
        q.x0 = (f32) x;
        q.y0 = (f32) y;
        q.x1 = (f32) x1;
        q.y1 = (f32) y;
        gfx_draw_prim((GfxPrim*) &q);
        y1 = y + h;
        q.uv1.v = phase + (f32) h / (f32) img->height;
        q.x0 = (f32) x1;
        q.y0 = (f32) y;
        q.x1 = (f32) x1;
        q.y1 = (f32) y1;
        gfx_draw_prim((GfxPrim*) &q);
        q.uv1.v = phase + (f32) w / (f32) img->height;
        q.x0 = (f32) x1;
        q.y0 = (f32) y1;
        q.x1 = (f32) x;
        q.y1 = (f32) y1;
        gfx_draw_prim((GfxPrim*) &q);
        q.uv1.v = phase + (f32) h / (f32) img->height;
        q.x0 = (f32) x;
        q.y0 = (f32) y1;
        q.x1 = (f32) x;
        q.y1 = (f32) y;
        gfx_draw_prim((GfxPrim*) &q);
        gfx_set_line_width(-1, -1);
    }
}

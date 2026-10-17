/*
 * HUD drawing helpers (selection rectangles, dialog text block, analog clock,
 * icon sprites and icon-font text, window frames, palette helpers), see
 * unit_800A9AB8.h.
 *
 * The functions are written in descending address order: the unit is built
 * with -inline off,deferred, which emits functions in reverse source order and
 * creates the local aggregate templates in source order (docs/matching-notes.md).
 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <game/text.h>
#include <game/math.h>
#include <game/unit_800A9AB8.h>

SelRectState lbl_801BF3E8;

/*
 * Shift-JIS hiragana and katakana, two bytes each, in the order of the cells of the icon font
 * (cell = byte offset / 2); fn_800ABBC4 searches it for every double-byte character.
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
 * functions that the linker stripped (fakematch class, docs/hard-functions.md).
 */
f32 hud_dead_two(f32 v)
{
    return v * 2.0f;
}

int fn_800ACD48(int a, int b)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (asset_get_image(0, 0, i + 3) == NULL) {
            return 0;
        }
    }
    return asset_get_image(0, 0, 10) != NULL;
}

int fn_800ACC30(int style, int a, int b, int c, int d)
{
    TplDescriptor* desc;
    TplClut* clut;
    u16* pal;
    u16 n;
    u16 v0;
    u16 v1;
    u16 v2;
    u16 v3;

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
        pal[0] = v0;
        pal[1] = v1;
        pal[2] = v2;
        pal[3] = v3;
        DCStoreRange(desc->clut, 0xC);
        DCStoreRange(desc->clut->data, n * 2);
        GXInvalidateTexAll();
    }
    return 1;
}

int fn_800ACB4C(int style, u16* p0, u16* p1, u16* p2, u16* p3)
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
            *p1 = pal[0];
        }
        if (p2 != NULL) {
            *p2 = pal[1];
        }
        if (p3 != NULL) {
            *p3 = pal[2];
        }
        if (p0 != NULL) {
            *p0 = pal[3];
        }
        return desc->clut->format;
    }
    return -1;
}

void fn_800ACB0C(int style, f32 x, f32 y, f32 w, f32 h, u8 alpha)
{
    static const GXColor tc = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tmp = tc;

    tmp.a = alpha;
    color = tmp;
    fn_800AC6F8(style, 0, &color, x, y, w, h);
}

void fn_800ACAE4(int style, GXColor* color, f32 x, f32 y, f32 w, f32 h)
{
    fn_800AC6F8(style, 0, color, x, y, w, h);
}

int fn_800AC6F8(int style, int layer, GXColor* color, f32 x, f32 y, f32 w, f32 h)
{
    static const FrameStyle styles[3] = { { { 0x20, 8, 8 }, { 0x10, 8, 0x10 } }, { { 8, 8, 8 }, { 8, 8, 8 } }, { { 8, 8, 8 }, { 8, 8, 8 } } };
    TplDescriptor* desc;
    const FrameStyle* fs;
    const u16* cp;
    const u16* rp;
    const u16* cq;
    TplImage* img;
    f32 tw;
    f32 th;
    int r;
    int c;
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
    cp = (const u16*) &styles[style];
    fs = &styles[style];
    y -= 240.0f;
    x -= 320.0f;
    img = desc->image;
    w -= (f32) (cp[0] + fs->col[2]);
    h -= (f32) (fs->row[0] + fs->row[2]);
    tw = (f32) img->width;
    th = (f32) img->height;
    if (w < 0.0f) {
        w = 0.0f;
    }
    if (h < 0.0f) {
        h = 0.0f;
    }
    q.flags = 0x807;
    q.tag = 0x48;
    q.layers = 1;
    q.extra = 0;
    q.unkC = 0x9D9DB;
    q.unk8 = 0;
    q.unk4 = 0;
    prim_set_blend_mode((GfxPrim*) &q, layer);
    prim_set_tex_keep_mode((GfxPrim*) &q, (GameTexBuf*) desc, 0);
    prim_set_mtx((GfxPrim*) &q, 2);
    rp = cp;
    q.tex0.color = *color;
    q.z0 = 633.0f;
    q.z1 = 633.0f;
    q.tex0.v = 0.0f;
    q.y0 = y;
    for (r = 0; r < 3; r++, rp++) {
        f32 d;

        q.y1 = q.y0 + (r == 1 ? h : (f32) rp[3]);
        cq = cp;
        q.tex0.u = 0.0f;
        q.x0 = x;
        q.uv1.v = q.tex0.v + (f32) rp[3] / th;
        for (c = 0; c < 3; c++, cq++) {
            q.x1 = q.x0 + (c == 1 ? w : (f32) *cq);
            d = q.x0 - q.x1;
            q.uv1.u = q.tex0.u + (f32) *cq / tw;
            if ((d >= 0.0f ? d : -d) > 0.000001f) {
                d = q.y0 - q.y1;
                if ((d >= 0.0f ? d : -d) > 0.000001f) {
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

int fn_800AC5FC(int flags, int c0, int c14, int c15)
{
    int idx = flags & ~0x8000;
    TplDescriptor* desc;
    TplClut* clut;
    u16* pal;
    u16 n;
    u16 v0;
    u16 v14;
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
        pal[0] = v0;
        pal[14] = v14;
        pal[15] = v15;
        DCStoreRange(desc->clut, 0xC);
        DCStoreRange(desc->clut->data, n * 2);
        GXInvalidateTexAll();
    }
    return 1;
}

int fn_800AC534(int flags, u16* c0, u16* c14, u16* c15)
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
            *c0 = pal[0];
        }
        if (c14 != NULL) {
            *c14 = pal[14];
        }
        if (c15 != NULL) {
            *c15 = pal[15];
        }
        return desc->clut->format;
    }
    return -1;
}

int fn_800AC410(int flags, int alpha, const char* fmt, f32 x, f32 y, f32 w, f32 h, f32 spacing, ...)
{
    static const GXColor tc0 = { 0x80, 0x80, 0x80, 0 };
    static const GXColor tc1 = { 0x80, 0x80, 0x80, 0 };
    static const GXColor tc2 = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tmp = tc1;
    char buf[0x100];
    u8 cells[0x100];
    va_list args;

    tmp.a = alpha;
    color = tmp;
    if (fmt == NULL) {
        return 0;
    }
    va_start(args, spacing);
    vsnprintf(buf, 0x100, fmt, args);
    return fn_800ABF40(flags, 0, &color, fn_800ABBC4(flags, 0x100, cells, buf), cells, x, y, w, h, spacing);
}

int fn_800AC2F0(int flags, GXColor* color, const char* fmt, f32 x, f32 y, f32 w, f32 h, f32 spacing, ...)
{
    char buf[0x100];
    u8 cells[0x100];
    va_list args;

    if (color == NULL || fmt == NULL) {
        return 0;
    }
    va_start(args, spacing);
    vsnprintf(buf, 0x100, fmt, args);
    return fn_800ABF40(flags, 0, color, fn_800ABBC4(flags, 0x100, cells, buf), cells, x, y, w, h, spacing);
}

void fn_800AC2A4(int flags, u8 alpha, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing)
{
    static const GXColor tc = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tmp = tc;

    tmp.a = alpha;
    color = tmp;
    fn_800ABF40(flags, 0, &color, count, cells, x, y, w, h, spacing);
}

void fn_800AC26C(int flags, GXColor* color, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing)
{
    fn_800ABF40(flags, 0, color, count, cells, x, y, w, h, spacing);
}

int fn_800ABF40(int flags, int layer, GXColor* color, int count, u8* cells, f32 x, f32 y, f32 w, f32 h, f32 spacing)
{
    int idx;
    TplDescriptor* desc;
    TplImage* img;
    f32 tw;
    f32 th;
    int i;
    u8* p;
    DrawQuad q;
    int new_var;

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
    q.flags = 0x807;
    q.tag = 0x48;
    q.layers = 1;
    q.extra = 0;
    q.unkC = 0x9D9DB;
    q.unk8 = 0;
    q.unk4 = 0;
    prim_set_blend_mode((GfxPrim*) &q, layer);
    prim_set_tex_keep_mode((GfxPrim*) &q, (GameTexBuf*) desc, 0);
    prim_set_mtx((GfxPrim*) &q, 2);
    new_var = count - 1;
    i = new_var;
    spacing = w - spacing;
    h = y + h;
    q.tex0.color = *color;
    p = cells + i;
    q.z0 = 633.0f;
    x = (f32) i * spacing + x;
    q.z1 = 633.0f;
    while (i >= 0) {
        int col = (*p % 10) * 24;
        int row = (*p / 10) * 24;

        q.x0 = x;
        q.y0 = y;
        q.x1 = x + w;
        q.y1 = h;
        q.tex0.u = (f32) col / tw;
        q.tex0.v = (f32) row / th;
        q.uv1.u = (f32) (col + 24) / tw;
        q.uv1.v = (f32) (row + 24) / th;
        gfx_draw_prim((GfxPrim*) &q);
        x -= spacing;
        i--;
        p--;
    }
    return 1;
}

int fn_800ABBC4(int flags, int max, u8* out, const char* fmt, ...)
{
    u8* dst;
    int base = 210;
    int n;
    int len;
    char buf[0x100];
    va_list args;
    u8 c;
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
    dst = out;
    for (i = 0; i < len && n < max;) {
        size = 0;
        p = (u8*) buf + i;
        cell = -1;
        c = p[0];
        if (c >= 0x20 && c <= 0x7E) {
            size = 1;
        }
        if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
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
            if (c >= '0' && c <= '9') {
                cell = c + base;
                cell -= '0';
            } else if (c >= 'A' && c <= 'Z') {
                cell = c + 0x73;
            } else if (c >= 'a' && c <= 'z') {
                cell = c + 0x53;
            } else if (c == '.') {
                cell = 0xCE;
            } else if (c == '?') {
                cell = 0xCF;
            } else if (c == '!') {
                cell = 0xD0;
            } else if (c == '-') {
                cell = 0xD0;
            } else if (c == '/') {
                cell = 0xAB;
            } else if (c == ' ') {
                cell = 0xB3;
            }
        } else {
            tp = kana_sjis;
            for (j = 0; j < sizeof(kana_sjis); j += 2, tp += 2) {
                if (c == tp[0] && p[1] == tp[1]) {
                    break;
                }
            }
            if (j >= 0 && j < sizeof(kana_sjis)) {
                cell = j / 2;
            }
        }
        if (cell >= 0) {
            *dst++ = cell;
            n++;
        }
        i += size;
    }
    return n;
}

void fn_800ABB84(int icon, f32 x, f32 y, f32 sx, f32 sy, u8 alpha)
{
    static const GXColor tc = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tmp = tc;

    tmp.a = alpha;
    color = tmp;
    fn_800ABB34(icon, 0, &color, x, y, sx, sy);
}

void fn_800ABB5C(int icon, GXColor* color, f32 x, f32 y, f32 sx, f32 sy)
{
    fn_800ABB34(icon, 0, color, x, y, sx, sy);
}

void fn_800ABB34(int icon, int layer, GXColor* color, f32 x, f32 y, f32 sx, f32 sy)
{
    fn_800AB654(icon, layer, color, x, y, sx, sy, 0.0f);
}

int fn_800AB654(int icon, int layer, GXColor* color, f32 x, f32 y, f32 sx, f32 sy, f32 rot)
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
    {
        Vec a = { 0.0f, 0.0f, 633.0f };
        Vec b = { 0.0f, 0.0f, 633.0f };
        Vec c = { 0.0f, 0.0f, 633.0f };
        Vec d = { 0.0f, 0.0f, 633.0f };

        a.x = -sx;
        a.y = -sy;
        b.x = sx;
        b.y = -sy;
        c.x = sx;
        c.y = sy;
        d.x = -sx;
        d.y = sy;
        x -= 320.0f;
        y -= 240.0f;
        pts[0] = a;
        pts[1] = b;
        pts[2] = c;
        pts[3] = d;
    }
    if ((rot >= 0.0f ? rot : -rot) >= 0.000001f) {
        MTXRotRad(m, 'z', rot);
        PSMTXMultVecArray(m, pts, pts, 4);
    }
    p.hdr.flags = 0x806;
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
    p.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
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

void fn_800AB618(u32 secs, int x, int y, int alpha)
{
    static const GXColor tc = { 0x80, 0x80, 0x80, 0 };
    GXColor color;
    GXColor tmp = tc;

    tmp.a = alpha;
    color = tmp;
    fn_800AB06C(secs, x, y, &color);
}

int fn_800AB06C(u32 secs, int x, int y, GXColor* color)
{
    u32 t;
    HudQuad2Prim q;
    Vec corners[4];
    Mtx m;
    u32 ma[2] = { 60, 12 };
    u32 mb[3] = { 60, 3600, 43200 };
    TplDescriptor* tex[4];
    Vec pos2;
    Vec rot2;
    TplImage* img;
    int x0;
    int y0;
    int i;
    int ang;
    HudQuad4Prim p;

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
    if ((tex[i + 1] = asset_get_image(0, 0, 11)) == NULL) {
        return 0;
    }
    img = tex[2]->image;
    x0 = (int) ((f32) x - (320.0f + (f32) (int) ((u32) img->width >> 1)));
    y0 = (int) ((f32) y - (240.0f + (f32) (int) ((u32) img->height >> 1)));
    q.hdr.flags = 0x807;
    q.hdr.tag = 0x48;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9DBULL;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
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
    prim_set_tex_keep_mode(&q.hdr, (GameTexBuf*) tex[2], 0);
    q.p0.x = (f32) x0;
    q.p0.y = (f32) y0;
    q.p1.x = (f32) (x0 + img->width);
    q.p1.y = (f32) (y0 + img->height);
    gfx_draw_prim(&q.hdr);
    p.hdr.flags = 0x806;
    p.hdr.count_m1 = 3;
    p.hdr.tag = 0x70;
    p.hdr.tex_layers = 0;
    p.hdr.vtx_prog = 0x9D9D9D9DBULL;
#ifdef TARGET_PC
    p.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    p.hdr.next = NULL;
#endif
    prim_set_blend_mode(&p.hdr, 0);
    prim_set_mtx(&p.hdr, 1);
    t = secs % mb[2];
    {
        GfxUV uv0 = { 0.0f, 0.0f };
        GfxUV uv1 = { 1.0f, 0.0f };
        GfxUV uv2 = { 1.0f, 1.0f };
        GfxUV uv3 = { 0.0f, 1.0f };
        Vec pos = { 0.0f, 0.0f, -633.0f };

        pos.x = 64.0f + (f32) x0;
        pos.y = -(54.0f + (f32) y0);
        p.color = *color;
        p.v[0].uv = uv0;
        p.v[1].uv = uv1;
        p.v[2].uv = uv2;
        p.v[3].uv = uv3;
        pos2 = pos;
    }
    for (i = 1; i >= 0; i--) {
        Vec rt = { 0.0f, 0.0f, 0.0f };
        f32 hw;
        f32 hh;

        ang = 0x10000 - (int) ((t << 16) / (mb[i] * ma[i]));
        rt.z = 3.1415927f * (f32) ang / 32768.0f;
        rot2 = rt;
        prim_set_tex_keep_mode(&p.hdr, (GameTexBuf*) tex[i], 0);
        img = tex[i]->image;
        hh = (f32) (int) ((u32) img->height >> 1);
        hw = (f32) (int) ((u32) img->width >> 1);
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
        t %= mb[i];
    }
    return 1;
}

void fn_800AAED8(TextBlock* block)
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

void fn_800AAE38(TextBlock* block, int page, int slot_len, void* text, int style, int lit, u8 color)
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

void fn_800AADB0(TextBlock* block, int page, int slot, u16 msg, int style, int lit, u8 color)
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
/* Prompt rows of the text block, for the mouse (port/src/port_mouse_ui.c): row `slot` of page k (0 = page_a) was laid out with its frame at (x, y), width w (pixels), icon style, lit and alpha. */
void port_text_prompt_note(const TextBlock* block, int page_k, int slot, int x, int y, int w, int style, int lit, int alpha);

#endif
void fn_800AA4FC(TextBlock* block, int x, int y, int page_a, int page_b)
{
    GXColor shade = { 0, 0, 0x30, 0x80 };
    u8* pages[2];
#ifdef TARGET_PC
    /* x64: a TextSlot is 16 bytes (it holds a pointer) and its bit-fields are in host order, so the console's raw 8-byte slot offsets
     * do not fit. The two pages are copied into the console layout (text pointer aside, bytes 4..7 = len, color, flags with valid in bit 0,
     * lit in bit 1 and style in bits 2..7) and everything below reads that copy. */
    u8 shadow[2][64];
    void* texts[2][8];
#endif
    int maxlen[2] = { 0, 0 };
    int indent[2] = { 0, 0 };
    TextLine lines[2][8];
    TextLine* ln;
    int p;
    int s;
    int off;
    int k;
    int yy;

    if (block != NULL && page_a >= 0 && page_a < 4 && page_b >= 0 && page_b < 4) {
#ifdef TARGET_PC
        {
            int pg;

            for (pg = 0; pg < 2; pg++) {
                const TextSlot* ts = block->slot[pg == 0 ? page_a : page_b];
                int si;

                memset(shadow[pg], 0, sizeof(shadow[pg]));
                for (si = 0; si < 8; si++, ts++) {
                    u16 l = ts->len;

                    texts[pg][si] = ts->text;
                    memcpy(&shadow[pg][si * 8 + 4], &l, 2);
                    shadow[pg][si * 8 + 6] = ts->color;
                    shadow[pg][si * 8 + 7] = (u8) (ts->valid | (ts->lit << 1) | (ts->style << 2));
                }
                pages[pg] = shadow[pg];
            }
        }
#else
        pages[0] = (u8*) block + (page_a << 6);
        pages[1] = (u8*) block + (page_b << 6);
#endif
        for (p = 0; p < 2; p++) {
            ln = lines[p];
            off = 0;
            for (s = 0; s < 8; s++, off += 8, ln++) {
                u8 fl;

                ln->count = 0;
                fl = pages[p][off + 7];
                if (fl & 1) {
                    int v = (fl >> 1) & 1 ? 0x80 : 0x20;
                    u8* sl = pages[p] + off;
                    u16 len;

                    ln->tint[0].b = v;
                    ln->tint[0].g = v;
                    ln->tint[0].r = v;
                    ln->tint[0].a = pages[p][off + 6];
                    ln->tint[1].b = v;
                    ln->tint[1].g = v;
                    ln->tint[1].r = v;
                    ln->tint[1].a = 0x80;
                    ln->scale = 24.0f;
                    len = *(u16*) (sl + 4);
                    if (len & 0x4000) {
#ifdef TARGET_PC
                        u16* src = (u16*) texts[p][s];
#else
                        u16* src = *(u16**) sl;
#endif
                        u16* dst = ln->codes;

                        ln->count = len & 0x1FFF;
                        for (k = 0; k < ln->count; k++) {
                            *dst++ = *src++;
                        }
                    } else if (len & 0x1FFF) {
                        ln->count = fn_800911B8(0x100, ln->codes, len);
#ifdef TARGET_PC
                    } else if (texts[p][s] != NULL) {
                        ln->count = fn_80090D1C(0x100, ln->codes, 0, texts[p][s]);
                    }
#else
                    } else if (*(void**) sl != NULL) {
                        ln->count = fn_80090D1C(0x100, ln->codes, 0, *(void**) sl);
                    }
#endif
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
        if (maxlen[0] > 10) {
            indent[0] = (maxlen[0] - 10) * 12;
        }
        if (maxlen[1] > 10) {
            indent[1] = (maxlen[1] - 10) * 12;
        }
        yy = y;
        off = 0;
        for (s = 0; s < 8; s++, yy += 0x20, off += 8) {
            if (lines[0][s].count != 0 || lines[1][s].count != 0) {
                int big = lines[0][s].count < lines[1][s].count;
                int small = big ^ 1;
                TextLine* lg = &lines[big][s];
                TextLine* sm = &lines[small][s];

#ifdef TARGET_PC
                for (k = 0; k < 2; k++) {
                    if (lines[k][s].count != 0) {
                        port_text_prompt_note(block, k, s, x - indent[k], yy, lines[k][s].width + 0x38, (pages[k][off + 7] >> 2) & 0x3F,
                                              (pages[k][off + 7] >> 1) & 1, lines[k][s].tint[0].a);
                    }
                }
#endif
                if (lg->count == sm->count && ((pages[big][off + 7] >> 1) & 1) == ((pages[small][off + 7] >> 1) & 1)) {
                    fn_800ACAE4(0, &lg->tint[1], (f32) (x - indent[big]), (f32) yy, (f32) (lg->width + 0x38), 0.0f);
                } else {
                    if (sm->count != 0) {
                        int any = 0;

                        if (indent[0] != 0 || indent[1] != 0) {
                            any = 1;
                        }
                        k = any == 0;
                        if (lg->count == 0) {
                            k = 0;
                        }
                        fn_800ACAE4(0, &sm->tint[k], (f32) (x - indent[small]), (f32) yy, (f32) (sm->width + 0x38), 0.0f);
                    }
                    if (lg->count != 0) {
                        fn_800ACAE4(0, &lg->tint[0], (f32) (x - indent[big]), (f32) yy, (f32) (lg->width + 0x38), 0.0f);
                    }
                }
                if (lg->count != 0 && sm->count != 0 && ((pages[big][off + 7] >> 1) & 1) == ((pages[small][off + 7] >> 1) & 1) &&
                    ((pages[big][off + 7] >> 2) & 0x3F) == ((pages[small][off + 7] >> 2) & 0x3F) && indent[big] == indent[small]) {
                    fn_800ABB5C((pages[big][off + 7] >> 2) & 0x3F, &lg->tint[1], (f32) (x - indent[big] + 0x10), (f32) (yy + 0x10), -1.0f, -1.0f);
                } else {
                    if (sm->count != 0) {
                        fn_800ABB5C((pages[small][off + 7] >> 2) & 0x3F, &sm->tint[0], (f32) (x - indent[small] + 0x10), (f32) (yy + 0x10), -1.0f, -1.0f);
                    }
                    if (lg->count != 0) {
                        fn_800ABB5C((pages[big][off + 7] >> 2) & 0x3F, &lg->tint[0], (f32) (x - indent[big] + 0x10), (f32) (yy + 0x10), -1.0f, -1.0f);
                    }
                }
                if (lines[1][s].count == lines[0][s].count && ((pages[0][off + 7] >> 1) & 1) == ((pages[1][off + 7] >> 1) & 1) && indent[0] == indent[1]) {
                    int same = 0;

                    for (k = 0; k < lines[0][s].count; k++) {
                        if (lines[1][s].codes[k] != lines[0][s].codes[k]) {
                            break;
                        }
                        same++;
                    }
                    if (same >= lines[0][s].count) {
                        shade.a = lines[0][s].tint[1].a;
                        fn_80091810(&shade, lines[0][s].count, lines[0][s].codes, (f32) (x - indent[0] + 0x2A), (f32) (yy + 6), lines[0][s].scale, -1.0f, 0.0f);
                        fn_80091810(&lines[0][s].tint[1], lines[0][s].count, lines[0][s].codes, (f32) (x - indent[0] + 0x28), (f32) (yy + 4), lines[0][s].scale, -1.0f, 0.0f);
                        continue;
                    }
                }
                for (k = 0; k < 2; k++) {
                    ln = &lines[k][s];
                    if (ln->count != 0) {
                        shade.a = ln->tint[0].a;
                        fn_80091810(&shade, ln->count, ln->codes, (f32) (x - indent[k] + 0x2A), (f32) (yy + 6), ln->scale, -1.0f, 0.0f);
                        fn_80091810(&ln->tint[0], ln->count, ln->codes, (f32) (x - indent[k] + 0x28), (f32) (yy + 4), ln->scale, -1.0f, 0.0f);
                    }
                }
            }
        }
    }
}

void fn_800AA4B0(void)
{
    SelRectState* s = &lbl_801BF3E8;
    SelRect* r = s->rect;
    int i;

    for (i = 0; i < 32; i++, r++) {
        r->frames = 0;
    }
    s->phase = 0;
}

void fn_800AA484(void)
{
    lbl_801BF3E8.phase++;
    if (lbl_801BF3E8.phase >= 4) {
        lbl_801BF3E8.phase = 0;
    }
}

void fn_800AA404(int group, int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1, u32 color)
{
    fn_800AA320(0, group, x0, y0, w0, h0, x1, y1, w1, h1, color);
}

int fn_800AA320(int now, int group, int x0, int y0, int w0, int h0, int x1, int y1, int w1, int h1, u32 color)
{
    SelRect* r;
    int i;

    r = lbl_801BF3E8.rect;
    if (now == 0 && x0 == x1 && y0 == y1 && w0 == w1 && h0 == h1) {
        fn_800A9AB8(x0, y0, w0, h0, color);
        return 1;
    }
    for (i = 0; i < 32; i++, r++) {
        if (r->frames == 0) {
            r->from[0] = x0;
            r->from[1] = y0;
            r->from[2] = w0;
            r->from[3] = h0;
            r->to[0] = x1;
            r->to[1] = y1;
            r->to[2] = w1;
            r->to[3] = h1;
            r->color = color;
            r->frames = 5;
            r->group = group;
            return 1;
        }
    }
    return 0;
}

int fn_800AA010(int group)
{
    int j;
    SelRectState* s = &lbl_801BF3E8;
    u8 snap[32];
    int ret = 0;
    int pass;
    int i;
    SelRect* r;
    f32 t;
    f32 u;
    int x;
    int y;
    int w;
    int h;
    u32 color;

    r = s->rect;
    for (i = 0; i < 32; i++, r++) {
        snap[i] = r->frames;
    }
    for (pass = 1; pass <= 5; pass++) {
        r = s->rect;
        for (j = 0; j < 32; j++, r++) {
            if (snap[j] == pass && (group < 0 || r->group == group)) {
                u8 f = r->frames;

                t = (f32) f / 5.0f;
                color = r->color;
                u = 1.0f - t;
                x = (int) ((f32) r->from[0] * t + (f32) r->to[0] * u);
                y = (int) ((f32) r->from[1] * t + (f32) r->to[1] * u);
                w = (int) ((f32) r->from[2] * t + (f32) r->to[2] * u);
                h = (int) ((f32) r->from[3] * t + (f32) r->to[3] * u);
                r->frames--;
                if (r->from[0] == r->to[0] && r->from[1] == r->to[1] && r->from[2] == r->to[2] && r->from[3] == r->to[3]) {
                    {
                        int a = (int) (color & 0xFF) * r->frames / 5;

                        color &= ~0xFF;
                        color |= a;
                    }
                } else {
                    fn_800AA320(1, r->group, x, y, w, h, x, y, w, h, r->color);
                }
                fn_800A9AB8(x, y, w, h, color);
                ret = 1;
            }
        }
    }
    return ret;
}

int fn_800A9F10(int group)
{
    SelRect* r = lbl_801BF3E8.rect;
    int i;

    for (i = 0; i < 32; i++, r++) {
        if (r->frames != 0 && (group < 0 || r->group == group) &&
            (r->from[0] != r->to[0] || r->from[1] != r->to[1] || r->from[2] != r->to[2] || r->from[3] != r->to[3])) {
            return 1;
        }
    }
    return 0;
}

void fn_800A9AB8(int x, int y, int w, int h, u32 color)
{
    int x1;
    int y1;
    TplImage* img;
    TplDescriptor* desc = asset_get_image(0, 1, 4);
    f32 phase = (f32) lbl_801BF3E8.phase / 4.0f;
    DrawQuad q;

    if (desc != NULL) {
        img = desc->image;
        x = (int) ((f32) x - 320.0f);
        y = (int) ((f32) y - 240.0f);
        fn_800A00FC(0x30, 5);
        q.flags = 0x802;
        q.tag = 0x48;
        q.layers = 1;
        q.extra = 0;
        q.unkC = 0x9D9DB;
        q.unk8 = 0;
        q.unk4 = 0;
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
        fn_800A00FC(-1, -1);
    }
}

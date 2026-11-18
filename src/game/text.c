#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <game/text.h>
#include <game/align.h>
#include <game/asset_path.h>
#include <game/camera.h>

/* Message index and text blob (rodata of a data-only unit, see text.h). */
extern const u32 text_msg_index[];
extern u16 text_bank[];
extern u8 font_image[];

TextState text_state;

/* Shift-JIS full-width forms of ASCII 0x20..0x7E, two bytes each (190 bytes + NUL). */
static const u8 sjis_ascii[] =
    "\x81\x40\x81\x49\x81\x68\x81\x94\x81\x90\x81\x93\x81\x95\x81\x66"
    "\x81\x69\x81\x6A\x81\x96\x81\x7B\x81\x43\x81\x7C\x81\x44\x81\x5E"
    "\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56"
    "\x82\x57\x82\x58\x81\x46\x81\x47\x81\x83\x81\x81\x81\x84\x81\x48"
    "\x81\x97\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66"
    "\x82\x67\x82\x68\x82\x69\x82\x6A\x82\x6B\x82\x6C\x82\x6D\x82\x6E"
    "\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73\x82\x74\x82\x75\x82\x76"
    "\x82\x77\x82\x78\x82\x79\x81\x6D\x81\x8F\x81\x6E\x81\x4F\x81\x51"
    "\x81\x65\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87"
    "\x82\x88\x82\x89\x82\x8A\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F"
    "\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97"
    "\x82\x98\x82\x99\x82\x9A\x81\x6F\x81\x62\x81\x70\x81\x60";

static const GXColor col_c0 = { 0x80, 0x80, 0x80, 0x80 };
static const u8 zeros_c4[0x80] = { 0 };

/* Sets up the text layer: depth of camera 0, a 640 by 480 screen and the newline and space codes from messages 0 and 1.
   Returns 0. */
int text_init(void)
{
    text_set_depth(0);
    text_set_screen_size(640, 480);
    text_state.newline_code = text_bank[text_msg_index[0]] & 0x1FFF;
    text_state.space_code = text_bank[text_msg_index[1]] & 0x1FFF;
    return 0;
}

/* Glyph code of a line break (from message 0). */
u16 text_newline_code(void)
{
    return text_state.newline_code;
}

/* Glyph code of a space (from message 1). */
u16 text_space_code(void)
{
    return text_state.space_code;
}

/* Registers the font image as asset kind 8. */
void text_register_font(void)
{
    asset_register(8, 0, 0, (TplPalette*) font_image);
}

/* Sets the depth of the text quads to the HUD depth of camera `arg`. */
void text_set_depth(int arg)
{
    text_state.depth = cam_hud_depth(arg);
}

/* Sets the screen size of the text layer, rounded up to a multiple of 32. */
void text_set_screen_size(int w, int h)
{
    text_state.screen_w = ALIGN32(w);
    text_state.screen_h = ALIGN32(h);
}

/* Fills count words at dst with value. */
void game_fill_words(u32* dst, u32 value, u32 count)
{
    while (count--) {
        *dst++ = value;
    }
}

/* Draws a message in white with the given alpha, at natural glyph size. */
int text_draw_msg_alpha_at(u8 alpha, int msg, f32 x, f32 y)
{
    GXColor color;
    GXColor tinted = { 0x80, 0x80, 0x80, 0x00 };

    tinted.a = alpha;
    color = tinted;
    return text_draw_msg_layer(0, &color, msg, x, y, -1.0f, -1.0f, 0.0f);
}

/* Draws a message in a colour at natural glyph size. */
int text_draw_msg_at(GXColor* color, int msg, f32 x, f32 y)
{
    return text_draw_msg_layer(0, color, msg, x, y, -1.0f, -1.0f, 0.0f);
}

/*
 * Not in the DOL: the alpha variant of text_draw_msg, stripped by the linker as
 * nothing calls it. Its colour template is the unused one in .rodata between
 * those of text_draw_msg_alpha_at and text_draw_codes_alpha_at, so it is kept here.
 * Matching shape: docs/hard-functions.md, text_msg_alpha_dead.
 */
int text_msg_alpha_dead(u8 alpha, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    GXColor color;
    GXColor tinted = { 0x80, 0x80, 0x80, 0x00 };

    tinted.a = alpha;
    color = tinted;
    return text_draw_msg_layer(0, &color, msg, x, y, sx, sy, spacing);
}

/* Draws a message on layer 0. */
int text_draw_msg(GXColor* color, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    return text_draw_msg_layer(0, color, msg, x, y, sx, sy, spacing);
}

/* Draws a message (up to 256 glyphs) on a blend layer. */
int text_draw_msg_layer(int layer, GXColor* color, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    u16 codes[0x100];
    int count = text_get_message(0x100, codes, msg);

    return text_draw_codes_layer(layer, color, count, codes, x, y, sx, sy, spacing);
}

/* Draws glyph codes in white with the given alpha, at natural size. */
int text_draw_codes_alpha_at(u8 alpha, int count, u16* codes, f32 x, f32 y)
{
    GXColor color;
    GXColor tinted = { 0x80, 0x80, 0x80, 0x00 };

    tinted.a = alpha;
    color = tinted;
    return text_draw_codes_layer(0, &color, count, codes, x, y, -1.0f, -1.0f, 0.0f);
}

/* Draws glyph codes in a colour at natural size. */
int text_draw_codes_at(GXColor* color, int count, u16* codes, f32 x, f32 y)
{
    return text_draw_codes_layer(0, color, count, codes, x, y, -1.0f, -1.0f, 0.0f);
}

/* Draws glyph codes in white with the given alpha. */
int text_draw_codes_alpha(u8 alpha, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    GXColor color;
    GXColor tinted = { 0x80, 0x80, 0x80, 0x00 };

    tinted.a = alpha;
    color = tinted;
    return text_draw_codes_layer(0, &color, count, codes, x, y, sx, sy, spacing);
}

/* Draws glyph codes on layer 0. */
int text_draw_codes(GXColor* color, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    return text_draw_codes_layer(0, color, count, codes, x, y, sx, sy, spacing);
}

/* Draws count glyph codes at (x, y) in screen pixels; negative sx and sy take the natural size, and spacing is taken
   off every advance. Returns 0 when there is nothing to draw. */
int text_draw_codes_layer(int layer, GXColor* color, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    TextState* ts = &text_state;
    f32 cell;
    DrawQuad q;
    f32 cw;
    f32 ch;
    f32 cx = 0.0f;
    f32 maxw = 0.0f;
    f32 cy = 0.0f;
    int i;
    f32 px;
    f32 py;

    if (color == NULL || count == 0 || codes == NULL) {
        return 0;
    }
    q.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    q.tag = 0x48;
    q.layers = 1;
    q.extra = 0;
    q.vtx_prog_lo = 0x9D9DB;
    q.vtx_prog_hi = 0;
    q.next = 0;
    q.flags |= GFX_PRIM_Z_ALWAYS;
    x -= 320.0f;
    y -= 240.0f;
    prim_set_blend_mode((GfxPrim*) &q, layer);
    prim_set_mtx((GfxPrim*) &q, 2);
    q.tex0.color = *color;
    q.z0 = 633.0f;
    q.z1 = 633.0f;
    for (i = 0; i < count; i++) {
        u16 raw = *codes++;
        u16 code = raw & 0x1FFF;
        int gw = 24;
        f32 fgw;
        f32 unit;

        if (raw & 0x2000) {
            gw = 12;
        }
        fgw = (f32) gw;
        unit = fgw / 24.0f;
        if (sx >= 0.0f) {
            cw = sx * unit;
        } else {
            cw = fgw;
        }
        if (sy >= 0.0f) {
            ch = sy;
        } else {
            ch = 24.0f;
        }
        if (code == ts->newline_code) {
            cy += ch;
            cx = 0.0f;
        } else {
            int col = (code % 10) * 24;
            int row = (code / 10 % 10) * 24;
            TplDescriptor* image = asset_get_image(8, 0, code / 100);
            f32 tw = (f32) image->image->width;
            f32 th = (f32) image->image->height;

            cell = 24.0f;
            prim_set_tex_keep_mode((GfxPrim*) &q, (GameTexBuf*) image, 0);
            px = x + cx;
            py = y + cy;
            q.x0 = px;
            q.y0 = py;
            q.tex0.u = (f32) col / tw;
            q.tex0.v = (f32) row / th;
            q.uv1.u = ((f32) col + fgw) / tw;
            q.uv1.v = ((f32) row + cell) / th;
            q.tex0.v = q.tex0.v + 1.0f / th;
            q.x1 = cw + px;
            q.y1 = ch + py;
            gfx_draw_prim((GfxPrim*) &q);
            cx += cw - spacing;
            if (maxw < cx) {
                maxw = cx;
            }
        }
    }
    return 1;
}

/* Measures count glyph codes into *w and *h with the same size rules as the draw. Returns 0 when there is nothing to
   measure. */
int text_measure(int count, u16* codes, f32* w, f32* h, f32 sx, f32 sy, f32 spacing)
{
    int gw;
    u32 code;
    int i;
    u16 raw;
    TextState* ts = &text_state;
    f32 cw;
    f32 ch;
    f32 unit;
    f32 cx = 0.0f;
    f32 maxw = 0.0f;
    f32 height = 0.0f;

    if (w == NULL && h == NULL) {
        return 0;
    }
    if (w != NULL) {
        *w = 0.0f;
    }
    if (h != NULL) {
        *h = 0.0f;
    }
    if (count == 0 || codes == NULL) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        raw = *codes++;
        code = raw & 0x1FFF;
        gw = 24;
        if (raw & 0x2000) {
            gw = 12;
        }
        cw = (f32) gw;
        unit = cw / 24.0f;
        if (sx >= 0.0f) {
            cw = sx * unit;
        }
        if (sy >= 0.0f) {
            ch = sy;
        } else {
            ch = 24.0f;
        }
        if (code == ts->newline_code) {
            height += ch;
            cx = 0.0f;
        } else {
            cx += cw - spacing;
            if (maxw < cx) {
                maxw = cx;
            }
        }
    }
    if (maxw <= 0.0f) {
        return 0;
    }
    maxw += spacing;
    sy = (sy >= 0.0f) ? sy : 24.0f;
    height += sy;
    if (w != NULL) {
        *w = maxw;
    }
    if (h != NULL) {
        *h = height;
    }
    return 1;
}

/* Expands message `index` into at most max glyph codes. Returns the number written. */
int text_get_message(int max, u16* out, int index)
{
    u32 off = text_msg_index[index];
    u16* p = text_bank + off;
    int count = 0;

    for (;;) {
        int n = text_expand_node(p, max, &count, out);
        if (p[n - 1] & 0x8000) {
            break;
        }
        p += n;
    }
    return count;
}

/* Expands one node of a message into glyph codes. Returns the number of halfwords the node takes. */
int text_expand_node(u16* node, int max, int* count, u16* out)
{
    int pos;
    int used = 1;
    u16 head = node[0];

    if (head & 0x4000) {
        int left = head & 0x3F;
        u16* sub = text_bank + text_msg_index[node[1] & 0x3FFF];

        sub += (head >> 6) & 0x7F;
        while (left != 0) {
            int n = text_expand_node(sub, max, count, out);
            if (sub[n - 1] & 0x8000) {
                break;
            }
            sub += n;
            left -= n;
        }
        used = 2;
    } else {
        pos = *count;
        if (pos < max) {
            *count = pos + 1;
            out[pos] = head & 0x3FFF;
        }
    }
    return used;
}

/* printf to the screen: formats into glyph codes and draws them in white with the given alpha. Returns 0 for a NULL
   format. */
int text_printf(u8 alpha, int style, const char* fmt, f32 x, f32 y, ...)
{
    char buf[0x100];
    u16 codes[0x100];
    va_list args;

    if (fmt == NULL) {
        return 0;
    }
    va_start(args, y);
    vsnprintf(buf, 0x100, fmt, args);
    return text_draw_codes_alpha_at(alpha, text_format_codes(0x100, codes, style, buf), codes, x, y);
}

/* printf into glyph codes. ASCII and Shift-JIS convert to the font's glyphs; style 0 uses the half-width glyphs.
   Returns the number of codes. */
int text_format_codes(int max, u16* out, int style, const char* fmt, ...)
{
    int base_a = (text_bank[text_msg_index[2]] & 0x1FFF) | 0x2000;
    int base_b = text_bank[text_msg_index[3]] & 0x1FFF;
    char buf[0x100];
    va_list args;
    int n = 0;
    int len;
    u8 ch;
    int i;
    u8* p;
    int size;
    int code;
    const u8* tp;
    int j;

    if (fmt == NULL) {
        return 0;
    }
    va_start(args, fmt);
    vsnprintf(buf, 0x100, fmt, args);
    len = strlen(buf);
    for (i = 0; i < len && n < max;) {
        size = 0;
        code = -1;
        p = (u8*) buf + i;
        ch = p[0];

        if (ch >= 0x20 && ch <= 0x7E) {
            size = 1;
        }
        if ((ch >= 0x81 && ch <= 0x9F) || (ch >= 0xE0 && ch <= 0xFC)) {
            u8 c1 = p[1];
            if ((c1 >= 0x40 && c1 <= 0x7E) || (c1 >= 0x80 && c1 <= 0xFC)) {
                size = 2;
            }
        }
        if (size == 0) {
            i += 1;
            continue;
        }
        if (size == 1) {
            code = ch - 0x20;
        } else {
            tp = sjis_ascii;
            for (j = 0; j < sizeof(sjis_ascii); j += 2, tp += 2) {
                if (ch == tp[0] && p[1] == tp[1]) {
                    break;
                }
            }
            if (j >= 0 && j < sizeof(sjis_ascii)) {
                code = j / 2;
            }
        }
        if (code >= 0) {
            out[n++] = code + (style != 0 ? base_b : base_a);
        }
        i += size;
    }
    return n;
}

/* Fills a screen rectangle; a NULL colour uses the default dark colour. Returns 1. */
int text_draw_box(int x, int y, int w, int h, GXColor* color)
{
    static const GXColor col_default = { 0x40, 0x20, 0x20, 0x80 };
    TextState* ts = &text_state;
    DrawRect rect;

    if (color == NULL) {
        color = (GXColor*) &col_default;
    }
    rect.flags = 7;
    rect.tag = 0x30;
    rect.layers = 1;
    rect.extra = 0;
    rect.vtx_prog_lo = 0x99B;
    rect.vtx_prog_hi = 0;
    rect.next = 0;
    prim_set_blend_mode((GfxPrim*) &rect, 0);
    prim_set_mtx((GfxPrim*) &rect, 2);
    rect.color = *color;
    rect.x0 = (f32) x - 320.0f;
    rect.y0 = (f32) y - 240.0f;
    rect.z0 = ts->depth;
    rect.x1 = (f32) (x + w) - 320.0f;
    rect.y1 = (f32) (y + h) - 240.0f;
    rect.z1 = ts->depth;
    gfx_draw_prim((GfxPrim*) &rect);
    return 1;
}

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <game/text.h>

/* From other game units (not matched yet); move to their headers later. */
u16** asset_get_image(u8 kind, u8 sub, int index);                 /* asset_path.c: image entry (first word points at a {height, width} header) */
int asset_register(u8 kind, u8 sub, u8* name, void* table);       /* asset_path.c: registers an asset table */
f32 cam_hud_depth(int slot);                                      /* camera.c: depth of the slot's camera */

/* Message index and text blob (rodata of a data-only unit, see text.h). */
extern const u32 lbl_800ECAA0[];
extern u16 lbl_800F157C[];
extern u8 lbl_80148EBC[];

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

int fn_80091B80(void)
{
    fn_80091B00(0);
    fn_80091ADC(640, 480);
    text_state.newline_code = lbl_800F157C[lbl_800ECAA0[0]] & 0x1FFF;
    text_state.space_code = lbl_800F157C[lbl_800ECAA0[1]] & 0x1FFF;
    return 0;
}

u16 fn_80091B70(void)
{
    return text_state.newline_code;
}

u16 fn_80091B60(void)
{
    return text_state.space_code;
}

void fn_80091B2C(void)
{
    asset_register(8, 0, 0, lbl_80148EBC);
}

void fn_80091B00(int arg)
{
    text_state.depth = cam_hud_depth(arg);
}

void fn_80091ADC(int w, int h)
{
    text_state.screen_w = (w + 0x1F) & ~0x1F;
    text_state.screen_h = (h + 0x1F) & ~0x1F;
}

void fn_80091A84(u32* dst, u32 value, u32 count)
{
    while (count--) {
        *dst++ = value;
    }
}

int fn_80091A30(u8 alpha, int msg, f32 x, f32 y)
{
    GXColor color;
    GXColor tmp = { 0x80, 0x80, 0x80, 0x00 };

    tmp.a = alpha;
    color = tmp;
    return fn_80091938(0, &color, msg, x, y, -1.0f, -1.0f, 0.0f);
}

int fn_800919F0(GXColor* color, int msg, f32 x, f32 y)
{
    return fn_80091938(0, color, msg, x, y, -1.0f, -1.0f, 0.0f);
}

/*
 * Not in the DOL: the alpha variant of fn_800919C4, stripped by the linker as
 * nothing calls it. Its colour template is the unused one in .rodata between
 * those of fn_80091A30 and fn_800918E0, so it is kept here (stand-in).
 */
int text_msg_alpha_dead(u8 alpha, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    GXColor color;
    GXColor tmp = { 0x80, 0x80, 0x80, 0x00 };

    tmp.a = alpha;
    color = tmp;
    return fn_80091938(0, &color, msg, x, y, sx, sy, spacing);
}

int fn_800919C4(GXColor* color, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    return fn_80091938(0, color, msg, x, y, sx, sy, spacing);
}

int fn_80091938(int layer, GXColor* color, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    u16 codes[0x100];
    int count = fn_800911B8(0x100, codes, msg);

    return fn_800913E0(layer, color, count, codes, x, y, sx, sy, spacing);
}

int fn_800918E0(u8 alpha, int count, u16* codes, f32 x, f32 y)
{
    GXColor color;
    GXColor tmp = { 0x80, 0x80, 0x80, 0x00 };

    tmp.a = alpha;
    color = tmp;
    return fn_800913E0(0, &color, count, codes, x, y, -1.0f, -1.0f, 0.0f);
}

int fn_80091894(GXColor* color, int count, u16* codes, f32 x, f32 y)
{
    return fn_800913E0(0, color, count, codes, x, y, -1.0f, -1.0f, 0.0f);
}

int fn_80091848(u8 alpha, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    GXColor color;
    GXColor tmp = { 0x80, 0x80, 0x80, 0x00 };

    tmp.a = alpha;
    color = tmp;
    return fn_800913E0(0, &color, count, codes, x, y, sx, sy, spacing);
}

int fn_80091810(GXColor* color, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    return fn_800913E0(0, color, count, codes, x, y, sx, sy, spacing);
}

int fn_800913E0(int layer, GXColor* color, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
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
    q.flags = 0x807;
    q.tag = 0x48;
    q.layers = 1;
    q.extra = 0;
    q.unkC = 0x9D9DB;
    q.unk8 = 0;
    q.unk4 = 0;
    q.flags |= 0x40000;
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
            u16** image = asset_get_image(8, 0, code / 100);
            f32 tw = (f32) (*image)[1];
            f32 th = (f32) (*image)[0];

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

int fn_80091250(int count, u16* codes, f32* w, f32* h, f32 sx, f32 sy, f32 spacing)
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

int fn_800911B8(int max, u16* out, int index)
{
    u32 off = lbl_800ECAA0[index];
    u16* p = lbl_800F157C + off;
    int count = 0;

    for (;;) {
        int n = fn_800910E0(p, max, &count, out);
        if (p[n - 1] & 0x8000) {
            break;
        }
        p += n;
    }
    return count;
}

int fn_800910E0(u16* node, int max, int* count, u16* out)
{
    int c;
    int used = 1;
    u16 head = node[0];

    if (head & 0x4000) {
        int left = head & 0x3F;
        u16* sub = lbl_800F157C + lbl_800ECAA0[node[1] & 0x3FFF];

        sub += (head >> 6) & 0x7F;
        while (left != 0) {
            int n = fn_800910E0(sub, max, count, out);
            if (sub[n - 1] & 0x8000) {
                break;
            }
            sub += n;
            left -= n;
        }
        used = 2;
    } else {
        c = *count;
        if (c < max) {
            *count = c + 1;
            out[c] = head & 0x3FFF;
        }
    }
    return used;
}

int fn_80090FE8(u8 alpha, int style, const char* fmt, f32 x, f32 y, ...)
{
    char buf[0x100];
    u16 codes[0x100];
    va_list args;

    if (fmt == NULL) {
        return 0;
    }
    va_start(args, y);
    vsnprintf(buf, 0x100, fmt, args);
    return fn_800918E0(alpha, fn_80090D1C(0x100, codes, style, buf), codes, x, y);
}

int fn_80090D1C(int max, u16* out, int style, const char* fmt, ...)
{
    int base_a = (lbl_800F157C[lbl_800ECAA0[2]] & 0x1FFF) | 0x2000;
    int base_b = lbl_800F157C[lbl_800ECAA0[3]] & 0x1FFF;
    char buf[0x100];
    va_list args;
    int n = 0;
    int len;
    u8 c;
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
        c = p[0];

        if (c >= 0x20 && c <= 0x7E) {
            size = 1;
        }
        if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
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
            code = c - 0x20;
        } else {
            tp = sjis_ascii;
            for (j = 0; j < sizeof(sjis_ascii); j += 2, tp += 2) {
                if (c == tp[0] && p[1] == tp[1]) {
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

int fn_80090BC4(int x, int y, int w, int h, GXColor* color)
{
    static const GXColor col_default = { 0x40, 0x20, 0x20, 0x80 };
    TextState* ts = &text_state;
    DrawRect r;

    if (color == NULL) {
        color = (GXColor*) &col_default;
    }
    r.flags = 7;
    r.tag = 0x30;
    r.layers = 1;
    r.extra = 0;
    r.unkC = 0x99B;
    r.unk8 = 0;
    r.unk4 = 0;
    prim_set_blend_mode((GfxPrim*) &r, 0);
    prim_set_mtx((GfxPrim*) &r, 2);
    r.color = *color;
    r.x0 = (f32) x - 320.0f;
    r.y0 = (f32) y - 240.0f;
    r.z0 = ts->depth;
    r.x1 = (f32) (x + w) - 320.0f;
    r.y1 = (f32) (y + h) - 240.0f;
    r.z1 = ts->depth;
    gfx_draw_prim((GfxPrim*) &r);
    return 1;
}

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <game/text.h>

/* From other game units (not matched yet); move to their headers later. */
u16** fn_8008FC84(u8 kind, u8 sub, int index);                 /* asset_path.c: image entry (first word points at a {height, width} header) */
int fn_80090AA8(u8 kind, u8 sub, u8* name, void* table);       /* asset_path.c: registers an asset table */
int fn_8009FA6C(void* quad, int layer);                         /* gxstate.c: binds a texture layer to a quad */
int fn_8009F914(DrawQuad* quad, u16** image, int layer);        /* gxstate.c: sets the image of a quad layer */
f32 fn_80093064(int slot);                                      /* camera.c: depth of the slot's camera */

/* Message index and text blob (rodata of a data-only unit, see text.h). */
extern u32 lbl_800ECAA0[];
extern u16 lbl_800F157C[];
extern u8 lbl_80148EBC[];

TextState text_state;

static const u8 sjis_table[96][2] = {
    { 0x81, 0x40 }, { 0x81, 0x49 }, { 0x81, 0x68 }, { 0x81, 0x94 },
    { 0x81, 0x90 }, { 0x81, 0x93 }, { 0x81, 0x95 }, { 0x81, 0x66 },
    { 0x81, 0x69 }, { 0x81, 0x6A }, { 0x81, 0x96 }, { 0x81, 0x7B },
    { 0x81, 0x43 }, { 0x81, 0x7C }, { 0x81, 0x44 }, { 0x81, 0x5E },
    { 0x82, 0x4F }, { 0x82, 0x50 }, { 0x82, 0x51 }, { 0x82, 0x52 },
    { 0x82, 0x53 }, { 0x82, 0x54 }, { 0x82, 0x55 }, { 0x82, 0x56 },
    { 0x82, 0x57 }, { 0x82, 0x58 }, { 0x81, 0x46 }, { 0x81, 0x47 },
    { 0x81, 0x83 }, { 0x81, 0x81 }, { 0x81, 0x84 }, { 0x81, 0x48 },
    { 0x81, 0x97 }, { 0x82, 0x60 }, { 0x82, 0x61 }, { 0x82, 0x62 },
    { 0x82, 0x63 }, { 0x82, 0x64 }, { 0x82, 0x65 }, { 0x82, 0x66 },
    { 0x82, 0x67 }, { 0x82, 0x68 }, { 0x82, 0x69 }, { 0x82, 0x6A },
    { 0x82, 0x6B }, { 0x82, 0x6C }, { 0x82, 0x6D }, { 0x82, 0x6E },
    { 0x82, 0x6F }, { 0x82, 0x70 }, { 0x82, 0x71 }, { 0x82, 0x72 },
    { 0x82, 0x73 }, { 0x82, 0x74 }, { 0x82, 0x75 }, { 0x82, 0x76 },
    { 0x82, 0x77 }, { 0x82, 0x78 }, { 0x82, 0x79 }, { 0x81, 0x6D },
    { 0x81, 0x8F }, { 0x81, 0x6E }, { 0x81, 0x4F }, { 0x81, 0x51 },
    { 0x81, 0x65 }, { 0x82, 0x81 }, { 0x82, 0x82 }, { 0x82, 0x83 },
    { 0x82, 0x84 }, { 0x82, 0x85 }, { 0x82, 0x86 }, { 0x82, 0x87 },
    { 0x82, 0x88 }, { 0x82, 0x89 }, { 0x82, 0x8A }, { 0x82, 0x8B },
    { 0x82, 0x8C }, { 0x82, 0x8D }, { 0x82, 0x8E }, { 0x82, 0x8F },
    { 0x82, 0x90 }, { 0x82, 0x91 }, { 0x82, 0x92 }, { 0x82, 0x93 },
    { 0x82, 0x94 }, { 0x82, 0x95 }, { 0x82, 0x96 }, { 0x82, 0x97 },
    { 0x82, 0x98 }, { 0x82, 0x99 }, { 0x82, 0x9A }, { 0x81, 0x6F },
    { 0x81, 0x62 }, { 0x81, 0x70 }, { 0x81, 0x60 }, { 0x00, 0x00 },
};

static const GXColor col_c0 = { 0x80, 0x80, 0x80, 0x80 };
static const u8 zeros_c4[0x80] = { 0 };
static const GXColor col_144 = { 0x80, 0x80, 0x80, 0x00 };
static const GXColor col_148 = { 0x80, 0x80, 0x80, 0x00 };
static const GXColor col_14c = { 0x80, 0x80, 0x80, 0x00 };
static const GXColor col_150 = { 0x80, 0x80, 0x80, 0x00 };
static const GXColor col_default = { 0x40, 0x20, 0x20, 0x80 };

int fn_80090BC4(int x, int y, int w, int h, GXColor* color)
{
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
    fn_8009FA6C(&r, 0);
    fn_8009FAD4((DrawQuad*) &r, 2);
    r.color = *color;
    r.x0 = (f32) x - 320.0f;
    r.y0 = (f32) y - 240.0f;
    r.z0 = text_state.depth;
    r.x1 = (f32) (x + w) - 320.0f;
    r.y1 = (f32) (y + h) - 240.0f;
    r.z1 = text_state.depth;
    fn_800A0C3C((DrawQuad*) &r);
    return 1;
}

int fn_80090D1C(int max, u16* out, int style, const char* fmt, ...)
{
    char buf[0x100];
    va_list args;
    int n;
    int len;
    int i;
    int j;
    u16 base_a = (lbl_800F157C[lbl_800ECAA0[2]] & 0x1FFF) | 0x2000;
    u16 base_b = lbl_800F157C[lbl_800ECAA0[3]] & 0x1FFF;

    n = 0;
    if (fmt == NULL) {
        return 0;
    }
    va_start(args, fmt);
    vsnprintf(buf, 0x100, fmt, args);
    len = strlen(buf);
    for (i = 0; i < len && n < max;) {
        int size = 0;
        int code = -1;
        u8* p = (u8*) buf + i;
        u8 c = p[0];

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
            for (j = 0; j < 0xC0; j += 2) {
                if (c == sjis_table[0][j] && p[1] == sjis_table[0][j + 1]) {
                    break;
                }
            }
            if (j >= 0 && j < 0xBF) {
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

int fn_80091250(int count, u16* codes, f32* w, f32* h, f32 sx, f32 sy, f32 spacing)
{
    f32 cx = 0.0f;
    f32 maxw = 0.0f;
    f32 height = 0.0f;
    int i;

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
        u16 code = *codes++;
        int gw = 24;
        f32 cw;
        f32 ch;

        if (code & 0x2000) {
            gw = 12;
        }
        code &= 0x1FFF;
        cw = (f32) gw;
        if (sx >= 0.0f) {
            cw = sx * (cw / 24.0f);
        }
        if (sy >= 0.0f) {
            ch = sy;
        } else {
            ch = 24.0f;
        }
        if (code == text_state.newline_code) {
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
    if (sy >= 0.0f) {
    } else {
        sy = 24.0f;
    }
    height += sy;
    if (w != NULL) {
        *w = maxw;
    }
    if (h != NULL) {
        *h = height;
    }
    return 1;
}

int fn_800913E0(int layer, GXColor* color, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    DrawQuad q;
    f32 ox;
    f32 oy;
    f32 cx = 0.0f;
    f32 cy = 0.0f;
    f32 maxw = 0.0f;
    int i;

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
    ox = x - 320.0f;
    oy = y - 240.0f;
    fn_8009FA6C(&q, layer);
    fn_8009FAD4(&q, 2);
    q.tex0.color = *color;
    q.z0 = 633.0f;
    q.z1 = 633.0f;
    for (i = 0; i < count; i++) {
        u16 code = *codes++;
        int gw = 24;
        f32 fgw;
        f32 cw;
        f32 ch;

        if (code & 0x2000) {
            gw = 12;
        }
        code &= 0x1FFF;
        fgw = (f32) gw;
        if (sx >= 0.0f) {
            cw = sx * (fgw / 24.0f);
        } else {
            cw = fgw;
        }
        if (sy >= 0.0f) {
            ch = sy;
        } else {
            ch = 24.0f;
        }
        if (code == text_state.newline_code) {
            cy += ch;
            cx = 0.0f;
        } else {
            int col = (code % 10) * 24;
            int row = (code / 10 % 10) * 24;
            u16** image = fn_8008FC84(8, 0, code / 100);
            f32 tw = (f32) (*image)[1];
            f32 th = (f32) (*image)[0];

            fn_8009F914(&q, image, 0);
            q.x0 = ox + cx;
            q.y0 = oy + cy;
            q.tex0.u = (f32) col / tw;
            q.tex0.v = (f32) row / th;
            q.uv1.u = ((f32) col + fgw) / tw;
            q.uv1.v = ((f32) row + 24.0f) / th;
            q.tex0.v = q.tex0.v + 1.0f / th;
            q.x1 = q.x0 + cw;
            q.y1 = q.y0 + ch;
            fn_800A0C3C(&q);
            cx += cw - spacing;
            if (maxw < cx) {
                maxw = cx;
            }
        }
    }
    return 1;
}

int fn_80091810(GXColor* color, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    return fn_800913E0(0, color, count, codes, x, y, sx, sy, spacing);
}

int fn_80091848(u8 alpha, int count, u16* codes, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    GXColor color;
    GXColor tmp = col_150;

    tmp.a = alpha;
    color = tmp;
    return fn_800913E0(0, &color, count, codes, x, y, sx, sy, spacing);
}

int fn_80091894(GXColor* color, int count, u16* codes, f32 x, f32 y)
{
    return fn_800913E0(0, color, count, codes, x, y, -1.0f, -1.0f, 0.0f);
}

int fn_800918E0(u8 alpha, int count, u16* codes, f32 x, f32 y)
{
    GXColor color;
    GXColor tmp = col_14c;

    tmp.a = alpha;
    color = tmp;
    return fn_800913E0(0, &color, count, codes, x, y, -1.0f, -1.0f, 0.0f);
}

int fn_80091938(int layer, GXColor* color, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    u16 codes[0x100];
    int count = fn_800911B8(0x100, codes, msg);

    return fn_800913E0(layer, color, count, codes, x, y, sx, sy, spacing);
}

int fn_800919C4(GXColor* color, int msg, f32 x, f32 y, f32 sx, f32 sy, f32 spacing)
{
    return fn_80091938(0, color, msg, x, y, sx, sy, spacing);
}

int fn_800919F0(GXColor* color, int msg, f32 x, f32 y)
{
    return fn_80091938(0, color, msg, x, y, -1.0f, -1.0f, 0.0f);
}

int fn_80091A30(u8 alpha, int msg, f32 x, f32 y)
{
    GXColor color;
    GXColor tmp = col_144;

    tmp.a = alpha;
    color = tmp;
    return fn_80091938(0, &color, msg, x, y, -1.0f, -1.0f, 0.0f);
}

void fn_80091A84(u32* dst, u32 value, u32 count)
{
    while (count--) {
        *dst++ = value;
    }
}

void fn_80091ADC(int w, int h)
{
    text_state.screen_w = (w + 0x1F) & ~0x1F;
    text_state.screen_h = (h + 0x1F) & ~0x1F;
}

void fn_80091B00(int arg)
{
    text_state.depth = fn_80093064(arg);
}

void fn_80091B2C(void)
{
    fn_80090AA8(8, 0, 0, lbl_80148EBC);
}

u16 fn_80091B60(void)
{
    return text_state.space_code;
}

u16 fn_80091B70(void)
{
    return text_state.newline_code;
}

int fn_80091B80(void)
{
    fn_80091B00(0);
    fn_80091ADC(640, 480);
    text_state.newline_code = lbl_800F157C[lbl_800ECAA0[0]] & 0x1FFF;
    text_state.space_code = lbl_800F157C[lbl_800ECAA0[1]] & 0x1FFF;
    return 0;
}

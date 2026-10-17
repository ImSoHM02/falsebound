#include <dolphin/gx.h>
#include <game/gxstate.h>
#include <game/sys_init.h>
#include <sysdolphin/baselib/cobj.h>
#include <sysdolphin/baselib/state.h>
#ifdef TARGET_PC
#include <dolphin/os.h> /* PC: 32-bit handle, see port/docs/prim-handles.md (OSPanic, OSReport) */
#endif

/* Constant tables, in the order of the unit's .rodata (0x800EC928..). */
const GameBlend lbl_800EC928[5] = { { 1, 4, 5, 0 }, { 1, 4, 1, 0 }, { 3, 1, 1, 0 }, { 1, 3, 0, 0 }, { 0, 0, 0, 0 } };
const GameTevIn lbl_800EC934[5] = {
    { 0, 15, 8, 10, 15, 0, 7, 4, 5, 7 },
    { 0, 10, 8, 9, 15, 0, 7, 7, 7, 5 },
    { 0, 10, 12, 8, 15, 0, 7, 4, 5, 7 },
    { 0, 15, 15, 15, 8, 0, 7, 7, 7, 4 },
    { 0, 15, 15, 15, 10, 0, 7, 7, 7, 5 },
};

const u8 lbl_800EC948[5] = { 0x08, 0x10, 0x18, 0x20, 0x28 };
const u32 lbl_800EC950[7] = { 0xB8, 0xA8, 0xB0, 0x90, 0x98, 0xA0, 0x80 };
const u32 lbl_800EC96C[8] = { 0, 3, 6, 9, 12, 15, 18, 21 };
const u32 lbl_800EC98C[8] = { 30, 33, 36, 39, 42, 45, 48, 51 };
const GXColor lbl_800EC9AC = { 0, 0, 0, 0 };
const GXColor lbl_800EC9B0 = { 0, 0, 0, 0 };
const GXColor lbl_800EC9B4 = { 0x80, 0x80, 0x80, 0x40 };
const GfxUV lbl_800EC9B8 = { 0.0f, 0.0f };
const GfxUV lbl_800EC9C0 = { 1.0f, 1.0f };
const GXColor lbl_800EC9C8 = { 0x80, 0x80, 0x80, 0x40 };
const GfxUV lbl_800EC9CC = { 0.0f, 0.0f };
const GfxUV lbl_800EC9D4 = { 1.0f, 1.0f };
const GXColor lbl_800EC9DC = { 0, 0, 0, 0 };

/* Functions of units that are not matched yet. */
f32 cam_hud_depth(u32 layer);
void fn_8008FC38(void);
s32 fn_8008F8D4(GameTexBuf* tex, s32 map, GfxNib* nib);
void fn_800A0C3C(GfxPrim* prim);

/* Functions of this unit used before their definition. */
void fn_8009FF10(s32 mode);
void fn_800A0020(s32 dither);
void fn_800A011C(s32 width, s32 offs);
void fn_800A0320(s32 alpha);
void fn_800A04A0(s32 color);
void fn_800A147C(GXTexCoordID coord, GXTexGenType type, GXTexGenSrc src, u32 mtx);
u8* fn_800A0A5C(u8* cursor, GfxPrim* prim, GfxOT* ot, u32 prio);
u8* fn_800A0B60(u8* dst, u8* src, u32 halfwords);
void fn_800A1A78(void);
void fn_800A1A9C(void);
f32 (*fn_800A1C78(s32 i))[4];
u8* fn_800A1D40(u8* dst, u8* src, u32 words);
f32 (*fn_800A1DC4(s32 i))[4];
#ifdef TARGET_PC
static void gfx_tex_missing(int layer); /* PC: 32-bit handle, see port/docs/prim-handles.md */
#endif

/* Shadow copies of GX state. */
u8 lbl_801BBD38;
u8 lbl_801BBD39;
u8 lbl_801BBD3A;
u8 lbl_801BBD3B;
u8 lbl_801BBD3C;
u8 lbl_801BBD3D;
u8 lbl_801BBD3E;
u8 lbl_801BBD3F;
u8 lbl_801BBD40;
u8 lbl_801BBD41;
u8 lbl_801BBD42;
u8 lbl_801BBD43;
GameBlend lbl_801BBD44;
u8 lbl_801BBD48[4];
u8 lbl_801BBD4C[4];
GameSwap lbl_801BBD50[4];
u8 lbl_801BBD58[4];
u8 lbl_801BBD5C[4];
GameTevIn lbl_801BBD60[4];
GXColor lbl_801BBD70;
GfxState lbl_801BBD74;

/* Initialised data. */
u8 lbl_8018C338 = 5;
u8 lbl_8018C339 = 5;

/* Bss of the unit. */
GameTexBuf* lbl_801BC07C[4];
GfxOT lbl_801BC08C;

/*
 * The original unit has an earlier function that the linker stripped: it
 * references the state caches in address order, which is what lays out .bss
 * (objects are placed in order of first use). Kept here so the layout matches.
 * Extend it with every further cache object of the unit (lbl_801BBD58 ..
 * lbl_801BBD74) before lbl_801BC07C is first used.
 */
void gxstate_bss_order(void)
{
    lbl_801BBD38 = 0;
    lbl_801BBD39 = 0;
    lbl_801BBD3A = 0;
    lbl_801BBD3B = 0;
    lbl_801BBD3C = 0;
    lbl_801BBD3D = 0;
    lbl_801BBD3E = 0;
    lbl_801BBD3F = 0;
    lbl_801BBD40 = 0;
    lbl_801BBD41 = 0;
    lbl_801BBD42 = 0;
    lbl_801BBD43 = 0;
    lbl_801BBD44.type = 0;
    lbl_801BBD48[0] = 0;
    lbl_801BBD4C[0] = 0;
    lbl_801BBD50[0].r = 0;
    lbl_801BBD58[0] = 0;
    lbl_801BBD5C[0] = 0;
    lbl_801BBD60[0].c_op = 0;
    lbl_801BBD70.r = 0;
    lbl_801BBD74.pos_mode = 0;
}

GameTevIn fn_8009F10C(s32 mode, s32 a, s32 b)
{
    GameTevIn t;

    if (mode < 0 || mode >= 5) {
        mode = 4;
    }
    t = lbl_800EC934[mode];
    if (a != 0) {
        if (t.c_a == 10) {
            t.c_a = 0;
        }
        if (t.c_b == 10) {
            t.c_b = 0;
        }
        if (t.c_c == 10) {
            t.c_c = 0;
        }
        if (t.c_d == 10) {
            t.c_d = 0;
        }
    }
    if (b != 0) {
        if (t.a_a == 5) {
            t.a_a = 0;
        }
        if (t.a_b == 5) {
            t.a_b = 0;
        }
        if (t.a_c == 5) {
            t.a_c = 0;
        }
        if (t.a_d == 5) {
            t.a_d = 0;
        }
    }
    return t;
}

GameBlend fn_8009F234(s32 mode)
{
    if (mode < 0 || mode >= 5) {
        mode = 4;
    }
    return lbl_800EC928[mode];
}

void fn_8009F260(GameTexBuf* buf, u8 clear, u8 sync)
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
    GXSetCopyClear(lbl_800EC9DC, 0xFFFFFF);
    GXSetCopyFilter(0, NULL, 0, NULL);
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, format, mipmap);
    GXCopyTex(pix, clear);
    if (sync != 0) {
        GXPixModeSync();
        GXInvalidateTexAll();
    }
}

void fn_8009F330(GameTexBuf* buf)
{
    game_free(buf);
}

GameTexBuf* fn_8009F350(u32 format, u16 width, u16 height, u32 a, u32 b, u32 c, u32 d)
{
    /* x64-safe: the header (sizeof(GameTexBuf) is 0x38 with 64-bit pointers) still fits in the 0x40 before the pixels */
    GameTexBuf* buf = game_alloc(GXGetTexBufferSize(width, height, format, 0, 0) + 0x40);

    if (buf != NULL) {
        GameTexImage* img = &buf->img;
        img->width = width;
        img->height = height;
        img->format = format;
        img->pixels = (u8*)buf + 0x40;
        img->unkC = a;
        img->unk10 = b;
        img->unk14 = c;
        img->unk18 = d;
        img->unk1C = 0.0f;
        img->unk20 = 0;
        img->mip_lo = 0;
        img->mip_hi = 0;
        buf->image = img;
        buf->unk4 = 0;
    }
    return buf;
}

GameTexBuf* fn_8009F404(u32 format)
{
    return fn_8009F350(format, 640, 480, 0, 0, 0, 0);
}

s32 fn_8009F43C(GfxPrim* prim, s32 slot, u32 mode, u32 a, u32 b, u32 c, u32 d)
{
    return fn_8009F7DC(prim, fn_8009F4EC(slot), mode, a, b, c, d);
}

s32 fn_8009F4A0(GfxPrim* prim, s32 slot, u32 arg)
{
    return fn_8009F914(prim, fn_8009F4EC(slot), arg);
}

GameTexBuf* fn_8009F4EC(s32 slot)
{
    if (slot < 0 || slot >= 4) {
        return NULL;
    }
    return lbl_801BC07C[slot];
}

s32 fn_8009F518(s32 slot, u8 clear, u8 sync)
{
    GameTexBuf* buf = fn_8009F4EC(slot);

    if (buf == NULL) {
        return 0;
    }
    fn_8009F260(buf, clear, sync);
    return 1;
}

void fn_8009F570(void)
{
    if (lbl_801BC07C[1] != NULL) {
        fn_8009F330(lbl_801BC07C[1]);
        lbl_801BC07C[1] = NULL;
    }
    if (lbl_801BC07C[2] != NULL) {
        fn_8009F330(lbl_801BC07C[2]);
        lbl_801BC07C[2] = NULL;
    }
    if (lbl_801BC07C[3] != NULL) {
        fn_8009F330(lbl_801BC07C[3]);
        lbl_801BC07C[3] = NULL;
    }
}

s32 fn_8009F5F4(void)
{
    s32 ok = 0;

    if (lbl_801BC07C[1] != NULL) {
        return 0;
    }
    lbl_801BC07C[1] = fn_8009F404(4);
    if (lbl_801BC07C[1] != NULL) {
        lbl_801BC07C[2] = fn_8009F404(0x13);
        if (lbl_801BC07C[2] != NULL) {
            lbl_801BC07C[3] = fn_8009F404(5);
            if (lbl_801BC07C[3] != NULL) {
                ok = 1;
                goto done;
            }
        }
    }
    fn_8009F570();
done:
    return ok;
}

s32 fn_8009F69C(GfxPrim* prim, u32 arg)
{
    return fn_8009F914(prim, lbl_801BC07C[0], arg);
}

GameTexBuf* fn_8009F6CC(void)
{
    return lbl_801BC07C[0];
}

s32 fn_8009F6DC(u8 clear, u8 sync)
{
    if (lbl_801BC07C[0] == NULL) {
        return 0;
    }
    fn_8009F260(lbl_801BC07C[0], clear, sync);
    return 1;
}

s32 fn_8009F728(u32 format)
{
    if (lbl_801BC07C[0] != NULL) {
        return 0;
    }
    lbl_801BC07C[0] = fn_8009F404(format);
    return lbl_801BC07C[0] != NULL;
}

s32 fn_8009F774(GfxPrim* prim, s32 n)
{
    u32 flags = prim->flags;

    if ((flags & 0xF) == 0xF) {
        return 0;
    }
    if (!(flags & 0x800)) {
        return 0;
    }
    if (!(flags & 0x8000)) {
        return 0;
    }
    if (n < 0 || n >= 3) {
        return 0;
    }
    prim->tex_layers = n;
    return 1;
}

s32 fn_8009F7DC(GfxPrim* prim, GameTexBuf* tex, u32 mode, u32 a, u32 b, u32 c, u32 d)
{
    u32 tm;
    u8* data = GFX_PRIM_DATA(prim);
    u32 flags = prim->flags;
    u32 count = prim->count_m1 + 1;
    int hc = (flags >> 7) & 1;
    u8* q;
    tm = flags & 0x800;
    q = data + count * 12 + (hc ? count : 1) * 4 + (((flags >> 11) & 1) ? count : 0) * 8 + 2;
    if ((flags & 0xF) == 0xF) {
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
    /* PC: 32-bit handle, see port/docs/prim-handles.md */
    *(GfxTexRef*)(q + 2) = gfx_tex_ref(tex);
#else
    *(GameTexBuf**)(q + 2) = tex;
#endif
    prim->flags &= ~0x2700;
    prim->flags |= (mode << 8) | 0x2000;
    if (flags & 0x8000) {
        prim->tex_layers = 0;
    }
    return 1;
}

s32 fn_8009F914(GfxPrim* prim, GameTexBuf* tex, u32 mode)
{
    u32 tm;
    u8* data = GFX_PRIM_DATA(prim);
    u32 flags = prim->flags;
    u32 count = prim->count_m1 + 1;
    int hc = (flags >> 7) & 1;
    u8* q;
    tm = flags & 0x800;
    q = data + count * 12 + (hc ? count : 1) * 4 + (((flags >> 11) & 1) ? count : 0) * 8 + 4;
    if ((flags & 0xF) == 0xF) {
        return 0;
    }
    if (!tm) {
        return 0;
    }
    if (tex == NULL) {
        return 0;
    }
#ifdef TARGET_PC
    /* PC: 32-bit handle, see port/docs/prim-handles.md */
    *(GfxTexRef*)q = gfx_tex_ref(tex);
#else
    *(GameTexBuf**)q = tex;
#endif
    prim->flags &= ~0x2700;
    prim->flags |= mode << 8;
    if (flags & 0x8000) {
        prim->tex_layers = 0;
    }
    return 1;
}

s32 fn_8009F9EC(GfxPrim* prim, GameBlend* blend)
{
    u8* data = GFX_PRIM_DATA(prim);
    u32 flags = prim->flags;
    u32 count = prim->count_m1 + 1;
    int hc = (flags >> 7) & 1;
    u32 off;
    u32 tex_count;

    tex_count = ((flags >> 11) & 1) ? count : 0;
    off = (hc ? count : 1) * 4 + count * 12;
    off = off + tex_count * 8;
    if ((flags & 0xF) == 0xF) {
        return 0;
    }
    prim->flags |= 0x1000;
    *(GameBlend*)(data + off) = *blend;
    return 1;
}

s32 fn_8009FA6C(GfxPrim* prim, s32 mode)
{
    if (mode == 4) {
        prim->flags &= ~0x1000;
        return 1;
    } else {
        GameBlend blend = fn_8009F234(mode);
        return fn_8009F9EC(prim, &blend);
    }
}

s32 fn_8009FAD4(GfxPrim* prim, s32 mtx)
{
    u32 flags = prim->flags;

    if ((flags & 0xF) == 0xF) {
        return 0;
    }
    if (mtx < 0 || mtx >= 8) {
        return 0;
    }
    prim->flags &= ~0x70;
    prim->flags |= mtx << 4;
    return 1;
}

s32 fn_8009FB34(GfxPrim* prim, s32 bits)
{
    if ((prim->flags & 0xF) == 0xF) {
        return 0;
    }
    if (bits < 0) {
        prim->flags &= ~0xF7000;
    } else {
        prim->flags |= bits;
    }
    return 1;
}

s32 fn_8009FB84(GXColor* color, f32 x, f32 y)
{
    struct {
        GfxQuadPrim q;
        u8 tail[0x10];
    } w;

    if (color == NULL) {
        color = (GXColor*)&lbl_800EC9C8;
    }
    w.q.hdr.flags = 0x807;
    w.q.hdr.tag = 0x48;
    w.q.hdr.count_m1 = 1;
    w.q.hdr.tex_layers = 0;
    w.q.hdr.vtx_prog = 0x9D9DB;
#ifdef TARGET_PC
    w.q.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    w.q.hdr.next = NULL;
#endif
    w.q.hdr.flags |= 0x4000;
    fn_8009FA6C(&w.q.hdr, 0);
    fn_8009F4A0(&w.q.hdr, 3, 0);
    fn_8009FAD4(&w.q.hdr, 2);
    {
        f32 z = cam_hud_depth(0);
        w.q.color = *color;
        w.q.uv0 = lbl_800EC9CC;
        w.q.p0.x = -320.0f + x;
        w.q.p0.y = -240.0f + y;
        w.q.p0.z = z;
        w.q.uv1 = lbl_800EC9D4;
        w.q.p1.x = 320.0f + x;
        w.q.p1.y = 240.0f + y;
        w.q.p1.z = z;
    }
    fn_800A0C3C(&w.q.hdr);
    return 1;
}

s32 fn_8009FCE8(s32 blend, GXColor* color)
{
#ifdef TARGET_PC
    /* PC: the textured quad is 0x44 bytes (the texture reference of fn_8009F914 sits at 0x40); the console's local
     * is 0x40 and the store lands in the frame padding there. Room for the whole prim, as in fn_8009FB84. */
    struct {
        GfxQuadPrim q;
        u8 tail[0x10];
    } w;
#define q w.q
#else
    GfxQuadPrim q;
#endif

    if (fn_8009F6CC() == NULL) {
        return 0;
    }
    if (color == NULL) {
        color = (GXColor*)&lbl_800EC9B4;
    }
    q.hdr.flags = 0x807;
    q.hdr.tag = 0x48;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9DB;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    q.hdr.next = NULL;
#endif
    fn_8009FA6C(&q.hdr, blend);
    fn_8009F69C(&q.hdr, 0);
    fn_8009FAD4(&q.hdr, 2);
    {
        f32 z = cam_hud_depth(8);
        q.color = *color;
        q.uv0 = lbl_800EC9B8;
        q.p0.x = -320.0f;
        q.p0.y = -240.0f;
        q.p0.z = z;
        q.uv1 = lbl_800EC9C0;
        q.p1.x = 320.0f;
        q.p1.y = 240.0f;
        q.p1.z = z;
    }
    fn_800A0C3C(&q.hdr);
#ifdef TARGET_PC
#undef q
#endif
    return 1;
}

void fn_8009FE20(void)
{
    GfxRectPrim q;
    f32 w = 8282.59f;
    f32 h = 6211.943f;
    f32 z = 16383.999f;

    q.hdr.flags = 7;
    q.hdr.tag = 0x30;
    q.hdr.count_m1 = 1;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x99B;
    q.hdr.flags |= 0x50000;
#ifdef TARGET_PC
    q.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    q.hdr.next = NULL;
#endif
    fn_8009FAD4(&q.hdr, 2);
    q.color = lbl_800EC9B0;
    q.p0.x = -w;
    q.p0.y = -h;
    q.p0.z = z;
    q.p1.x = w;
    q.p1.y = h;
    q.p1.z = z;
    fn_800A0C3C(&q.hdr);
}

void fn_8009FEF0(s32 mode)
{
    fn_8009FF10(mode);
}

void fn_8009FF10(s32 mode)
{
    if (lbl_801BBD40 != mode) {
        u32 update;

        if (mode < 0) {
            mode = 0;
        }
        update = mode & 1;
        GXSetZMode(1, (mode & 2) ? GX_ALWAYS : GX_LEQUAL, update);
        lbl_801BBD40 = mode;
    }
}

void fn_8009FF78(s32 enable, s32 alpha)
{
    if (lbl_801BBD3E != enable || lbl_801BBD3F != alpha) {
        if (enable < 0) {
            enable = 0;
        }
        if (alpha < 0) {
            alpha = 0;
        }
        GXSetDstAlpha(enable, alpha);
        lbl_801BBD3E = enable;
        lbl_801BBD3F = alpha;
    }
}

void fn_800A0000(s32 dither)
{
    fn_800A0020(dither);
}

void fn_800A0020(s32 dither)
{
    if (lbl_801BBD3D != dither) {
        if (dither < 0) {
            dither = 1;
        }
        GXSetDither(dither);
        lbl_801BBD3D = dither;
    }
}

void fn_800A0074(s32 size, s32 offs)
{
    if (lbl_801BBD43 != size || lbl_8018C339 != offs) {
        if (size < 0) {
            size = 8;
        }
        if (offs < 0) {
            offs = 5;
        }
        GXSetPointSize(size, offs);
        lbl_801BBD43 = size;
        lbl_8018C339 = offs;
    }
}

void fn_800A00FC(s32 width, s32 offs)
{
    fn_800A011C(width, offs);
}

void fn_800A011C(s32 width, s32 offs)
{
    if (lbl_801BBD42 != width || lbl_8018C338 != offs) {
        if (width < 0) {
            width = 6;
        }
        if (offs < 0) {
            offs = 5;
        }
        GXSetLineWidth(width, offs);
        lbl_801BBD42 = width;
        lbl_8018C338 = offs;
    }
}

void fn_800A01A4(uintptr_t packed)
{
    fn_800A011C((s16)(packed & 0xFFFF), (s16)(packed >> 16));
}

u8* fn_800A01D4(u8* cursor, s16 width, s16 offs, GfxOT* ot, u32 prio)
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
    cmd.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = fn_800A01A4;
    cmd.arg = (offs << 16) | width;
    return fn_800A0A5C(game_cmdbuf_get_cursor(), &cmd.hdr, ot, prio);
}

void fn_800A0298(s16 width, s16 offs, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(fn_800A01D4(game_cmdbuf_get_cursor(), width, offs, ot, prio));
}

void fn_800A0300(uintptr_t alpha)
{
    fn_800A0320(alpha);
}

void fn_800A0320(s32 alpha)
{
    if (lbl_801BBD3C != alpha) {
        if (alpha < 0) {
            alpha = 0;
        }
        GXSetAlphaUpdate(alpha);
        lbl_801BBD3C = alpha;
    }
}

u8* fn_800A0374(u8* cursor, u32 alpha, GfxOT* ot, u32 prio)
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
    cmd.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = fn_800A0300;
    cmd.arg = alpha;
    return fn_800A0A5C(game_cmdbuf_get_cursor(), &cmd.hdr, ot, prio);
}

void fn_800A0428(u32 alpha, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(fn_800A0374(game_cmdbuf_get_cursor(), alpha, ot, prio));
}

void fn_800A0480(uintptr_t color)
{
    fn_800A04A0(color);
}

void fn_800A04A0(s32 color)
{
    if (lbl_801BBD3B != color) {
        if (color < 0) {
            color = 1;
        }
        GXSetColorUpdate(color);
        lbl_801BBD3B = color;
    }
}

u8* fn_800A04F4(u8* cursor, u32 color, GfxOT* ot, u32 prio)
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
    cmd.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = fn_800A0480;
    cmd.arg = color;
    return fn_800A0A5C(game_cmdbuf_get_cursor(), &cmd.hdr, ot, prio);
}

void fn_800A05A8(u32 color, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(fn_800A04F4(game_cmdbuf_get_cursor(), color, ot, prio));
}

void fn_800A0600(s32 stage, s32 ras, s32 tex)
{
    if (lbl_801BBD4C[stage] != ras || lbl_801BBD48[stage] != tex) {
        if (ras < 0) {
            ras = stage;
        }
        if (tex < 0) {
            tex = stage;
        }
        GXSetTevSwapMode(stage, ras, tex);
        lbl_801BBD4C[stage] = ras;
        lbl_801BBD48[stage] = tex;
    }
}

void fn_800A06A8(s32 table, GameSwap* sel)
{
    GameSwap* cache = &lbl_801BBD50[table];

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

void fn_800A0754(uintptr_t slot)
{
    fn_8009F518(slot, 0, 1);
}

u8* fn_800A077C(u8* cursor, s32 slot, GfxOT* ot, u32 prio)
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
    cmd.hdr.next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    cmd.hdr.next = NULL;
#endif
    cmd.fn = fn_800A0754;
    cmd.arg = slot;
    return fn_800A0A5C(game_cmdbuf_get_cursor(), &cmd.hdr, ot, prio);
}

void fn_800A0848(s32 slot, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(fn_800A077C(game_cmdbuf_get_cursor(), slot, ot, prio));
}

u8* fn_800A08A0(u8* cursor, GfxPrim* prim, GfxOT* ot, u32 prio)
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
        /* PC: 32-bit handle, see port/docs/prim-handles.md */
        prim->next = *(GfxLink*)((u8*)ot->buckets + off);
        *(GfxLink*)((u8*)ot->buckets + off) = gfx_link_encode(prim);
#else
        prim->next = *(GfxPrim**)((u8*)ot->buckets + off);
        *(GfxPrim**)((u8*)ot->buckets + off) = prim;
#endif
    }
    empty->flags = 0xF;
    empty->tag = 0;
    empty->count_m1 = 0;
    empty->tex_layers = 0;
    empty->vtx_prog = 0;
#ifdef TARGET_PC
    empty->next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    empty->next = NULL;
#endif
    return GFX_PRIM_DATA(empty);
}

void fn_800A0958(GfxPrim* prim, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(fn_800A08A0(game_cmdbuf_get_cursor(), prim, ot, prio));
}

u8* fn_800A09B0(u8* cursor)
{
    GfxPrim* p = (GfxPrim*)cursor;

    if (cursor + 0x20 > game_arena_base + 0xC0000) {
        return cursor;
    }
    p->flags = 0xF;
    p->tag = 0;
    p->count_m1 = 0;
    p->tex_layers = 0;
    p->vtx_prog = 0;
#ifdef TARGET_PC
    p->next = GFX_LINK_NULL; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    p->next = NULL;
#endif
    p->flags = 0xA;
    return GFX_PRIM_DATA(p);
}

u8* fn_800A0A24(void)
{
    u8* cursor = game_cmdbuf_get_cursor();

    game_cmdbuf_set_cursor(fn_800A09B0(cursor));
    return cursor;
}

u8* fn_800A0A5C(u8* cursor, GfxPrim* prim, GfxOT* ot, u32 prio)
{
    GfxPrim* dst = (GfxPrim*)cursor;
    u32 size;
    u32 flags = prim->flags;

    size = prim->tag;
#ifdef TARGET_PC
    /* PC: 32-bit handle, see port/docs/prim-handles.md. A GfxCmd (type 8, 9) holds host pointers: 0x20 bytes, not the 0x18 of its tag. */
    if ((flags & 0xE) == 8) {
        size = sizeof(GfxCmd);
    }
#endif
    if ((flags & 0xF) == 0xF) {
        return cursor;
    }
    if (cursor + size > game_arena_base + 0xC0000) {
        return cursor;
    }
    cursor = fn_800A0B60(cursor, (u8*)prim, (size & 0xFE) >> 1);
#ifdef TARGET_PC
    if ((flags & 0xE) == 8) {
        dst->tag = size; /* the list walk (fn_800A181C, type 0xA) steps by the stored tag */
    }
#endif
    if (ot != NULL) {
        s32 n = 1 << ot->shift;
        u32 off;

        if (flags & 0x20000) {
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
        /* PC: 32-bit handle, see port/docs/prim-handles.md */
        dst->next = *(GfxLink*)((u8*)ot->buckets + off);
        *(GfxLink*)((u8*)ot->buckets + off) = gfx_link_encode(dst);
#else
        dst->next = *(GfxPrim**)((u8*)ot->buckets + off);
        *(GfxPrim**)((u8*)ot->buckets + off) = dst;
#endif
    }
    return cursor;
}

u8* fn_800A0B60(u8* dst, u8* src, u32 n)
{
    u16* d = (u16*)dst;
    u16* s = (u16*)src;
    while (n--) {
        *d++ = *s++;
    }
    return (u8*)d;
}

void fn_800A0BE4(GfxPrim* prim, GfxOT* ot, u32 prio)
{
    game_cmdbuf_set_cursor(fn_800A0A5C(game_cmdbuf_get_cursor(), prim, ot, prio));
}

/*
 * Draw one prim. The compiler emits the out-of-line copies of the SDK's GXColor4u8,
 * GXEnd, GXTexCoord2f32 and GXPosition3f32 (fn_800A120C, fn_800A1224, fn_800A1228,
 * fn_800A1238) right after it.
 */
void fn_800A0C3C(GfxPrim* prim)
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
    type = flags & 0xF;
    count = prim->count_m1 + 1;
    hc = (flags >> 7) & 1;
    tm = (flags >> 11) & 1;
    ext = (flags >> 15) & 1;
    data = GFX_PRIM_DATA(prim);
    layers = 0;
    col = NULL;
    uv = NULL;
    if (type != 0xF) {
        if (flags & 0x4000) {
            fn_8009F518(3, 0, 1);
        }
        if (hc) {
            fn_800A1774(1);
        } else {
            fn_800A1774(0);
            fn_800A16CC((GXColor*)data);
        }
        fn_800A166C((flags >> 4) & 7);
        fn_8009FF10(((flags & 0x40000) ? 2 : 0) | ((flags >> 16) & 1));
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
            /* PC: 32-bit handle, see port/docs/prim-handles.md */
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
            if (!(flags & 0x2000)) {
                nib = NULL;
            }
            if (img->format & 0x10) {
                zfmt = 1;
            }
            tidx = 0;
            if (zfmt) {
                tidx = 4;
            }
            tev = (GameTevIn*)&lbl_800EC934[tidx];
            ntex = 1;
            if (ext) {
                layers = prim->tex_layers;
                if (layers > 0) {
                    extra = p + 4;
                    stride = lbl_800EC948[count];
                    ntex = layers + 1;
                }
            }
            fn_800A15B8(ntex);
            fn_8008F8D4(tex, 0, nib);
            fn_800A14A4(0, tev);
            fn_800A1388(0, mtx, 0);
            cur = extra;
            for (i = 1; i < ntex; i++) {
#ifdef TARGET_PC
                {
                    GameTexBuf* ltex = gfx_tex_deref(*(GfxTexRef*)cur);

                    if (ltex == NULL) {
                        gfx_tex_missing(i);
                        return;
                    }
                    fn_8008F8D4(ltex, i, nib);
                }
#else
                fn_8008F8D4(*(GameTexBuf**)cur, i, nib);
#endif
                fn_800A14A4(i, (GameTevIn*)(cur + 4));
                fn_800A1388(i, mtx, i);
                cur += stride;
            }
        } else {
            fn_800A15B8(0);
            fn_800A14A4(0, (GameTevIn*)&lbl_800EC934[4]);
            fn_800A1388(0, 0xFF, 0xFF);
        }
        if (flags & 0x1000) {
            u32 cb = tm ? count : 0;
            u32 ca = hc ? count : 1;

            fn_800A130C(3);
            fn_800A124C((GameBlend*)(data + count * 12 + ca * 4 + cb * 8));
        } else {
            fn_800A130C(zfmt ? 2 : 0);
            fn_800A124C((GameBlend*)&lbl_800EC928[4]);
        }
        if (type == 7) {
            if (tm) {
                /* The extra texture layers of a rectangle: one (u, v) per corner and layer. The last corner walks
                 * `base` itself. */
                GfxQuadPrim* r = (GfxQuadPrim*)prim;
                GfxRectLayer* base;
                GfxRectLayer* l;

                base = (extra != NULL) ? (GfxRectLayer*)extra : NULL;
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(r->p0.x, r->p0.y, r->p0.z);
                GXTexCoord2f32(r->uv0.u, r->uv0.v);
                {
                    int k;

                    l = base;
                    for (k = 0; k < layers; l++, k++) {
                        GXTexCoord2f32(l->uv0.u, l->uv0.v);
                    }
                }
                GXPosition3f32(r->p1.x, r->p0.y, r->p1.z);
                GXTexCoord2f32(r->uv1.u, r->uv0.v);
                {
                    int k;

                    l = base;
                    for (k = 0; k < layers; l++, k++) {
                        GXTexCoord2f32(l->uv1.u, l->uv0.v);
                    }
                }
                GXPosition3f32(r->p1.x, r->p1.y, r->p1.z);
                GXTexCoord2f32(r->uv1.u, r->uv1.v);
                {
                    int k;

                    l = base;
                    for (k = 0; k < layers; l++, k++) {
                        GXTexCoord2f32(l->uv1.u, l->uv1.v);
                    }
                }
                GXPosition3f32(r->p0.x, r->p1.y, r->p1.z);
                GXTexCoord2f32(r->uv0.u, r->uv1.v);
                {
                    int k;

                    for (k = 0; k < layers; base++, k++) {
                        GXTexCoord2f32(base->uv0.u, base->uv1.v);
                    }
                }
                GXEnd();
            } else {
                GfxRectPrim* r = (GfxRectPrim*)prim;

                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(r->p0.x, r->p0.y, r->p0.z);
                GXPosition3f32(r->p1.x, r->p0.y, r->p1.z);
                GXPosition3f32(r->p1.x, r->p1.y, r->p1.z);
                GXPosition3f32(r->p0.x, r->p1.y, r->p1.z);
                GXEnd();
            }
            return;
        }
        {
            u32 off = 0;

            GXBegin(lbl_800EC950[type], GX_VTXFMT0, count);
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
                            u8* t = extra + 8 + off;

                            off += 8;
                            for (i = 0; i < layers; i++) {
                                GXTexCoord2f32(((GfxUV*)t)->u, ((GfxUV*)t)->v);
                                t += stride;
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

void fn_800A124C(GameBlend* blend)
{
    if (blend != NULL) {
        if (lbl_801BBD44.type == blend->type && lbl_801BBD44.src == blend->src && lbl_801BBD44.dst == blend->dst && lbl_801BBD44.op == blend->op) {
            return;
        }
        lbl_801BBD44 = *blend;
    } else {
        lbl_801BBD44 = lbl_800EC928[1];
    }
    GXSetBlendMode(lbl_801BBD44.type, lbl_801BBD44.src, lbl_801BBD44.dst, lbl_801BBD44.op);
}

void fn_800A130C(s32 mode)
{
    if (lbl_801BBD41 != mode) {
        u8 zloc;

        if (mode < 0) {
            mode = 0;
        }
        zloc = (mode >> 1) & 1;
        zloc ^= 1;
        GXSetZCompLoc(zloc);
        GXSetAlphaCompare((mode & 1) ? GX_GREATER : GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        lbl_801BBD41 = mode;
    }
}

void fn_800A1388(s32 stage, s32 coord, s32 map)
{
    if (lbl_801BBD5C[stage] != coord || lbl_801BBD58[stage] != map) {
        if (coord < 0) {
            coord = 0xFF;
        }
        if (map < 0) {
            map = 0xFF;
        }
        if (coord < 0xFF && map < 0xFF) {
            fn_800A147C(stage, GX_TG_MTX2x4, GX_TG_TEX0 + stage, lbl_800EC98C[coord]);
            GXSetTevOrder(stage, stage, map, GX_COLOR0A0);
        } else {
            GXSetTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        }
        lbl_801BBD5C[stage] = coord;
        lbl_801BBD58[stage] = map;
    }
}

void fn_800A147C(GXTexCoordID coord, GXTexGenType type, GXTexGenSrc src, u32 mtx)
{
    GXSetTexCoordGen2(coord, type, src, mtx, 0, 0x7D);
}

void fn_800A14A4(s32 stage, GameTevIn* in)
{
    GameTevIn* cache = &lbl_801BBD60[stage];
    s32 scale = 1;

    if (in != NULL) {
        if (*(u32*)cache == *(u32*)in) {
            return;
        }
        *cache = *in;
    } else {
        *cache = lbl_800EC934[4];
    }
    if (stage != 0) {
        scale = 0;
    }
    GXSetTevColorOp(stage, cache->c_op, 0, scale, 1, 0);
    GXSetTevAlphaOp(stage, cache->a_op, 0, scale, 1, 0);
    GXSetTevColorIn(stage, cache->c_a, cache->c_b, cache->c_c, cache->c_d);
    GXSetTevAlphaIn(stage, cache->a_a, cache->a_b, cache->a_c, cache->a_d);
}

void fn_800A15B8(s32 count)
{
    if (lbl_801BBD3A != count) {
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
        lbl_801BBD3A = count;
    }
}

void fn_800A166C(s32 mtx)
{
    if (lbl_801BBD39 != mtx) {
        if (mtx < 0) {
            mtx = 0;
        }
        GXSetCurrentMtx(lbl_800EC96C[mtx]);
        lbl_801BBD39 = mtx;
    }
}

void fn_800A16CC(GXColor* color)
{
    if (color != NULL) {
        if (color->r == lbl_801BBD70.r && color->g == lbl_801BBD70.g && color->b == lbl_801BBD70.b && color->a == lbl_801BBD70.a) {
            return;
        }
        lbl_801BBD70 = *color;
    } else {
        lbl_801BBD70 = lbl_800EC9AC;
    }
    GXSetChanMatColor(GX_COLOR0A0, lbl_801BBD70);
}

void fn_800A1774(s32 vtxColor)
{
    if (lbl_801BBD38 != vtxColor) {
        if (vtxColor < 0) {
            vtxColor = 0;
        }
        GXSetVtxDesc(GX_VA_CLR0, vtxColor != 0);
        GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_REG, vtxColor != 0, 0, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_COLOR1A1, GX_DISABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
        lbl_801BBD38 = vtxColor;
    }
}

void fn_800A181C(GfxPrim* node)
{
    GfxState* st = &lbl_801BBD74;
    GfxCmd* cmd;

    switch (node->flags & 0xF) {
    case 0xA: {
        GfxPrim* p = (GfxPrim*)GFX_PRIM_DATA(node);

        while (p->flags != 0xF) {
            fn_800A181C(p);
            p = (GfxPrim*)((u8*)p + p->tag);
        }
        break;
    }
    case 8:
        cmd = (GfxCmd*)node;
        if (cmd->fn != NULL) {
            if (st->in_3d == 0) {
                fn_800A1A78();
                st->in_3d = 1;
            }
            cmd->fn(cmd->arg);
        }
        break;
    case 9:
        cmd = (GfxCmd*)node;
        if (cmd->fn != NULL) {
            if (st->in_3d != 0) {
                fn_800A1A9C();
                st->in_3d = 0;
            }
            cmd->fn(cmd->arg);
        }
        break;
    case 0xF:
        break;
    default:
        if (st->in_3d != 0) {
            fn_800A1A9C();
            st->in_3d = 0;
        }
        fn_800A0C3C(node);
        break;
    }
}

void fn_800A1940(GfxOT* ot)
{
    GfxPrim* node = (GfxPrim*)((u8*)ot->buckets + (((1 << ot->shift) - 1) << 3));
#ifdef TARGET_PC
    /* PC: 32-bit handle, see port/docs/prim-handles.md */
    GfxLink next;

    do {
        next = node->next;
        fn_800A181C(node);
        node = gfx_link_decode(next);
    } while (next != GFX_LINK_END);
#else
    GfxPrim* next;

    do {
        next = node->next;
        fn_800A181C(node);
        node = next;
    } while (next != (GfxPrim*)-1);
#endif
}

GfxOT* fn_800A1998(void)
{
    return &lbl_801BC08C;
}

void fn_800A19A4(GfxOT* ot, GfxBucket* table, s32 shift)
{
    s32 n = 1 << shift;
    u8* b;
    GfxPrim* p;

    ot->shift = shift;
    ot->buckets = table;
    b = (u8*)table + ((n - 1) << 3);
    while (--n != 0) {
        p = (GfxPrim*)b;
        p->flags = 0xF;
        p->tag = 0;
        p->count_m1 = 0;
        p->tex_layers = 0;
#ifdef TARGET_PC
        /* PC: 32-bit handle, see port/docs/prim-handles.md */
        p->next = gfx_link_encode((GfxPrim*)(b - 8));
#else
        p->next = (GfxPrim*)(b - 8);
#endif
        b -= 8;
    }
    p = (GfxPrim*)b;
    p->flags = 0xF;
    p->tag = 0;
    p->count_m1 = 0;
    p->tex_layers = 0;
#ifdef TARGET_PC
    p->next = GFX_LINK_END; /* PC: 32-bit handle, see port/docs/prim-handles.md */
#else
    p->next = (GfxPrim*)-1;
#endif
}

void fn_800A1A44(s32 flush)
{
    if (flush != 0) {
        fn_800A1940(&lbl_801BC08C);
    }
    fn_800A1A78();
}

void fn_800A1A78(void)
{
    HSD_StateInvalidate(-1);
}

void fn_800A1A9C(void)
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
    fn_800A1774(-1);
    fn_800A16CC(NULL);
    for (i = 0; i < 8; i++) {
        GXLoadPosMtxImm(fn_800A1DC4(i), lbl_800EC96C[i]);
    }
    for (i = 0; i < 8; i++) {
        GXLoadTexMtxImm(fn_800A1C78(i), lbl_800EC98C[i], GX_MTX2x4);
    }
    fn_800A166C(-1);
    fn_800A15B8(-1);
    for (i = 0; i < 4; i++) {
        fn_800A14A4(i, NULL);
        fn_800A1388(i, -1, -1);
        fn_800A06A8(i, NULL);
    }
    for (i = 0; i < 4; i++) {
        fn_800A0600(i, -1, -1);
    }
    fn_800A04A0(-1);
    fn_800A0320(-1);
    fn_800A0020(-1);
    fn_8009FF78(-1, -1);
    fn_8009FF10(-1);
    fn_800A130C(-1);
    fn_800A124C(NULL);
    GXEnableTexOffsets(GX_TEXCOORD0, 1, 1);
    fn_800A011C(-1, -1);
    fn_800A0074(-1, -1);
}

f32 (*fn_800A1C78(s32 i))[4]
{
    GfxState* st = &lbl_801BBD74;

    if (i < 0 || i >= 8) {
        return NULL;
    }
    return st->tex[i];
}

s32 fn_800A1CA8(s32 i, Mtx m, s32 load)
{
    GfxState* st = &lbl_801BBD74;

    if (i < 0 || i >= 8) {
        return 0;
    }
    if (load != 0) {
        GXLoadTexMtxImm(m, lbl_800EC98C[i], GX_MTX2x4);
    }
    fn_800A1D40((u8*)st->tex[i], (u8*)m, 0xC);
    return 1;
}

u8* fn_800A1D40(u8* dst, u8* src, u32 words)
{
    u32* d = (u32*)dst;
    u32* s = (u32*)src;

    while (words-- != 0) {
        *d++ = *s++;
    }
    return (u8*)d;
}

f32 (*fn_800A1DC4(s32 i))[4]
{
    GfxState* st = &lbl_801BBD74;

    if (i < 0 || i >= 8) {
        return NULL;
    }
    return st->pos[i];
}

s32 fn_800A1DF0(s32 i, Mtx m, s32 load)
{
    GfxState* st = &lbl_801BBD74;

    if (i < 0 || i >= 8) {
        return 0;
    }
    if (load != 0) {
        GXLoadPosMtxImm(m, lbl_800EC96C[i]);
    }
    fn_800A1D40((u8*)st->pos[i], (u8*)m, 0xC);
    return 1;
}

void fn_800A1E80(s32 init)
{
    Mtx ident;
    Mtx flip;
    Mtx cam;
    s32 i;
    GfxState* st = &lbl_801BBD74;

    if (init != 0) {
        game_cmdbuf_init(game_arena_base, game_arena_base + 0xC0000);
        fn_800A19A4(&lbl_801BC08C, (GfxBucket*)(game_arena_base + 0xC0000), 12);
#ifdef TARGET_PC
        gfx_tex_table_reset(); /* PC: 32-bit handle, see port/docs/prim-handles.md */
#endif
    }
    fn_8008FC38();
    i = 3;
    PSMTXIdentity(ident);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), cam);
    PSMTXIdentity(flip);
    flip[1][1] *= -1.0f;
    flip[2][2] *= -1.0f;
    fn_800A1DF0(0, cam, 0);
    fn_800A1DF0(1, ident, 0);
    fn_800A1DF0(2, flip, 0);
    for (; i < 8; i++) {
        fn_800A1DF0(i, ident, 0);
    }
    st->pos_mode = 3;
    for (i = 0; i < 8; i++) {
        fn_800A1CA8(i, ident, 0);
    }
    st->tex_mode = 1;
    fn_800A1A9C();
    st->in_3d = 0;
}
#ifdef TARGET_PC

/*
 * PC: 32-bit handle, see port/docs/prim-handles.md.
 *
 * The records of the prim buffer keep the GameCube layout (the callers hard-code tags and offsets), so a
 * pointer slot in them is 32 bits wide. Links between prims are byte offsets from game_arena_base (every
 * linked prim lies in the 0xC0000-byte buffer or is an ordering table bucket after it); texture slots are
 * indices into a small table that is emptied whenever the buffer is rewound.
 */
#define GFX_TEX_TABLE_SIZE 256

static void* gfx_tex_table[GFX_TEX_TABLE_SIZE];
static u32 gfx_tex_count;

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

GfxPrim* gfx_link_decode(GfxLink link)
{
    if (link == GFX_LINK_NULL || link == GFX_LINK_END) {
        return NULL;
    }
    return (GfxPrim*)(game_arena_base + (link - GFX_LINK_BIAS));
}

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

GameTexBuf* gfx_tex_deref(GfxTexRef ref)
{
    if (ref == 0 || ref > gfx_tex_count) {
        return NULL;
    }
    return (GameTexBuf*)gfx_tex_table[ref - 1];
}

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

#include <dolphin/gx.h>
#include <game/gxstate.h>
#include <game/sys_init.h>

/* Constant tables, in the order of the unit's .rodata (0x800EC928..). */
const GameBlend lbl_800EC928[5] = { { 0x1450 }, { 0x1410 }, { 0x3110 }, { 0x1300 }, { 0 } };
const GameTevIn lbl_800EC934[5] = {
    { 0, 15, 8, 10, 15, 0, 7, 4, 5, 7 },
    { 0, 10, 8, 9, 15, 0, 7, 7, 7, 5 },
    { 0, 10, 12, 8, 15, 0, 7, 4, 5, 7 },
    { 0, 15, 15, 15, 8, 0, 7, 7, 7, 4 },
    { 0, 15, 15, 15, 10, 0, 7, 7, 7, 5 },
};

/* Bss of the unit. */
GameTexBuf* lbl_801BC07C[4];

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
    {
        GXColor c = { 0, 0, 0, 0 };
        GXSetCopyClear(c, 0xFFFFFF);
    }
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
    u32 flags = prim->flags;
    u8* data = GFX_PRIM_DATA(prim);
    u32 tm = flags & 0x800;
    u32 count = prim->count_m1 + 1;
    int hc = (flags >> 7) & 1;
    u8* q;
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
    *(GameTexBuf**)(q + 2) = tex;
    prim->flags &= ~0x2700;
    prim->flags |= (mode << 8) | 0x2000;
    if (flags & 0x8000) {
        prim->tex_layers = 0;
    }
    return 1;
}

s32 fn_8009F914(GfxPrim* prim, GameTexBuf* tex, u32 mode)
{
    u32 flags = prim->flags;
    u8* data = GFX_PRIM_DATA(prim);
    u32 tm = flags & 0x800;
    u32 count = prim->count_m1 + 1;
    int hc = (flags >> 7) & 1;
    u8* q;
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
    *(GameTexBuf**)q = tex;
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
    u32 off;
    off = count * 12 + (((flags >> 7) & 1) ? count : 1) * 4 + (((flags >> 11) & 1) ? count : 0) * 8;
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

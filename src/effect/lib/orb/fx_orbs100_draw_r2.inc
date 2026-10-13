/* Retargeted from fx_orbs100_draw (same code at other offsets and constants). */
/*
 * Draws the 10 x 10 orbs of the b164 family as rotated textured squares: row i is drawn while its progress
 * counter is inside (0, 0x4000), with the row's alpha and the work colour; every orb is moved to view space and
 * drawn at its stored size, turned by an angle of 0x1850 per orb number (continuing from row to row, 3 per row
 * offset 0x850 per number modulo 3), sorted by depth. The original adds an angle base that nothing sets (the
 * register r14 of the caller): it is 0 on the PC. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxOrbs100Work_fxorbs100drawr2 {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x1FC];
    /* 0x210 */ s32 prog[8];
    /* 0x230 */ u8 pad230[0x28];
    /* 0x258 */ u8 col[3];
} FxOrbs100Work_fxorbs100drawr2;

typedef struct FxOrbs100Scratch_fxorbs100drawr2 {
    /* 0x000 */ u8 pad0[0x35C0];
    /* 0x35C0 */ Vec pos[8][8];
    /* 0x38C0 */ u8 pad38C0[0xC0];
    /* 0x3980 */ f32 size[8][8];
    /* 0x3A80 */ u8 pad3A80[0x40];
    /* 0x3AC0 */ u8 alpha[8];
} FxOrbs100Scratch_fxorbs100drawr2;

static void fx_orbs100_draw_r2(FxOrbView* view3d, FxOrbs100Work_fxorbs100drawr2* w, FxOrbs100Scratch_fxorbs100drawr2* s)
{
    GfxOT* ot;
    FxQuad1C q;
    struct {
        GfxPrim hdr;
        u8 pad[0x18];
    } p2;
    FxProjSlot vpx;
    Vec vp2;
    f32 depth;
    s32 i;
    s32 j;
    s32 base;
    s32 idx;
    s32 row;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;

#ifdef TARGET_PC
    base = 0;
#endif
    ot = fn_800A1998();
    p2.hdr.flags = 0;
    p2.hdr.count_m1 = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    fn_8009FAD4(&p2.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    fn_8009FAD4(&q.hdr, 1);
    fn_8009F914(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    row = 0;
    for (i = 0; i < 8; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            idx = row;
            q.color.r = w->col[0];
            q.color.g = w->col[1];
            q.color.b = w->col[2];
            q.color.a = s->alpha[i];
            for (j = 0; j < 8; j++) {
                a = (j % 3) * 0x850 + (idx * 0x1850 + base);
                fn_800A2768(&s->pos[i][j], view3d->view, &vpx.pos, &depth);
                vp2 = vpx.pos;
                sz = s->size[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp2;
                q.v[0].pos.x = q.v[0].pos.x + su;
                q.v[0].pos.y = q.v[0].pos.y + sv;
                q.v[1].pos = vp2;
                q.v[1].pos.x = q.v[1].pos.x - sv;
                q.v[1].pos.y = q.v[1].pos.y + su;
                q.v[2].pos = vp2;
                q.v[2].pos.x = q.v[2].pos.x - su;
                q.v[2].pos.y = q.v[2].pos.y - sv;
                q.v[3].pos = vp2;
                q.v[3].pos.x = q.v[3].pos.x + sv;
                q.v[3].pos.y = q.v[3].pos.y - su;
                fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
                idx++;
            }
        }
        row += 3;
    }
}

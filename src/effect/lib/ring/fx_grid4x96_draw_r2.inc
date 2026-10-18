/* Retargeted from fx_grid4x96_draw (same code at other offsets and constants). */
/*
 * Draws the 4 x 96 motes placed by fx_grid4x96_place while their progress is inside (0, 0x4000): every mote is
 * moved to view space and drawn as a square of its stored size in the work colour and alpha, turned by an
 * angle that depends on the group and the frame (0x1850 per group, 0x850 per group number modulo 3), sorted
 * by depth minus the size. The texture rectangle (a cell of the work area's table, chosen by the group number)
 * is looked up for every mote. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxGrid4Work_fxgrid4x96drawr2 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ GameTexBuf* tex;
    /* 0x018 */ u8 pad18[0x4];
    /* 0x01C */ s32 step;
    /* 0x020 */ u8 pad20[0xED8];
    /* 0xEF8 */ s32 prog[8][32];
    /* 0x12F8 */ u8 pad12F8[0x208];
    /* 0x1500 */ s32 spin;
    /* 0x1504 */ u8 pad1504[0x18];
    /* 0x151C */ u8 col[3];
    /* 0x151F */ u8 pad151F;
    /* 0x1520 */ s32 cells;
    /* 0x1524 */ f32 tex_w;
    /* 0x1528 */ f32 tex_h;
    /* 0x152C */ s16 tx[4];
    /* 0x1534 */ s16 ty[4];
    /* 0x153C */ s16 tw[4];
    /* 0x1544 */ s16 th[4];
} FxGrid4Work_fxgrid4x96drawr2;

typedef struct FxGrid4Scratch_fxgrid4x96drawr2 {
    /* 0x000 */ u8 pad0[0x5E0];
    /* 0x5E0 */ Vec pts[8][32];
    /* 0x11E0 */ f32 size[8][32];
    /* 0x15E0 */ u8 alpha[8][32];
} FxGrid4Scratch_fxgrid4x96drawr2;

static void fx_grid4x96_draw_r2(FxOrbView* view3d, FxGrid4Work_fxgrid4x96drawr2* w, FxGrid4Scratch_fxgrid4x96drawr2* s)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    struct {
        GfxPrim hdr;
        u32 pad;
    } p2;
    Vec vp;
    Vec vp2;
    f32 depth;
    s32 g;
    s32 j;
    s32 base;
    s32 a;
    s32 acc;
    s32 c;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 sz;
    f32 su;
    f32 sv;

    ot = fn_800A1998();
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    base = w->spin * w->step;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    p2.hdr.flags = 0;
    p2.hdr.count_m1 = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    acc = 0;
    for (g = 0; g < 8; g++) {
        a = acc + ((g % 3) * 0x850 + base);
        for (j = 0; j < 32; j++) {
            if (w->prog[g][j] > 0 && w->prog[g][j] < 0x4000) {
                c = FX_MOD(g, w->cells);
                x0 = w->tx[c];
                q.v[0].uv.u = (f32)x0 / w->tex_w;
                y0 = w->ty[c];
                q.v[0].uv.v = (f32)y0 / w->tex_h;
                q.v[1].uv.v = (f32)y0 / w->tex_h;
                x1 = x0 + w->tw[c];
                q.v[1].uv.u = (f32)x1 / w->tex_w;
                q.v[2].uv.u = (f32)x1 / w->tex_w;
                y1 = y0 + w->th[c];
                q.v[3].uv.u = (f32)x0 / w->tex_w;
                q.v[2].uv.v = (f32)y1 / w->tex_h;
                q.v[3].uv.v = (f32)y1 / w->tex_h;
                cr = w->col[0];
                cg = w->col[1];
                cb = w->col[2];
                ca = s->alpha[g][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->pts[g][j], view3d->view, &vp, &depth);
                vp2 = vp;
                sz = s->size[g][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp2;
                q.v[1].pos = vp2;
                q.v[2].pos = vp2;
                q.v[3].pos = vp2;
                q.v[0].pos.x = q.v[0].pos.x + su;
                q.v[0].pos.y = q.v[0].pos.y + sv;
                q.v[1].pos.x = q.v[1].pos.x - sv;
                q.v[1].pos.y = q.v[1].pos.y + su;
                q.v[2].pos.x = q.v[2].pos.x - su;
                q.v[2].pos.y = q.v[2].pos.y - sv;
                q.v[3].pos.x = q.v[3].pos.x + sv;
                q.v[3].pos.y = q.v[3].pos.y - su;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->size[g][j])));
            }
        }
        acc += 0x1850;
    }
}

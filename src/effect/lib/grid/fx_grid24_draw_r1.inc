/* Retargeted from fx_grid24_draw (same code at other offsets and constants). */
/*
 * Draws the 24 x 16 grid effect (placed by fx_grid24_place) as rotated
 * textured squares: first the 24 ring points of the rows that are running, then
 * the grid points whose second progress counter is inside (0, 0x4000). Every
 * point is transformed into view space and drawn at its scale, turned by an
 * angle that depends on its row, sorted by depth. `view3d` supplies the view
 * matrix (+0x230) of the effect's work area.
 */
typedef struct FxGridWork_fxgrid24drawr1 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x1584];
    /* 0x158C */ s32 row_prog[24];
    /* 0x15EC */ u8 pad15EC[0x14];
    /* 0x1600 */ u8 row_color[3];
    /* 0x1603 */ u8 pad1603[0x601];
    /* 0x1C04 */ s32 prog_b[24][16];
    /* 0x2204 */ u8 pad2204[0xC];
    /* 0x2210 */ u8 g_color[3];
} FxGridWork_fxgrid24drawr1;

typedef struct FxGridScratch_fxgrid24drawr1 {
    /* 0x000 */ u8 pad0[0xD80];
    /* 0xD80 */ Vec row_pos[24];
    /* 0xEA0 */ f32 row_y[24];
    /* 0xF00 */ u8 row_alpha[24];
    /* 0xF18 */ Vec pos[24][16];
    /* 0x2118 */ f32 y[24][16];
    /* 0x2718 */ u8 alpha[24][16];
} FxGridScratch_fxgrid24drawr1;

static void fx_grid24_draw_r1(FxOrbView* view3d, FxGridWork_fxgrid24drawr1* w, FxGridScratch_fxgrid24drawr1* s)
{
    s32 acc;
    GfxOT* ot;
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec vp2;
    f32 depth;
    s32 i;
    s32 j;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    p2.flags = 0;
    p2.count_m1 = 0;
    p2.tag = 0x28;
    p2.tex_layers = 0;
    p2.vtx_prog = 0x9B;
    p2.next = NULL;
    prim_set_mtx(&p2, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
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
    for (i = 0; i < 24; i++) {
        if (w->row_prog[i] > 0) {
            cr = w->row_color[0];
            cg = w->row_color[1];
            cb = w->row_color[2];
            ca = s->row_alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            acc = i * 0x6580;
            a = acc + (i % 5) * 0x6983;
            math_world_to_view(&s->row_pos[i], view3d->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = s->row_y[i];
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
    for (i = 0; i < 24; i++) {
        acc = i * 0x6580;
        a = acc + (i % 5) * 0x6983;
        for (j = 0; j < 16; j++) {
            if (w->prog_b[i][j] > 0 && w->prog_b[i][j] < 0x4000) {
                cr = w->g_color[0];
                cg = w->g_color[1];
                cb = w->g_color[2];
                ca = s->alpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->pos[i][j], view3d->view, &vpx.pos, &depth);
                vp2 = vpx.pos;
                sz = s->y[i][j];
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
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}

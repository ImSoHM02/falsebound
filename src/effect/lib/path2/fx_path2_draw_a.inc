/*
 * Draws the 128 sprites of ring A of a path stream of the second kind (placed by fx_path2_place_a) as squares of a
 * fixed turn: the texture window of sprite i is a cell of the atlas that slides with the frame (cell width times the
 * frame, wrapped at the atlas width, plus the sprite number times the cell width). A sprite is drawn only while its
 * progress is strictly between 0 and 0x4000. A second quad prim for tex[2] is set up like the first but never drawn.
 */
static void fx_path2_draw_a(FxOrb64Ctl* ctl, FxPath2Work* w, FxPath2Scratch* sc)
{
    FxQuad1C q;
    FxQuad1C q2;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec vp2;
    f32 depth;
    u8 cg;
    u8 cb;
    u8 ca;
    s16 tw;
    s32 cw;
    s32 i;
    s32 blend;
    s16 rem;
    s16 th;
    s16 v0;
    GfxOT* ot;
    s16 ch;
    s16 cell;
    f32 su;
    f32 sz;
    f32 sv;
    f32 fu0;
    f32 fu1;
    f32 fv0;
    f32 fv1;

    cw = w->atlas_a[4];
    tw = w->atlas_a[0];
    th = w->atlas_a[1];
    v0 = w->atlas_a[3];
    ch = w->atlas_a[5];
    rem = FX_MOD(cw * w->frame, tw);
    ot = fn_800A1998();
    p2.flags = 0;
    p2.tag = 0x28;
    p2.count_m1 = 0;
    p2.tex_layers = 0;
    p2.vtx_prog = 0x9B;
    p2.next = NULL;
    prim_set_mtx(&p2, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.tag = 0x70;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    blend = w->blend_a;
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.hdr, blend);
    }
    blend = w->blend_a;
    prim_set_tex_keep_mode(&q2.hdr, w->tex[2], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q2.hdr, blend);
    }
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (w->prog_a[i] > 0 && w->prog_a[i] < 0x4000) {
            cell = w->atlas_a[2] + FX_MOD(rem + i * cw, tw);
            fu0 = (f32)cell / (f32)tw;
            fv0 = (f32)v0 / (f32)th;
            fu1 = (f32)(cell + cw) / (f32)tw;
            fv1 = (f32)(v0 + ch) / (f32)th;
            q.v[0].uv.u = fu0;
            q.v[0].uv.v = fv0;
            q.v[1].uv.v = fv0;
            q.v[3].uv.u = fu0;
            q.v[1].uv.u = fu1;
            q.v[2].uv.u = fu1;
            q.v[2].uv.v = fv1;
            q.v[3].uv.v = fv1;
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = sc->alpha_a[i];
            q.color.r = w->col_a[0];
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&sc->pts_a[i], ctl->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = sc->size_a[i];
            su = sz * fn_800A99F4(-0x2000);
            sv = sz * fn_800A99F4(0x2000);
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

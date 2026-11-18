/*
 * Draws the 128 sprites of ring A of a path stream of the second kind (placed by fx_path3_place_a) as squares of a
 * fixed turn: the texture window of sprite i is a cell of the atlas that slides with the frame (cell width times the
 * frame, wrapped at the atlas width, plus the sprite number times the cell width). A sprite is drawn only while its
 * progress is strictly between 0 and 0x4000. A second quad prim for tex[2] is set up like the first but never drawn.
 */
static void fx_path3_draw_a(FxOrb64Ctl* ctl, FxPath3Work* w, FxPath2Scratch* sc)
{
    FxQuad1C q;
    FxQuad1C q2;
    FxProjSlot vpx;
    GfxPrim dead;
    Vec pt_view;
    f32 depth;
    u8 cg;
    u8 cb;
    u8 ca;
    s16 tex_w;
    s32 cell_w;
    s32 i;
    s32 blend;
    s16 rem;
    s16 tex_h;
    s16 cell_v;
    GfxOT* ot;
    s16 cell_h;
    s16 cell;
    f32 off_a;
    f32 size;
    f32 off_b;
    f32 u_left;
    f32 u_right;
    f32 v_top;
    f32 v_bot;

    cell_w = w->atlas_a[4];
    tex_w = w->atlas_a[0];
    tex_h = w->atlas_a[1];
    cell_v = w->atlas_a[3];
    cell_h = w->atlas_a[5];
    rem = FX_MOD(cell_w * w->frame, tex_w);
    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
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
            cell = w->atlas_a[2] + FX_MOD(rem + i * cell_w, tex_w);
            u_left = (f32)cell / (f32)tex_w;
            v_top = (f32)cell_v / (f32)tex_h;
            u_right = (f32)(cell + cell_w) / (f32)tex_w;
            v_bot = (f32)(cell_v + cell_h) / (f32)tex_h;
            q.v[0].uv.u = u_left;
            q.v[0].uv.v = v_top;
            q.v[1].uv.v = v_top;
            q.v[3].uv.u = u_left;
            q.v[1].uv.u = u_right;
            q.v[2].uv.u = u_right;
            q.v[2].uv.v = v_bot;
            q.v[3].uv.v = v_bot;
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = sc->alpha_a[i];
            q.color.r = w->col_a[0];
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&sc->pts_a[i], ctl->view, &vpx.pos, &depth);
            pt_view = vpx.pos;
            size = sc->size_a[i];
            off_a = size * math_sin(-0x2000);
            off_b = size * math_sin(0x2000);
            q.v[0].pos = pt_view;
            q.v[1].pos = pt_view;
            q.v[2].pos = pt_view;
            q.v[3].pos = pt_view;
            q.v[0].pos.x = q.v[0].pos.x + off_a;
            q.v[0].pos.y = q.v[0].pos.y + off_b;
            q.v[1].pos.x = q.v[1].pos.x - off_b;
            q.v[1].pos.y = q.v[1].pos.y + off_a;
            q.v[2].pos.x = q.v[2].pos.x - off_a;
            q.v[2].pos.y = q.v[2].pos.y - off_b;
            q.v[3].pos.x = q.v[3].pos.x + off_b;
            q.v[3].pos.y = q.v[3].pos.y - off_a;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}

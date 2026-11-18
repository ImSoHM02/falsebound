/*
 * Draws b105's sparks as turned squares of tex[0] (the fx_volley_trail_draw shape): a spark is drawn while its
 * progress is strictly between 0 and 0x4000. Its angle is frame x sspin + row x 0x5368 + column x 0x6856. The
 * projection goes through the vertex of a one-vertex prim that is set up and never drawn.
 */
static void fx_b105_sparks_draw(FxWaveCtl* ctl, B105Work* w, B105Scratch* s)
{
    FxQuad1C q;
    FxPrim1 proj;
    Vec pt;
    Vec pt_view;
    f32 depth[2];
    int i;
    int j;
    s32 spin_angle;
    s32 spin;
    GfxOT* ot;
    f32 off_a;
    f32 size;
    f32 off_b;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    spin = w->frame * w->sspin;
    ot = gfx_get_ot();
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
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
    proj.hdr.flags = GFX_PRIM_POINTS;
    proj.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    proj.hdr.count_m1 = 0;
    proj.hdr.tex_layers = 0;
    proj.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    proj.hdr.next = NULL;
    prim_set_mtx(&proj.hdr, 1);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            if (w->sprog[i][j] > 0 && w->sprog[i][j] < 0x4000) {
                spin_angle = spin + (i * 0x5368 + j * 0x6856);
                pt = s->spos[i][j];
                math_world_to_view(&pt, ctl->view, &proj.pos, depth);
                size = s->ssize[i][j];
                pt_view = proj.pos;
                off_a = size * math_sin(spin_angle - 0x2000);
                off_b = size * math_sin(spin_angle + 0x2000);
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
                cr = w->scol[0];
                cg = w->scol[1];
                cb = w->scol[2];
                ca = s->salpha[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
}

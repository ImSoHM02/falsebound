/*
 * Draws the motes of part P of the burst effects (placed by fx_burst_p_place) on each line while their progress is
 * inside (0, 0x4000): the point is moved to view space and the quad is a square of the stored glow size turned by an
 * angle that depends on the mote number (0x6580 per mote, 0x6983 per number modulo 5). The texture window of mote i
 * is a cell of an atlas that slides with the frame (cell width times the frame, wrapped at the atlas width, plus
 * the mote number times the cell width). The second quad prim (texture 2) is set up but never drawn.
 */
static void fx_burst_p_draw(FxWaveHost230* host, FxBurstP* w, FxBurstPScratch* s)
{
    s16 cell;
    FxQuad1C q;
    FxQuad1C q2;
    GfxPrim dead;
    FxProjSlot proj;
    Vec pt_view;
    f32 pt_depth;
    s32 n;
    s32 l;
    s32 i;
    s32 spin;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s16 cell_w;
    s16 tex_w;
    s16 cell_v;
    s16 cell_h;
    s16 rem;
    s16 tex_h;
    GfxOT* ot;
    f32 pt_size;
    f32 off_a;
    f32 off_b;
    f32 u_left;
    f32 u_right;
    f32 v_top;
    f32 v_bot;

    cell_w = w->atlas[4];
    tex_w = w->atlas[0];
    tex_h = w->atlas[1];
    cell_v = w->atlas[3];
    cell_h = w->atlas[5];
    n = w->npts;
    rem = FX_MOD(cell_w * w->frame, w->atlas[0]);
    cell = w->atlas[2] + rem;
    ot = gfx_get_ot();
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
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
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[2], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (l = 0; l < n; l++) {
        for (i = 0; i < 192; i++) {
            if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
                cell = w->atlas[2] + FX_MOD(rem + i * cell_w, tex_w);
                spin = i * 0x6580 + (i % 5) * 0x6983;
                u_left = (f32)cell / (f32)tex_w;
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
                cr = w->col[0];
                cg = w->col[1];
                cb = w->col[2];
                ca = s->alpha1[i];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->pts[l][i], host->view, &proj.pos, &pt_depth);
                pt_view = proj.pos;
                pt_size = s->size[i];
                off_a = pt_size * math_sin(spin - 0x2000);
                off_b = pt_size * math_sin(spin + 0x2000);
                q.v[0].pos = pt_view;
                q.v[1].pos = pt_view;
                q.v[2].pos = pt_view;
                q.v[3].pos = pt_view;
                q.v[0].pos.x += off_a;
                q.v[0].pos.y += off_b;
                q.v[1].pos.x -= off_b;
                q.v[1].pos.y += off_a;
                q.v[2].pos.x -= off_a;
                q.v[2].pos.y -= off_b;
                q.v[3].pos.x += off_b;
                q.v[3].pos.y -= off_a;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * pt_depth));
            }
        }
    }
}

/*
 * Draws the 192 textured strips of part Q of the burst effects (the spark pairs placed by fx_pairs192_place) while
 * their progress is inside (0, 0x4000): every strip runs between the two stored view points (fx_strip_quad, width 4
 * at both ends), the colour is colour B (alpha 0) at the first end and colour A with the strip's own alpha at the
 * second. The depth is the distance of the first point.
 */
static void fx_burst_q_pairs_draw(FxWaveHost230* host, FxBurstQ* w, FxBurstQScratch* s)
{
    FxQuadT q;
    f32 seg_depth[2];
    Vec seg_view[2];
    Vec out[4];
    FxPrim1 dead;
    s32 i;
    u8 cola_r;
    u8 cola_g;
    u8 cola_b;
    u8 colb_r;
    u8 colb_g;
    u8 colb_b;
    u8 pair_a;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[2], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 192; i++) {
        if (w->prog192[i] > 0 && w->prog192[i] < 0x4000) {
            cola_r = w->ca[0];
            cola_g = w->ca[1];
            cola_b = w->ca[2];
            colb_r = w->cb[0];
            colb_g = w->cb[1];
            colb_b = w->cb[2];
            pair_a = s->palpha[i];
            q.q.v[0].color.r = colb_r;
            q.q.v[0].color.g = colb_g;
            q.q.v[0].color.b = colb_b;
            q.q.v[0].color.a = 0;
            q.q.v[1].color.r = colb_r;
            q.q.v[1].color.g = colb_g;
            q.q.v[1].color.b = colb_b;
            q.q.v[1].color.a = 0;
            q.q.v[2].color.r = cola_r;
            q.q.v[2].color.g = cola_g;
            q.q.v[2].color.b = cola_b;
            q.q.v[2].color.a = pair_a;
            q.q.v[3].color.r = cola_r;
            q.q.v[3].color.g = cola_g;
            q.q.v[3].color.b = cola_b;
            q.q.v[3].color.a = pair_a;
            math_world_to_view(&s->pairs[i][0], host->view, &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            math_world_to_view(&s->pairs[i][1], host->view, &dead.pos, &seg_depth[1]);
            seg_view[1] = dead.pos;
            fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, 4.0f, 4.0f);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]) - 1);
        }
    }
}

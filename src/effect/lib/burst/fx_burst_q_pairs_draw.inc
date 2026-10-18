/*
 * Draws the 192 textured strips of part Q of the burst effects (the spark pairs placed by fx_pairs192_place) while
 * their progress is inside (0, 0x4000): every strip runs between the two stored view points (fx_strip_quad, width 4
 * at both ends), the colour is colour B (alpha 0) at the first end and colour A with the strip's own alpha at the
 * second. The depth is the distance of the first point.
 */
static void fx_burst_q_pairs_draw(FxWaveHost230* host, FxBurstQ* w, FxBurstQScratch* s)
{
    FxQuadT q;
    GfxPrim dead;
    f32 zr[2];
    Vec pc;
    FxProjSlot tmpx;
    Vec cur;
    Vec out[4];
    s32 i;
    GfxOT* ot;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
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
            q.q.v[0].color.r = w->cb[0];
            q.q.v[0].color.g = w->cb[1];
            q.q.v[0].color.b = w->cb[2];
            q.q.v[0].color.a = 0;
            q.q.v[1].color.r = w->cb[0];
            q.q.v[1].color.g = w->cb[1];
            q.q.v[1].color.b = w->cb[2];
            q.q.v[1].color.a = 0;
            q.q.v[2].color.r = w->ca[0];
            q.q.v[2].color.g = w->ca[1];
            q.q.v[2].color.b = w->ca[2];
            q.q.v[2].color.a = s->palpha[i];
            q.q.v[3].color.r = w->ca[0];
            q.q.v[3].color.g = w->ca[1];
            q.q.v[3].color.b = w->ca[2];
            q.q.v[3].color.a = s->palpha[i];
            math_world_to_view(&s->pairs[i][0], host->view, &tmpx.pos, &zr[0]);
            pc = tmpx.pos;
            math_world_to_view(&s->pairs[i][1], host->view, &tmpx.pos, &zr[1]);
            cur = tmpx.pos;
            fx_strip_quad(out, pc, cur, zr, 4.0f, 4.0f);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]) - 1);
        }
    }
}

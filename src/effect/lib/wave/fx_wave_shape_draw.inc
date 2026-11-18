/*
 * Draws the cross-section band of the wave ring (fx_wave_shape filled the tables) while its progress t is in
 * (0, 0x4000): point0 is moved to view space and the band between the outer and the inner circle is drawn as 32
 * quads, fading from nothing at the outer rim to colour A with the shape alpha at the inner one. The depth is
 * biased by 1.
 */
static void fx_wave_shape_draw(FxWaveHost230* host, FxWaveWork* w, FxWaveScratch* s)
{
    f32 depth;
    Vec* vp;
    FxProjSlot vpx;
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    s32 k;
    s32 m;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    vp = &vpx.pos;
    if (w->t > 0 && w->t < 0x4000) {
        math_world_to_view(&s->point0, host->view, vp, &depth);
        for (m = 0; m < 1; m++) {
            if (m == 0) {
                q.v[0].color.r = w->cb_r;
                q.v[0].color.g = w->cb_g;
                q.v[0].color.b = w->cb_b;
                q.v[0].color.a = 0;
                q.v[1].color.r = w->cb_r;
                q.v[1].color.g = w->cb_g;
                q.v[1].color.b = w->cb_b;
                q.v[1].color.a = 0;
                q.v[2].color.r = w->ca_r;
                q.v[2].color.g = w->ca_g;
                q.v[2].color.b = w->ca_b;
                q.v[2].color.a = s->shape_alpha;
                q.v[3].color.r = w->ca_r;
                q.v[3].color.g = w->ca_g;
                q.v[3].color.b = w->ca_b;
                q.v[3].color.a = s->shape_alpha;
            } else {
                q.v[0].color.r = w->ca_r;
                q.v[0].color.g = w->ca_g;
                q.v[0].color.b = w->ca_b;
                q.v[0].color.a = s->shape_alpha;
                q.v[1].color.r = w->ca_r;
                q.v[1].color.g = w->ca_g;
                q.v[1].color.b = w->ca_b;
                q.v[1].color.a = s->shape_alpha;
                q.v[2].color.r = w->cb_r;
                q.v[2].color.g = w->cb_g;
                q.v[2].color.b = w->cb_b;
                q.v[2].color.a = 0;
                q.v[3].color.r = w->cb_r;
                q.v[3].color.g = w->cb_g;
                q.v[3].color.b = w->cb_b;
                q.v[3].color.a = 0;
            }
            for (k = 0; k < 32; k++) {
                q.v[0].pos = vpx.pos;
                q.v[1].pos = vpx.pos;
                q.v[2].pos = vpx.pos;
                q.v[3].pos = vpx.pos;
                q.v[0].pos.x += s->halo_sin[m][k];
                q.v[0].pos.y += s->halo_cos[m][k];
                q.v[1].pos.x += s->halo_sin[m][k + 1];
                q.v[1].pos.y += s->halo_cos[m][k + 1];
                q.v[2].pos.x += s->halo_sin[m + 1][k + 1];
                q.v[2].pos.y += s->halo_cos[m + 1][k + 1];
                q.v[3].pos.x += s->halo_sin[m + 1][k];
                q.v[3].pos.y += s->halo_cos[m + 1][k];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
            }
        }
    }
}

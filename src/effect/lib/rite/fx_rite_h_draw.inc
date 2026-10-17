/*
 * Draws the five glowing helices of the rite (fx_rite_h_place) whose progress is above 0: the helix centre is
 * moved to view space; two bands of 24 quads between the three radii, the first from nothing outside to
 * colour A (with the helix alpha) inside, the second from colour A to nothing. The depth is biased by 1.
 */
static void fx_rite_h_draw(FxWaveHost230* host, FxRiteWork* w, FxRiteScratch* s)
{
    s32 m;
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    FxProjSlot vpx;
    f32 depth;
    s32 i;
    s32 k;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 5; i++) {
        if (w->prog_h[i] > 0) {
            math_world_to_view(&s->cen_h[i], host->view, &vpx.pos, &depth);
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->ch4[i];
                    q.v[0].color.g = w->ch5[i];
                    q.v[0].color.b = w->ch6[i];
                    q.v[0].color.a = 0;
                    q.v[1].color.r = w->ch4[i];
                    q.v[1].color.g = w->ch5[i];
                    q.v[1].color.b = w->ch6[i];
                    q.v[1].color.a = 0;
                    q.v[2].color.r = w->ch1[i];
                    q.v[2].color.g = w->ch2[i];
                    q.v[2].color.b = w->ch3[i];
                    q.v[2].color.a = s->alpha_h[i];
                    q.v[3].color.r = w->ch1[i];
                    q.v[3].color.g = w->ch2[i];
                    q.v[3].color.b = w->ch3[i];
                    q.v[3].color.a = s->alpha_h[i];
                } else {
                    q.v[0].color.r = w->ch1[i];
                    q.v[0].color.g = w->ch2[i];
                    q.v[0].color.b = w->ch3[i];
                    q.v[0].color.a = s->alpha_h[i];
                    q.v[1].color.r = w->ch1[i];
                    q.v[1].color.g = w->ch2[i];
                    q.v[1].color.b = w->ch3[i];
                    q.v[1].color.a = s->alpha_h[i];
                    q.v[2].color.r = w->ch4[i];
                    q.v[2].color.g = w->ch5[i];
                    q.v[2].color.b = w->ch6[i];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->ch4[i];
                    q.v[3].color.g = w->ch5[i];
                    q.v[3].color.b = w->ch6[i];
                    q.v[3].color.a = 0;
                }
                for (k = 0; k < 24; k++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->x_h[i][m][k];
                    q.v[0].pos.y += s->y_h[i][m][k];
                    q.v[1].pos.x += s->x_h[i][m][k + 1];
                    q.v[1].pos.y += s->y_h[i][m][k + 1];
                    q.v[2].pos.x += s->x_h[i][m + 1][k + 1];
                    q.v[2].pos.y += s->y_h[i][m + 1][k + 1];
                    q.v[3].pos.x += s->x_h[i][m + 1][k];
                    q.v[3].pos.y += s->y_h[i][m + 1][k];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
                }
            }
        }
    }
}

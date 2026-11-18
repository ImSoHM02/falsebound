/*
 * Draws the 16 discs of the wave field (fx_wave_rings16 filled the sine tables) for the rings whose life16 is
 * positive and whose progress is below 0x4000: the centre of ring e is moved to view space and the first
 * radius is drawn as eight quads (the centre and three consecutive rim points, the centre in the first
 * colour and the rim in the second), the band between the two radii as sixteen quads (second colour on the
 * inner rim, nothing on the outer). The depth is biased by the ring's second radius for e > 0.
 */
static void fx_wave_discs_draw(FxWaveHost* host, FxWaveWork* w, FxWaveScratch* s)
{
    f32 depth;
    FxProjSlot vpx;
    FxQuadCP q;
    GfxPrim dead;
    s32 e;
    s32 m;
    s32 i;
    GfxOT* ot;
    s32 bias;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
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
    for (e = 0; e < 16; e++) {
        if (w->life16[e] > 0 && w->prog16[e] < 0x4000) {
            math_world_to_view(&w->disc_pos[e], host->view, &vpx.pos, &depth);
            if (e == 0) {
                bias = 0;
            } else {
                bias = (s32)w->rb16[e];
            }
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->c2r;
                    q.v[0].color.g = w->c2g;
                    q.v[0].color.b = w->c2b;
                    q.v[0].color.a = s->alpha16[e][0];
                    q.v[1].color.r = w->c3r;
                    q.v[1].color.g = w->c3g;
                    q.v[1].color.b = w->c3b;
                    q.v[1].color.a = s->alpha16[e][1];
                    q.v[2].color.r = q.v[1].color.r;
                    q.v[2].color.g = q.v[1].color.g;
                    q.v[2].color.b = q.v[1].color.b;
                    q.v[2].color.a = q.v[1].color.a;
                    q.v[3].color.r = q.v[1].color.r;
                    q.v[3].color.g = q.v[1].color.g;
                    q.v[3].color.b = q.v[1].color.b;
                    q.v[3].color.a = q.v[1].color.a;
                    for (i = 0; i < 16; i += 2) {
                        q.v[0].pos = vpx.pos;
                        q.v[1].pos = vpx.pos;
                        q.v[2].pos = vpx.pos;
                        q.v[3].pos = vpx.pos;
                        q.v[1].pos.x += s->sin16[e][0][i];
                        q.v[1].pos.y += s->cos16[e][0][i];
                        q.v[2].pos.x += s->sin16[e][0][i + 1];
                        q.v[2].pos.y += s->cos16[e][0][i + 1];
                        q.v[3].pos.x += s->sin16[e][0][i + 2];
                        q.v[3].pos.y += s->cos16[e][0][i + 2];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                    }
                } else {
                    q.v[0].color.r = w->c3r;
                    q.v[0].color.g = w->c3g;
                    q.v[0].color.b = w->c3b;
                    q.v[0].color.a = s->alpha16[e][1];
                    q.v[1].color.r = q.v[0].color.r;
                    q.v[1].color.g = q.v[0].color.g;
                    q.v[1].color.b = q.v[0].color.b;
                    q.v[1].color.a = q.v[0].color.a;
                    q.v[2].color.r = 0;
                    q.v[2].color.g = 0;
                    q.v[2].color.b = 0;
                    q.v[2].color.a = 0;
                    q.v[3].color.r = q.v[2].color.r;
                    q.v[3].color.g = q.v[2].color.g;
                    q.v[3].color.b = q.v[2].color.b;
                    q.v[3].color.a = q.v[2].color.a;
                    for (i = 0; i < 16; i++) {
                        q.v[0].pos = vpx.pos;
                        q.v[1].pos = vpx.pos;
                        q.v[2].pos = vpx.pos;
                        q.v[3].pos = vpx.pos;
                        q.v[0].pos.x += s->sin16[e][0][i];
                        q.v[0].pos.y += s->cos16[e][0][i];
                        q.v[1].pos.x += s->sin16[e][0][i + 1];
                        q.v[1].pos.y += s->cos16[e][0][i + 1];
                        q.v[2].pos.x += s->sin16[e][1][i + 1];
                        q.v[2].pos.y += s->cos16[e][1][i + 1];
                        q.v[3].pos.x += s->sin16[e][1][i];
                        q.v[3].pos.y += s->cos16[e][1][i];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                    }
                }
            }
        }
    }
}

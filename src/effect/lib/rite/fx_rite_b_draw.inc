/*
 * Draws the two spiralling bands of the rite (fx_rite_b_place): each band origin is moved to view space. The
 * first circle is drawn as eight quads (the origin in colour 1, the rim in colour 2), the ring between the two
 * circles as sixteen quads (colour 2 inside, nothing outside). The depth of the second band is biased by its
 * second radius.
 */
static void fx_rite_b_draw(FxWaveHost230* host, FxRiteWork* w, FxRiteScratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    s32 j;
    s32 m;
    s32 i;
    GfxOT* ot;
    s32 bias;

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
    for (j = 0; j < 2; j++) {
        math_world_to_view(&w->org[j], host->view, &vpx.pos, &depth);
        if (j == 0) {
            bias = 0;
        } else {
            bias = (s32)w->rb[j];
        }
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->cb1[0];
                q.v[0].color.g = w->cb1[1];
                q.v[0].color.b = w->cb1[2];
                q.v[0].color.a = w->cb1[3];
                q.v[1].color.r = w->cb2[0];
                q.v[1].color.g = w->cb2[1];
                q.v[1].color.b = w->cb2[2];
                q.v[1].color.a = w->cb2[3];
                q.v[2].color.r = w->cb2[0];
                q.v[2].color.g = w->cb2[1];
                q.v[2].color.b = w->cb2[2];
                q.v[2].color.a = w->cb2[3];
                q.v[3].color.r = w->cb2[0];
                q.v[3].color.g = w->cb2[1];
                q.v[3].color.b = w->cb2[2];
                q.v[3].color.a = w->cb2[3];
                for (i = 0; i < 16; i += 2) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[1].pos.x += s->sin_b[j][0][i];
                    q.v[1].pos.y += s->cos_b[j][0][i];
                    q.v[2].pos.x += s->sin_b[j][0][i + 1];
                    q.v[2].pos.y += s->cos_b[j][0][i + 1];
                    q.v[3].pos.x += s->sin_b[j][0][i + 2];
                    q.v[3].pos.y += s->cos_b[j][0][i + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                }
            } else {
                q.v[0].color.r = w->cb2[0];
                q.v[0].color.g = w->cb2[1];
                q.v[0].color.b = w->cb2[2];
                q.v[0].color.a = w->cb2[3];
                q.v[1].color.r = w->cb2[0];
                q.v[1].color.g = w->cb2[1];
                q.v[1].color.b = w->cb2[2];
                q.v[1].color.a = w->cb2[3];
                q.v[2].color.r = 0;
                q.v[2].color.g = 0;
                q.v[2].color.b = 0;
                q.v[2].color.a = 0;
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->sin_b[j][0][i];
                    q.v[0].pos.y += s->cos_b[j][0][i];
                    q.v[1].pos.x += s->sin_b[j][0][i + 1];
                    q.v[1].pos.y += s->cos_b[j][0][i + 1];
                    q.v[2].pos.x += s->sin_b[j][1][i + 1];
                    q.v[2].pos.y += s->cos_b[j][1][i + 1];
                    q.v[3].pos.x += s->sin_b[j][1][i];
                    q.v[3].pos.y += s->cos_b[j][1][i];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                }
            }
        }
    }
}

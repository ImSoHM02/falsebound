/*
 * Draws the 24 ring sprites and the 24 x 16 grid sprites of the mote grid (z039) round the model w->cur (placed by
 * fx_grid2_place): rotated squares with the whole texture, the angle from the sprite's number and its row. A ring sprite
 * is drawn while its row counter is positive, a grid sprite while its counter is strictly between 0 and 0x4000.
 */
static void fx_grid2_draw(FxOrb64Ctl* ctl, FxGrid2Work* w, FxGrid2Scratch* sc)
{
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec c;
    Vec pt;
    Vec vp2;
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 j;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;

    c = w->mpos[w->cur];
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
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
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
    for (i = 0; i < 24; i++) {
        if (w->row_prog[i] > 0) {
            PSVECAdd(&c, &sc->row_pos[i], &pt);
            q.color.r = w->row_color[0];
            q.color.g = w->row_color[1];
            q.color.b = w->row_color[2];
            q.color.a = sc->row_alpha[i];
            a = i * 0x6580 + (i % 5) * 0x6983;
            math_world_to_view(&pt, ctl->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = sc->row_y[i];
            su = sz * fn_800A99F4(a - 0x2000);
            sv = sz * fn_800A99F4(a + 0x2000);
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
    for (i = 0; i < 24; i++) {
        a = i * 0x6580 + (i % 5) * 0x6983;
        for (j = 0; j < 16; j++) {
            if (w->prog_b[i][j] > 0 && w->prog_b[i][j] < 0x4000) {
                PSVECAdd(&c, &sc->pos[i][j], &pt);
                q.color.r = w->g_color[0];
                q.color.g = w->g_color[1];
                q.color.b = w->g_color[2];
                q.color.a = sc->alpha[i][j];
                math_world_to_view(&pt, ctl->view, &vpx.pos, &depth);
                vp2 = vpx.pos;
                sz = sc->y[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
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
}

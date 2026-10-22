/*
 * Draws the sprites of rings B and C of a path stream (placed by fx_path_place_bc) as rotated squares with the
 * whole texture: ring B in its own colour, ring C in another; a sprite is drawn only while its progress is strictly
 * between 0 and 0x4000.
 */
static void fx_path_draw_bc(FxOrb64Ctl* ctl, FxPathWork* w, FxPathScratch* sc)
{
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec vp2;
    f32 depth;
    s32 i;
    GfxOT* ot;
    s32 j;
    s32 k;
    s32 blend;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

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
    blend = w->blend_b;
    prim_set_tex_keep_mode(&q.hdr, w->tex1, 0);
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
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 24; j++) {
            if (w->prog_b[i][j] > 0 && w->prog_b[i][j] < 0x4000) {
                a = j * 0x6580 + (j % 5) * 0x6983;
                cr = w->col_b[0];
                cg = w->col_b[1];
                cb = w->col_b[2];
                ca = sc->alpha_b[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&sc->pos_b[i][j], ctl->view, &vpx.pos, &depth);
                vp2 = vpx.pos;
                sz = sc->size_b[i][j];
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
    for (k = 0; k < ctl->nb; k++) {
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 10; j++) {
                if (w->prog_c[k][i][j] > 0 && w->prog_c[k][i][j] < 0x4000) {
                    a = i * 0x6580 + (i % 5) * 0x6983;
                    cr = w->col_c[0];
                    cg = w->col_c[1];
                    cb = w->col_c[2];
                    ca = sc->alpha_c[k][i][j];
                    q.color.r = cr;
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = ca;
                    math_world_to_view(&sc->pos_c[k][i][j], ctl->view, &vpx.pos, &depth);
                    vp2 = vpx.pos;
                    sz = sc->size_c[k][i][j];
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
}

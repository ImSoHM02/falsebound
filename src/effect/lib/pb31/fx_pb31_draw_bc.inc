/*
 * Draws the sprites of rings B, C and D of b031's stream (placed by fx_pb31_place_bc; fx_path3_draw_bc on one segment):
 * ring B as rotated squares (tex[2]), ring C as squares of a fixed turn with the texture window of an atlas that slides
 * with the frame (tex[1], like ring A), ring D (the glints) as rotated squares again (tex[2]). A sprite is drawn only
 * while its progress is strictly between 0 and 0x4000. Ring B and the glints share the quad q3. The projections go
 * through the vertex of a one-vertex prim that is set up and never drawn.
 */
static void fx_pb31_draw_bc(FxOrb64Ctl* ctl, FxPb31Work* w, FxPb31Scratch* sc)
{
    FxQuad1C q;
    FxQuad1C q3;
    FxPrim1 p2;
    Vec vb;
    Vec vc;
    Vec vd;
    f32 depth;
    GfxOT* ot;
    s32 i;
    s32 k;
    s32 ik;
    s32 blend;
    s32 a;
    s16 cw;
    s16 tw;
    s16 th;
    s16 v0;
    s16 ch;
    s16 rem;
    s16 cell;
    f32 sz;
    f32 su;
    f32 sv;
    f32 fu0;
    f32 fu1;
    f32 fv0;
    f32 fv1;

    cw = w->atlas_c[4];
    tw = w->atlas_c[0];
    th = w->atlas_c[1];
    ch = w->atlas_c[5];
    v0 = w->atlas_c[3];
    rem = FX_MOD(cw * w->frame, tw);
    ot = fn_800A1998();
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q3.hdr.flags = 0x806;
    q3.hdr.tag = 0x70;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = 0x9D9D9D9DBull;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    blend = w->blend_b;
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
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
    prim_set_tex_keep_mode(&q3.hdr, w->tex[2], 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (k = 0; k < 20; k++) {
        if (w->prog_b[k] > 0 && w->prog_b[k] < 0x4000) {
            q3.color.r = w->col_b[0];
            q3.color.g = w->col_b[1];
            q3.color.b = w->col_b[2];
            q3.color.a = sc->alpha_b[k];
            a = k * 0x6580 + (k % 5) * 0x6983;
            math_world_to_view(&sc->pos_b[k], ctl->view, &p2.pos, &depth);
            vb = p2.pos;
            sz = sc->size_b[k];
            su = sz * fn_800A99F4(a - 0x2000);
            sv = sz * fn_800A99F4(a + 0x2000);
            q3.v[0].pos = vb;
            q3.v[1].pos = vb;
            q3.v[2].pos = vb;
            q3.v[3].pos = vb;
            q3.v[0].pos.x = q3.v[0].pos.x + su;
            q3.v[0].pos.y = q3.v[0].pos.y + sv;
            q3.v[1].pos.x = q3.v[1].pos.x - sv;
            q3.v[1].pos.y = q3.v[1].pos.y + su;
            q3.v[2].pos.x = q3.v[2].pos.x - su;
            q3.v[2].pos.y = q3.v[2].pos.y - sv;
            q3.v[3].pos.x = q3.v[3].pos.x + sv;
            q3.v[3].pos.y = q3.v[3].pos.y - su;
            gfx_submit(&q3.hdr, ot, (u32)(4.0f * depth));
        }
    }
    for (i = 0, ik = 0; i < 20; i++, ik += cw) {
        for (k = 0; k < 8; k++) {
            if (w->prog_c[i][k] > 0 && w->prog_c[i][k] < 0x4000) {
                cell = w->atlas_c[2] + FX_MOD(rem + ik, tw);
                fu0 = (f32)cell / (f32)tw;
                fu1 = (f32)(cell + cw) / (f32)tw;
                fv0 = (f32)v0 / (f32)th;
                fv1 = (f32)(v0 + ch) / (f32)th;
                q.v[0].uv.u = fu0;
                q.v[0].uv.v = fv0;
                q.v[1].uv.v = fv0;
                q.v[3].uv.u = fu0;
                q.v[1].uv.u = fu1;
                q.v[2].uv.u = fu1;
                q.v[2].uv.v = fv1;
                q.v[3].uv.v = fv1;
                q.color.r = w->col_c[0];
                q.color.g = w->col_c[1];
                q.color.b = w->col_c[2];
                q.color.a = sc->alpha_c[i][k];
                math_world_to_view(&sc->pos_c[i][k], ctl->view, &p2.pos, &depth);
                vc = p2.pos;
                sz = sc->size_c[i][k];
                su = sz * fn_800A99F4(-0x2000);
                sv = sz * fn_800A99F4(0x2000);
                q.v[0].pos = vc;
                q.v[1].pos = vc;
                q.v[2].pos = vc;
                q.v[3].pos = vc;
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
    for (i = 0; i < 20; i++) {
        a = i * 0x6580 + (i % 5) * 0x6983;
        for (k = 0; k < 8; k++) {
            if (w->prog_c[i][k] > 0 && w->prog_c[i][k] < 0x4000) {
                q3.color.r = w->col_d[0];
                q3.color.g = w->col_d[1];
                q3.color.b = w->col_d[2];
                q3.color.a = sc->alpha_d[i][k];
                math_world_to_view(&sc->pos_d[i][k], ctl->view, &p2.pos, &depth);
                vd = p2.pos;
                sz = sc->size_d[i][k];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q3.v[0].pos = vd;
                q3.v[1].pos = vd;
                q3.v[2].pos = vd;
                q3.v[3].pos = vd;
                q3.v[0].pos.x = q3.v[0].pos.x + su;
                q3.v[0].pos.y = q3.v[0].pos.y + sv;
                q3.v[1].pos.x = q3.v[1].pos.x - sv;
                q3.v[1].pos.y = q3.v[1].pos.y + su;
                q3.v[2].pos.x = q3.v[2].pos.x - su;
                q3.v[2].pos.y = q3.v[2].pos.y - sv;
                q3.v[3].pos.x = q3.v[3].pos.x + sv;
                q3.v[3].pos.y = q3.v[3].pos.y - su;
                gfx_submit(&q3.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}

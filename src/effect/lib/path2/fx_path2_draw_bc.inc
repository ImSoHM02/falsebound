/*
 * Draws the sprites of rings B, C and D of a path stream of the second kind (placed by fx_path2_place_bc): ring B as
 * rotated squares (tex[2]), ring C as squares of a fixed turn with the texture window of an atlas that slides with the
 * frame (tex[1], like ring A), ring D (the glints) as rotated squares again (tex[2]). A sprite is drawn only while its
 * progress is strictly between 0 and 0x4000. Ring B and the glints share the quad q3.
 */
static void fx_path2_draw_bc(FxOrb64Ctl* ctl, FxPath2Work* w, FxPath2Scratch* sc)
{
    FxQuad1C q;
    FxQuad1C q3;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec vp2;
    Vec vp3;
    f32 depth;
    u8 cg;
    u8 cb;
    u8 ca;
    s16 tw;
    s16 cw;
    s32 i;
    s32 j;
    s32 k;
    s32 blend;
    s32 a;
    s16 rem;
    s16 th;
    s16 v0;
    GfxOT* ot;
    s16 ch;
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
    rem = FX_MOD(cw * w->frame, w->atlas_c[0]);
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
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            if (w->prog_b[j][k] > 0 && w->prog_b[j][k] < 0x4000) {
                a = k * 0x6580 + (k % 5) * 0x6983;
                cg = w->col_b[1];
                cb = w->col_b[2];
                ca = sc->alpha_b[j][k];
                q3.color.r = w->col_b[0];
                q3.color.g = cg;
                q3.color.b = cb;
                q3.color.a = ca;
                math_world_to_view(&sc->pos_b[j][k], ctl->view, &vpx.pos, &depth);
                vp2 = vpx.pos;
                sz = sc->size_b[j][k];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q3.v[0].pos = vp2;
                q3.v[1].pos = vp2;
                q3.v[2].pos = vp2;
                q3.v[3].pos = vp2;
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
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            for (i = 0; i < 6; i++) {
                if (w->prog_c[j][k][i] > 0 && w->prog_c[j][k][i] < 0x4000) {
                    cell = w->atlas_c[2] + FX_MOD(rem + k * cw, tw);
                    fu0 = (f32)cell / (f32)tw;
                    fv0 = (f32)v0 / (f32)th;
                    fu1 = (f32)(cell + cw) / (f32)tw;
                    fv1 = (f32)(v0 + ch) / (f32)th;
                    q.v[0].uv.u = fu0;
                    q.v[0].uv.v = fv0;
                    q.v[1].uv.v = fv0;
                    q.v[3].uv.u = fu0;
                    q.v[1].uv.u = fu1;
                    q.v[2].uv.u = fu1;
                    q.v[2].uv.v = fv1;
                    q.v[3].uv.v = fv1;
                    cg = w->col_c[1];
                    cb = w->col_c[2];
                    ca = sc->alpha_c[j][k][i];
                    q.color.r = w->col_c[0];
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = ca;
                    math_world_to_view(&sc->pos_c[j][k][i], ctl->view, &vpx.pos, &depth);
                    vp3 = vpx.pos;
                    sz = sc->size_c[j][k][i];
                    su = sz * fn_800A99F4(-0x2000);
                    sv = sz * fn_800A99F4(0x2000);
                    q.v[0].pos = vp3;
                    q.v[1].pos = vp3;
                    q.v[2].pos = vp3;
                    q.v[3].pos = vp3;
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
    for (j = 0; j < ctl->nb; j++) {
        for (k = 0; k < 18; k++) {
            for (i = 0; i < 6; i++) {
                if (w->prog_c[j][k][i] > 0 && w->prog_c[j][k][i] < 0x4000) {
                    a = k * 0x6580 + (k % 5) * 0x6983;
                    cg = w->col_d[1];
                    cb = w->col_d[2];
                    ca = sc->alpha_d[j][k][i];
                    q3.color.r = w->col_d[0];
                    q3.color.g = cg;
                    q3.color.b = cb;
                    q3.color.a = ca;
                    math_world_to_view(&sc->pos_d[j][k][i], ctl->view, &vpx.pos, &depth);
                    vp2 = vpx.pos;
                    sz = sc->size_d[j][k][i];
                    su = sz * fn_800A99F4(a - 0x2000);
                    sv = sz * fn_800A99F4(a + 0x2000);
                    q3.v[0].pos = vp2;
                    q3.v[1].pos = vp2;
                    q3.v[2].pos = vp2;
                    q3.v[3].pos = vp2;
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
}

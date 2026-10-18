/*
 * Draws the three burst rings of part A of the b007 family (fx_rings3_draw for ten beams of 24 points): a textured
 * square per point whose progress is inside (0, 0x4000), turned by an angle of the point's running number (rings 0 and
 * 1 add their own spin); the third ring skips points with alpha 0 and scales its colour by the alpha over its maximum.
 */
static void fx_b7_rings_draw(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    FxQuad1C q2;
    FxQuad1C q3;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec va;
    Vec vb;
    Vec vc;
    f32 depth;
    s32 e;
    s32 i;
    s32 j = 7;
    s32 a;
    s32 ang;
    u8 al;
    u8 cr;
    u8 cg;
    u8 cb;
    f32 sz;
    f32 su;
    f32 sv;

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
    q2.hdr.flags = 0x806;
    q2.hdr.tag = 0x70;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    q3.hdr.flags = 0x806;
    q3.hdr.tag = 0x70;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = 0x9D9D9D9DBull;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[3], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q3.hdr, w->tex[2], 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (e = 0; e < 10; e++) {
    for (i = 0; i < 24; i++) {
        if (w->prog2[e][i] > 0 && w->prog2[e][i] < 0x4000) {
            a = j * 0x9580 + j % 5 * 0x1383;
            cr = w->ring[0].col[0];
            cg = w->ring[0].col[1];
            cb = w->ring[0].col[2];
            al = s->out[0].alpha[e][i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = al;
            math_world_to_view(&s->out[0].pos[e][i], ctl->view, &vpx.pos, &depth);
            va = vpx.pos;
            ang = (s32)((f32)a + w->ring[0].spin);
            sz = s->out[0].scale[e][i];
            su = sz * fn_800A99F4(ang - 0x2000);
            sv = sz * fn_800A99F4(ang + 0x2000);
            q.v[0].pos = va;
            q.v[1].pos = va;
            q.v[2].pos = va;
            q.v[3].pos = va;
            q.v[0].pos.x = q.v[0].pos.x + su;
            q.v[0].pos.y = q.v[0].pos.y + sv;
            q.v[1].pos.x = q.v[1].pos.x - sv;
            q.v[1].pos.y = q.v[1].pos.y + su;
            q.v[2].pos.x = q.v[2].pos.x - su;
            q.v[2].pos.y = q.v[2].pos.y - sv;
            q.v[3].pos.x = q.v[3].pos.x + sv;
            q.v[3].pos.y = q.v[3].pos.y - su;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));

            cr = w->ring[1].col[0];
            cg = w->ring[1].col[1];
            cb = w->ring[1].col[2];
            al = s->out[1].alpha[e][i];
            q2.color.r = cr;
            q2.color.g = cg;
            q2.color.b = cb;
            q2.color.a = al;
            math_world_to_view(&s->out[1].pos[e][i], ctl->view, &vpx.pos, &depth);
            vb = vpx.pos;
            ang = (s32)((f32)a + w->ring[1].spin);
            sz = s->out[1].scale[e][i];
            su = sz * fn_800A99F4(ang - 0x2000);
            sv = sz * fn_800A99F4(ang + 0x2000);
            q2.v[0].pos = vb;
            q2.v[1].pos = vb;
            q2.v[2].pos = vb;
            q2.v[3].pos = vb;
            q2.v[0].pos.x = q2.v[0].pos.x + su;
            q2.v[0].pos.y = q2.v[0].pos.y + sv;
            q2.v[1].pos.x = q2.v[1].pos.x - sv;
            q2.v[1].pos.y = q2.v[1].pos.y + su;
            q2.v[2].pos.x = q2.v[2].pos.x - su;
            q2.v[2].pos.y = q2.v[2].pos.y - sv;
            q2.v[3].pos.x = q2.v[3].pos.x + sv;
            q2.v[3].pos.y = q2.v[3].pos.y - su;
            gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));

            al = s->out[2].alpha[e][i];
            if (al != 0) {
                cr = FX_DIV(w->ring[2].col[0] * al, w->ring[2].col[3]);
                cg = FX_DIV(w->ring[2].col[1] * al, w->ring[2].col[3]);
                cb = FX_DIV(w->ring[2].col[2] * al, w->ring[2].col[3]);
                q3.color.a = al;
                q3.color.r = cr;
                q3.color.g = cg;
                q3.color.b = cb;
                math_world_to_view(&s->out[2].pos[e][i], ctl->view, &vpx.pos, &depth);
                vc = vpx.pos;
                sz = s->out[2].scale[e][i];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q3.v[0].pos = vc;
                q3.v[1].pos = vc;
                q3.v[2].pos = vc;
                q3.v[3].pos = vc;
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
        j++;
    }
    j++;
    }
}

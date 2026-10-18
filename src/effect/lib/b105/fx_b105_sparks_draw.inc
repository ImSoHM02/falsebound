/*
 * Draws b105's sparks as turned squares of tex[0] (the fx_volley_trail_draw shape): a spark is drawn while its
 * progress is strictly between 0 and 0x4000; its angle is frame x sspin + row x 0x5368 + column x 0x6856. The
 * projection goes through the vertex of a one-vertex prim that is set up and never drawn.
 */
static void fx_b105_sparks_draw(FxWaveCtl* ctl, B105Work* w, B105Scratch* s)
{
    FxQuad1C q;
    FxPrim1 p2;
    Vec pt;
    Vec vp;
    f32 depth;
    GfxOT* ot;
    s32 spin;
    s32 a;
    int i;
    int j;
    f32 sz;
    f32 su;
    f32 sv;

    spin = w->frame * w->sspin;
    ot = fn_800A1998();
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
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
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            if (w->sprog[i][j] > 0 && w->sprog[i][j] < 0x4000) {
                a = spin + (i * 0x5368 + j * 0x6856);
                pt = s->spos[i][j];
                math_world_to_view(&pt, ctl->view, &p2.pos, &depth);
                vp = p2.pos;
                sz = s->ssize[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp;
                q.v[1].pos = vp;
                q.v[2].pos = vp;
                q.v[3].pos = vp;
                q.v[0].pos.x = q.v[0].pos.x + su;
                q.v[0].pos.y = q.v[0].pos.y + sv;
                q.v[1].pos.x = q.v[1].pos.x - sv;
                q.v[1].pos.y = q.v[1].pos.y + su;
                q.v[2].pos.x = q.v[2].pos.x - su;
                q.v[2].pos.y = q.v[2].pos.y - sv;
                q.v[3].pos.x = q.v[3].pos.x + sv;
                q.v[3].pos.y = q.v[3].pos.y - su;
                q.color.r = w->scol[0];
                q.color.g = w->scol[1];
                q.color.b = w->scol[2];
                q.color.a = s->salpha[i][j];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}

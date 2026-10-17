/*
 * Draws z298's sparks as turned squares of tex[3] round their screen-space positions (no projection): each takes the
 * texture cell i % ncells of the cell table (texel position and size over the texture size), the spark colour with its
 * own alpha, and the angle i x 0x1850 + (i % 3) x 0x850 + frame x sspin. A one-vertex prim is set up and never drawn.
 */
static void fx_z298_sparks_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuad1C q;
    FxPrim1 p2;
    Vec vp;
    GfxOT* ot;
    s32 spin;
    s32 a;
    s32 k;
    int i;
    f32 sz;
    f32 su;
    f32 sv;

    ot = fn_800A1998();
    spin = w->sspin * w->frame;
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
    prim_set_tex_keep_mode(&q.hdr, w->tex[3], 0);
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
    for (i = 0; i < 128; i++) {
        if (w->sprog[i] > 0 && w->sprog[i] < 0x4000) {
            k = FX_MOD(i, w->ncells);
            a = i * 0x1850 + ((i % 3) * 0x850 + spin);
            q.v[0].uv.u = (f32)w->cu[k] / w->texw;
            q.v[0].uv.v = (f32)w->cv[k] / w->texh;
            q.v[1].uv.u = (f32)(w->cu[k] + w->cw[k]) / w->texw;
            q.v[1].uv.v = (f32)w->cv[k] / w->texh;
            q.v[2].uv.u = (f32)(w->cu[k] + w->cw[k]) / w->texw;
            q.v[2].uv.v = (f32)(w->cv[k] + w->ch[k]) / w->texh;
            q.v[3].uv.u = (f32)w->cu[k] / w->texw;
            q.v[3].uv.v = (f32)(w->cv[k] + w->ch[k]) / w->texh;
            q.color.r = w->scol[0];
            q.color.g = w->scol[1];
            q.color.b = w->scol[2];
            q.color.a = s->salpha[i];
            vp = s->spos[i];
            sz = s->ssize[i];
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
            gfx_submit(&q.hdr, ot, 0);
        }
    }
}

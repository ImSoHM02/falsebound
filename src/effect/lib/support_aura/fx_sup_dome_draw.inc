/*
 * Draws the dome of the support aura (z261, fn_41_20F4): 8 x 10 textured quads between the rows of fx_sup_dome_place,
 * each drawn twice (two bands of the texture with the dome's two colours, the second band shifted by 4 texels and
 * scrolling the other way, as in fx_sphere13_draw). The quads of the top row fade to nothing at their lower edge.
 */
static void fx_sup_dome_draw(FxSupCtl* ctl, FxSupWork* w, FxSupScratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth;
    GfxOT* ot = gfx_get_ot();
    s32 j;
    s32 blend;
    s32 i;
    s32 c;
    s16 v_base = w->v0;
    s32 scroll_u = FX_MOD(w->frame, w->tw);
    s32 scroll_v = FX_MOD(w->frame, w->th);
    s16 v_start = v_base - scroll_v;
    const s16 cell_u = w->du;
    const s16 cell_v = w->dv;
    s32 u_pos;
    s16 v_pos;
    s16 u_start;
    s32 u_end;
    s32 v_end;
    u8 band_a;
    u8 cr;
    u8 cg;
    u8 cb;

    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    blend = w->blend;
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[1], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.q.hdr, blend);
    }
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        for (c = 0; c < 10; c++) {
            pts[0] = s->dome[i][c];
            pts[1] = s->dome[i][c + 1];
            pts[2] = s->dome[i + 1][c + 1];
            pts[3] = s->dome[i + 1][c];
            math_prim_to_view(pts, ctl->full, &q.q.hdr, &depth);
            for (j = 0; j < 2; j++) {
                s16 col_u = (c * 0x40) / 10;
                cr = FX_DIV(w->cr[j] * (band_a = s->doa[j]), w->ca[j]);
                cg = FX_DIV(w->cg[j] * band_a, w->ca[j]);
                cb = FX_DIV(w->cb[j] * band_a, w->ca[j]);
                if (i + 1 == 8) {
                    q.q.v[0].color.r = cr;
                    q.q.v[0].color.g = cg;
                    q.q.v[0].color.b = cb;
                    q.q.v[0].color.a = 0;
                    q.q.v[1].color.r = cr;
                    q.q.v[1].color.g = cg;
                    q.q.v[1].color.b = cb;
                    q.q.v[1].color.a = 0;
                    q.q.v[2].color.r = cr;
                    q.q.v[2].color.g = cg;
                    q.q.v[2].color.b = cb;
                    q.q.v[2].color.a = band_a;
                    q.q.v[3].color.r = cr;
                    q.q.v[3].color.g = cg;
                    q.q.v[3].color.b = cb;
                    q.q.v[3].color.a = band_a;
                } else {
                    q.q.v[0].color.r = cr;
                    q.q.v[0].color.g = cg;
                    q.q.v[0].color.b = cb;
                    q.q.v[0].color.a = band_a;
                    q.q.v[1].color.r = cr;
                    q.q.v[1].color.g = cg;
                    q.q.v[1].color.b = cb;
                    q.q.v[1].color.a = band_a;
                    q.q.v[2].color.r = cr;
                    q.q.v[2].color.g = cg;
                    q.q.v[2].color.b = cb;
                    q.q.v[2].color.a = band_a;
                    q.q.v[3].color.r = cr;
                    q.q.v[3].color.g = cg;
                    q.q.v[3].color.b = cb;
                    q.q.v[3].color.a = band_a;
                }
                if (j == 0) {
                    v_pos = v_start;
                    u_start = w->u0 + scroll_u;
                } else {
                    v_pos = v_start + 4;
                    u_start = w->u0 - scroll_u;
                }
                q.q.v[0].uv.u = (f32)(u_pos = col_u + u_start) / (f32)w->tw;
                u_end = cell_u + u_pos;
                v_end = v_pos + cell_v;
                q.q.v[0].uv.v = (f32)v_pos / (f32)w->th;
                q.q.v[1].uv.u = (f32)u_end / (f32)w->tw;
                q.q.v[1].uv.v = (f32)v_pos / (f32)w->th;
                q.q.v[2].uv.u = (f32)u_end / (f32)w->tw;
                q.q.v[2].uv.v = (f32)v_end / (f32)w->th;
                q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
                q.q.v[3].uv.v = (f32)v_end / (f32)w->th;
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth));
            }
        }
        v_start += w->dv;
    }
}

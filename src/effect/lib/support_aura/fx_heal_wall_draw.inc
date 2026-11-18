/*
 * Draws the wall of the healing aura (z273, fn_46_1A4C): 2 rows of 16 textured quads standing on the ring of
 * fx_heal_wall_place (the row heights from the scratch), each drawn twice with the wall's two colours (two bands of the
 * texture, the second shifted by 4 texels and scrolling the other way, as in fx_sup_dome_draw). The upper row fades to
 * nothing at its top edge.
 */
static void fx_heal_wall_draw(FxSupCtl* ctl, FxHealWork* w, FxHealScratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth;
    s32 i;
    GfxOT* ot = gfx_get_ot();
    s32 j;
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

    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[1], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 2; i++) {
        for (c = 0; c < 16; c++) {
            pts[0] = s->ring[c];
            pts[1] = s->ring[c + 1];
            pts[2] = s->ring[c + 1];
            pts[3] = s->ring[c];
            pts[0].y += s->h[i];
            pts[1].y += s->h[i];
            pts[2].y += s->h[i + 1];
            pts[3].y += s->h[i + 1];
            math_prim_to_view(pts, ctl->full, &q.q.hdr, &depth);
            for (j = 0; j < 2; j++) {
                s16 col_u = (c * 0x40) / 16;
                if (i + 1 == 2) {
                    q.q.v[0].color.r = w->cr[j];
                    q.q.v[0].color.g = w->cg[j];
                    q.q.v[0].color.b = w->cb[j];
                    q.q.v[0].color.a = s->wa[j];
                    q.q.v[1].color.r = w->cr[j];
                    q.q.v[1].color.g = w->cg[j];
                    q.q.v[1].color.b = w->cb[j];
                    q.q.v[1].color.a = s->wa[j];
                    q.q.v[2].color.r = w->cr[j];
                    q.q.v[2].color.g = w->cg[j];
                    q.q.v[2].color.b = w->cb[j];
                    q.q.v[2].color.a = 0;
                    q.q.v[3].color.r = w->cr[j];
                    q.q.v[3].color.g = w->cg[j];
                    q.q.v[3].color.b = w->cb[j];
                    q.q.v[3].color.a = 0;
                } else {
                    q.q.v[0].color.r = w->cr[j];
                    q.q.v[0].color.g = w->cg[j];
                    q.q.v[0].color.b = w->cb[j];
                    q.q.v[0].color.a = s->wa[j];
                    q.q.v[1].color.r = w->cr[j];
                    q.q.v[1].color.g = w->cg[j];
                    q.q.v[1].color.b = w->cb[j];
                    q.q.v[1].color.a = s->wa[j];
                    q.q.v[2].color.r = w->cr[j];
                    q.q.v[2].color.g = w->cg[j];
                    q.q.v[2].color.b = w->cb[j];
                    q.q.v[2].color.a = s->wa[j];
                    q.q.v[3].color.r = w->cr[j];
                    q.q.v[3].color.g = w->cg[j];
                    q.q.v[3].color.b = w->cb[j];
                    q.q.v[3].color.a = s->wa[j];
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

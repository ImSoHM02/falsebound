/*
 * Draws the streak of every shot of the duet family (placed by fx_streaks_place) while its streak stage is above 0 and
 * its alpha is not 0: a glow square of size glow_w at the start point, turned by spin_s per frame, and a strip from the
 * start to the end point of width strip_w (both times grow_k from streak stage 2 on), in the colour col_s with the
 * streak's alpha, texture 0.
 */
static void fx_duet_streaks_draw(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc)
{
    GfxOT* ot;
    FxQuad1C quad;
    Vec out[4];
    FxPrim1 dead;
    Vec ends[2];
    f32 z[2];
    f32 sin_a;
    f32 strip_width;
    f32 glow_width;
    f32 cos_a;
    s32 n;
    s32 i;
    s32 angle;

    ot = gfx_get_ot();
    n = w->count;
    angle = w->spin_s * w->frame;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[0], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < n; i++) {
        if (w->on[i] < 2) {
            strip_width = w->strip_w;
            glow_width = w->glow_w;
        } else {
            strip_width = w->strip_w * w->grow_k;
            glow_width = w->glow_w * w->grow_k;
        }
        if (w->on[i] > 0 && sc->alpha_s[i] != 0) {
            math_world_to_view(&sc->streak[i].p, ctl->view, &dead.pos, &z[0]);
            ends[0] = dead.pos;
            math_world_to_view(&sc->streak[i].v, ctl->view, &dead.pos, &z[1]);
            ends[1] = dead.pos;
            quad.color.r = w->col_s[0];
            quad.color.g = w->col_s[1];
            quad.color.b = w->col_s[2];
            quad.color.a = sc->alpha_s[i];
            sin_a = glow_width * math_sin(angle - 0x2000);
            cos_a = glow_width * math_sin(angle + 0x2000);
            quad.v[0].pos = ends[0];
            quad.v[1].pos = ends[0];
            quad.v[2].pos = ends[0];
            quad.v[3].pos = ends[0];
            quad.v[0].pos.x += sin_a;
            quad.v[0].pos.y += cos_a;
            quad.v[1].pos.x -= cos_a;
            quad.v[1].pos.y += sin_a;
            quad.v[2].pos.x -= sin_a;
            quad.v[2].pos.y -= cos_a;
            quad.v[3].pos.x += cos_a;
            quad.v[3].pos.y -= sin_a;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * (z[0] - glow_width)));
            fx_strip_quad(out, ends[0], ends[1], z, strip_width, strip_width);
            quad.v[0].pos = out[0];
            quad.v[1].pos = ends[1];
            quad.v[2].pos = out[1];
            quad.v[3].pos = ends[0];
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * z[0]));
        }
    }
}

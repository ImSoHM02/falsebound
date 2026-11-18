/* Copied from fx_model8_draw_r4 (z267: twelve shells, sorted by the ribbon key). */
#include <effect/lib/fxscreen_ribbon_multi.h>

/*
 * The twelve model shells of z267 (see fx_model8_draw_r4): one pass over the outer grid with the quads' texture window
 * taken from the screen copy at 0.6 of the full scale. Every quad is sorted by 4 times the ribbon key (ribbon_k).
 * The matrices are the ones fx_model8_mtx_r9 builds.
 */
static void fx_model12_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    FxQuadT quad;
    Vec pts[4];
    Vec screen_pts[4];
    f32 depth[2];
    s32 i;
    s32 k;
    GfxOT* ot;

    ot = gfx_get_ot();
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    fx_quad_texture(&quad.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    for (i = 0; i < 12; i++) {
        if (w->prog12[i] > 0 && w->prog12[i] < 0x4000) {
            quad.q.v[0].color.r = w->mcol[0][0];
            quad.q.v[0].color.g = w->mcol[1][0];
            quad.q.v[0].color.b = w->mcol[2][0];
            quad.q.v[0].color.a = s->alpha12[i][0];
            quad.q.v[1].color.r = w->mcol[0][0];
            quad.q.v[1].color.g = w->mcol[1][0];
            quad.q.v[1].color.b = w->mcol[2][0];
            quad.q.v[1].color.a = s->alpha12[i][0];
            quad.q.v[2].color.r = w->mcol[0][1];
            quad.q.v[2].color.g = w->mcol[1][1];
            quad.q.v[2].color.b = w->mcol[2][1];
            quad.q.v[2].color.a = s->alpha12[i][1];
            quad.q.v[3].color.r = w->mcol[0][1];
            quad.q.v[3].color.g = w->mcol[1][1];
            quad.q.v[3].color.b = w->mcol[2][1];
            quad.q.v[3].color.a = s->alpha12[i][1];
            for (k = 0; k < 24; k++) {
                pts[0] = w->outer[0][k];
                pts[1] = w->outer[0][k + 1];
                pts[2] = w->outer[1][k + 1];
                pts[3] = w->outer[1][k];
                math_prim_to_view(pts, w->mtx12[i], &quad.q.hdr, depth);
                screen_pts[0] = quad.q.v[0].pos;
                screen_pts[1] = quad.q.v[1].pos;
                screen_pts[2] = quad.q.v[2].pos;
                screen_pts[3] = quad.q.v[3].pos;
                fx_quad_screen_uv(&quad.q, screen_pts, 0.6f);
                quad.q.v[0].pos = screen_pts[0];
                quad.q.v[1].pos = screen_pts[1];
                quad.q.v[2].pos = screen_pts[2];
                quad.q.v[3].pos = screen_pts[3];
                gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * w->ribbon_k));
            }
        }
    }
}

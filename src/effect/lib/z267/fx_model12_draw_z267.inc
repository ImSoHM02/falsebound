/* Copied from fx_model8_draw_r4 (z267: twelve shells, sorted by the ribbon key). */
#include <effect/lib/fxz267.h>

/*
 * The twelve model shells of z267 (see fx_model8_draw_r4): one pass over the outer grid with the quads' texture window
 * taken from the screen copy at 0.6 of the full scale; every quad is sorted by 4 times the ribbon key (ribbon_k).
 * The matrices are the ones fx_model8_mtx_r9 builds.
 */
static void fx_model12_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    FxQuadT q;
    Vec pts[4];
    Vec p[4];
    f32 depth[2];
    s32 i;
    s32 k;
    GfxOT* ot;

    ot = fn_800A1998();
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 12; i++) {
        if (w->prog12[i] > 0 && w->prog12[i] < 0x4000) {
            q.q.v[0].color.r = w->mcol[0][0];
            q.q.v[0].color.g = w->mcol[1][0];
            q.q.v[0].color.b = w->mcol[2][0];
            q.q.v[0].color.a = s->alpha12[i][0];
            q.q.v[1].color.r = w->mcol[0][0];
            q.q.v[1].color.g = w->mcol[1][0];
            q.q.v[1].color.b = w->mcol[2][0];
            q.q.v[1].color.a = s->alpha12[i][0];
            q.q.v[2].color.r = w->mcol[0][1];
            q.q.v[2].color.g = w->mcol[1][1];
            q.q.v[2].color.b = w->mcol[2][1];
            q.q.v[2].color.a = s->alpha12[i][1];
            q.q.v[3].color.r = w->mcol[0][1];
            q.q.v[3].color.g = w->mcol[1][1];
            q.q.v[3].color.b = w->mcol[2][1];
            q.q.v[3].color.a = s->alpha12[i][1];
            for (k = 0; k < 24; k++) {
                pts[0] = w->outer[0][k];
                pts[1] = w->outer[0][k + 1];
                pts[2] = w->outer[1][k + 1];
                pts[3] = w->outer[1][k];
                math_prim_to_view(pts, w->mtx12[i], &q.q.hdr, depth);
                p[0] = q.q.v[0].pos;
                p[1] = q.q.v[1].pos;
                p[2] = q.q.v[2].pos;
                p[3] = q.q.v[3].pos;
                fx_quad_screen_uv(&q.q, p, 0.6f);
                q.q.v[0].pos = p[0];
                q.q.v[1].pos = p[1];
                q.q.v[2].pos = p[2];
                q.q.v[3].pos = p[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->ribbon_k));
            }
        }
    }
}

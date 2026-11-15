#include <effect/lib/fxmb2.h>

/*
 * The shell of b009's motes burst (see fx_mb_draw): the same 16 rings of 32 segments, but the origin is kept in the
 * work area (+0x44) and projected with the controller's own view matrix, the tables sit 0x68 bytes lower, and the
 * texture always uses the additive blend.
 */


static void fx_mb_draw_r1(FxWaveCtl* ctl, FxMbR1Work* w, void* unused)
{
    f32 depth;
    GfxPrim dead;
    FxProjSlot24 tmp;
    Vec pts[4];
    FxQuadT quad;
    s32 ring;
    GfxOT* ot;
    s32 i;

    ot = gfx_get_ot();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    quad.q.hdr.flags = 0x886;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = 0x78;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    fx_quad_texture(&quad.q, w->tex[1], 2, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    math_world_to_view(&w->org, ctl->view, &tmp.pos, &depth);
    for (ring = 0; ring < 16; ring++) {
        if (ring == 0) {
            quad.q.v[0].color.r = w->shell_col[0];
            quad.q.v[0].color.g = w->shell_col[1];
            quad.q.v[0].color.b = w->shell_col[2];
            quad.q.v[0].color.a = w->ramp[ring];
            quad.q.v[1].color.r = w->shell_col[0];
            quad.q.v[1].color.g = w->shell_col[1];
            quad.q.v[1].color.b = w->shell_col[2];
            quad.q.v[1].color.a = w->ramp[ring];
            quad.q.v[2].color.r = w->shell_col[0];
            quad.q.v[2].color.g = w->shell_col[1];
            quad.q.v[2].color.b = w->shell_col[2];
            quad.q.v[2].color.a = w->ramp[ring + 1];
            quad.q.v[3].color.r = w->shell_col[0];
            quad.q.v[3].color.g = w->shell_col[1];
            quad.q.v[3].color.b = w->shell_col[2];
            quad.q.v[3].color.a = w->ramp[ring + 1];
            for (i = 0; i < 32; i += 2) {
                pts[0] = tmp.pos;
                pts[1] = tmp.pos;
                pts[2] = tmp.pos;
                pts[3] = tmp.pos;
                pts[1].x += w->tc[ring][i];
                pts[1].y += w->td[ring][i];
                pts[2].x += w->tc[ring][i + 1];
                pts[2].y += w->td[ring][i + 1];
                pts[3].x += w->tc[ring][i + 2];
                pts[3].y += w->td[ring][i + 2];
                fx_quad_screen_uv(&quad.q, pts, 1.0f);
                quad.q.v[0].pos = tmp.pos;
                quad.q.v[1].pos = tmp.pos;
                quad.q.v[2].pos = tmp.pos;
                quad.q.v[3].pos = tmp.pos;
                quad.q.v[1].pos.x += w->ta[ring][i];
                quad.q.v[1].pos.y += w->tb[ring][i];
                quad.q.v[2].pos.x += w->ta[ring][i + 1];
                quad.q.v[2].pos.y += w->tb[ring][i + 1];
                quad.q.v[3].pos.x += w->ta[ring][i + 2];
                quad.q.v[3].pos.y += w->tb[ring][i + 2];
                gfx_submit(&quad.q.hdr, ot, 0);
            }
        } else {
            quad.q.v[0].color.r = w->shell_col[0];
            quad.q.v[0].color.g = w->shell_col[1];
            quad.q.v[0].color.b = w->shell_col[2];
            quad.q.v[0].color.a = w->ramp[ring];
            quad.q.v[1].color.r = w->shell_col[0];
            quad.q.v[1].color.g = w->shell_col[1];
            quad.q.v[1].color.b = w->shell_col[2];
            quad.q.v[1].color.a = w->ramp[ring];
            quad.q.v[2].color.r = w->shell_col[0];
            quad.q.v[2].color.g = w->shell_col[1];
            quad.q.v[2].color.b = w->shell_col[2];
            quad.q.v[2].color.a = w->ramp[ring + 1];
            quad.q.v[3].color.r = w->shell_col[0];
            quad.q.v[3].color.g = w->shell_col[1];
            quad.q.v[3].color.b = w->shell_col[2];
            quad.q.v[3].color.a = w->ramp[ring + 1];
            for (i = 0; i < 32; i++) {
                pts[0] = tmp.pos;
                pts[1] = tmp.pos;
                pts[2] = tmp.pos;
                pts[3] = tmp.pos;
                pts[0].x += w->tc[ring - 1][i];
                pts[0].y += w->td[ring - 1][i];
                pts[1].x += w->tc[ring - 1][i + 1];
                pts[1].y += w->td[ring - 1][i + 1];
                pts[2].x += w->tc[ring][i + 1];
                pts[2].y += w->td[ring][i + 1];
                pts[3].x += w->tc[ring][i];
                pts[3].y += w->td[ring][i];
                fx_quad_screen_uv(&quad.q, pts, 1.0f);
                quad.q.v[0].pos = tmp.pos;
                quad.q.v[1].pos = tmp.pos;
                quad.q.v[2].pos = tmp.pos;
                quad.q.v[3].pos = tmp.pos;
                quad.q.v[0].pos.x += w->ta[ring - 1][i];
                quad.q.v[0].pos.y += w->tb[ring - 1][i];
                quad.q.v[1].pos.x += w->ta[ring - 1][i + 1];
                quad.q.v[1].pos.y += w->tb[ring - 1][i + 1];
                quad.q.v[2].pos.x += w->ta[ring][i + 1];
                quad.q.v[2].pos.y += w->tb[ring][i + 1];
                quad.q.v[3].pos.x += w->ta[ring][i];
                quad.q.v[3].pos.y += w->tb[ring][i];
                gfx_submit(&quad.q.hdr, ot, 0);
            }
        }
    }
}

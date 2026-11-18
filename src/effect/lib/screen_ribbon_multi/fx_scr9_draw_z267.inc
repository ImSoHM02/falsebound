/* Copied from fx_scr9_draw: z267's work and scratch, the two layers swapped, both quads drawn. */
#include <effect/lib/fxscreen_ribbon_multi.h>

/*
 * Draws z267's screen ribbon placed by fx_scr9_place_r2: two columns of 32 quads, each cell twice, the first layer
 * (colour A, blend layer 1) and the second (colour B, blend layer 0). The texture window of both comes from the
 * jittered copies p1 and p2 through fx_quad_screen_uv, the vertex positions are the base points p0. The depth key is 0.
 */
static void fx_scr9_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    FxQuadT quad_a;
    FxQuadT quad_b;
    Vec corners[4];
    FxPrim1 dead; /* set up and never drawn (its vertex is unused here) */
    GfxOT* ot;
    s32 j;
    s32 i;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad_a.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad_a.q.hdr.count_m1 = 3;
    quad_a.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad_a.q.hdr.tex_layers = 0;
    quad_a.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad_a.q.hdr.next = NULL;
    prim_set_mtx(&quad_a.q.hdr, 1);
    quad_b.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad_b.q.hdr.count_m1 = 3;
    quad_b.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad_b.q.hdr.tex_layers = 0;
    quad_b.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad_b.q.hdr.next = NULL;
    prim_set_mtx(&quad_b.q.hdr, 1);
    fx_quad_texture(&quad_a.q, w->tex[1], 2, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&quad_b.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&quad_a.q.hdr, 0x40000);
    prim_set_flag_bits(&quad_b.q.hdr, 0x40000);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 32; i++) {
            cr = w->col_a[0];
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = s->alpha_a;
            quad_a.q.v[0].color.r = cr;
            quad_a.q.v[0].color.g = cg;
            quad_a.q.v[0].color.b = cb;
            quad_a.q.v[0].color.a = ca;
            quad_a.q.v[1].color.r = cr;
            quad_a.q.v[1].color.g = cg;
            quad_a.q.v[1].color.b = cb;
            quad_a.q.v[1].color.a = ca;
            quad_a.q.v[2].color.r = cr;
            quad_a.q.v[2].color.g = cg;
            quad_a.q.v[2].color.b = cb;
            quad_a.q.v[2].color.a = ca;
            quad_a.q.v[3].color.r = cr;
            quad_a.q.v[3].color.g = cg;
            quad_a.q.v[3].color.b = cb;
            quad_a.q.v[3].color.a = ca;
            cr = w->col_b[0];
            cg = w->col_b[1];
            cb = w->col_b[2];
            ca = s->alpha_b;
            quad_b.q.v[0].color.r = cr;
            quad_b.q.v[0].color.g = cg;
            quad_b.q.v[0].color.b = cb;
            quad_b.q.v[0].color.a = ca;
            quad_b.q.v[1].color.r = cr;
            quad_b.q.v[1].color.g = cg;
            quad_b.q.v[1].color.b = cb;
            quad_b.q.v[1].color.a = ca;
            quad_b.q.v[2].color.r = cr;
            quad_b.q.v[2].color.g = cg;
            quad_b.q.v[2].color.b = cb;
            quad_b.q.v[2].color.a = ca;
            quad_b.q.v[3].color.r = cr;
            quad_b.q.v[3].color.g = cg;
            quad_b.q.v[3].color.b = cb;
            quad_b.q.v[3].color.a = ca;
            corners[0] = s->p1[j][i];
            corners[1] = s->p1[j + 1][i];
            corners[2] = s->p1[j + 1][i + 1];
            corners[3] = s->p1[j][i + 1];
            fx_quad_screen_uv(&quad_a.q, corners, 1.0f);
            corners[0] = s->p2[j][i];
            corners[1] = s->p2[j + 1][i];
            corners[2] = s->p2[j + 1][i + 1];
            corners[3] = s->p2[j][i + 1];
            fx_quad_screen_uv(&quad_b.q, corners, 1.0f);
            quad_a.q.v[0].pos = s->p0[j][i];
            quad_a.q.v[1].pos = s->p0[j + 1][i];
            quad_a.q.v[2].pos = s->p0[j + 1][i + 1];
            quad_a.q.v[3].pos = s->p0[j][i + 1];
            quad_b.q.v[0].pos = s->p0[j][i];
            quad_b.q.v[1].pos = s->p0[j + 1][i];
            quad_b.q.v[2].pos = s->p0[j + 1][i + 1];
            quad_b.q.v[3].pos = s->p0[j][i + 1];
            gfx_submit(&quad_a.q.hdr, ot, 0);
            gfx_submit(&quad_b.q.hdr, ot, 0);
        }
    }
    gfx_queue_tex_capture(3, ot, 0);
}

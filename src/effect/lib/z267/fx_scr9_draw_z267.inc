/* Copied from fx_scr9_draw: z267's work and scratch, the two layers swapped, both quads drawn. */
#include <effect/lib/fxz267.h>

/*
 * Draws z267's screen ribbon placed by fx_scr9_place_r2: two columns of 32 quads, each cell twice, the first layer
 * (colour A, blend layer 1) and the second (colour B, blend layer 0). The texture window of both comes from the jittered
 * copies p1 and p2 through fx_quad_screen_uv, the vertex positions are the base points p0. The depth key is 0.
 */
static void fx_scr9_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    FxQuadT qa;
    FxQuadT qb;
    Vec p[4];
    FxPrim1 dead; /* set up and never drawn (its vertex is unused here) */
    GfxOT* ot;
    s32 j;
    s32 i;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    qa.q.hdr.flags = 0x886;
    qa.q.hdr.count_m1 = 3;
    qa.q.hdr.tag = 0x78;
    qa.q.hdr.tex_layers = 0;
    qa.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    qa.q.hdr.next = NULL;
    prim_set_mtx(&qa.q.hdr, 1);
    qb.q.hdr.flags = 0x886;
    qb.q.hdr.count_m1 = 3;
    qb.q.hdr.tag = 0x78;
    qb.q.hdr.tex_layers = 0;
    qb.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    qb.q.hdr.next = NULL;
    prim_set_mtx(&qb.q.hdr, 1);
    fx_quad_texture(&qa.q, w->tex[1], 2, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&qb.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&qa.q.hdr, 0x40000);
    prim_set_flag_bits(&qb.q.hdr, 0x40000);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 32; i++) {
            cr = w->col_a[0];
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = s->alpha_a;
            qa.q.v[0].color.r = cr;
            qa.q.v[0].color.g = cg;
            qa.q.v[0].color.b = cb;
            qa.q.v[0].color.a = ca;
            qa.q.v[1].color.r = cr;
            qa.q.v[1].color.g = cg;
            qa.q.v[1].color.b = cb;
            qa.q.v[1].color.a = ca;
            qa.q.v[2].color.r = cr;
            qa.q.v[2].color.g = cg;
            qa.q.v[2].color.b = cb;
            qa.q.v[2].color.a = ca;
            qa.q.v[3].color.r = cr;
            qa.q.v[3].color.g = cg;
            qa.q.v[3].color.b = cb;
            qa.q.v[3].color.a = ca;
            cr = w->col_b[0];
            cg = w->col_b[1];
            cb = w->col_b[2];
            ca = s->alpha_b;
            qb.q.v[0].color.r = cr;
            qb.q.v[0].color.g = cg;
            qb.q.v[0].color.b = cb;
            qb.q.v[0].color.a = ca;
            qb.q.v[1].color.r = cr;
            qb.q.v[1].color.g = cg;
            qb.q.v[1].color.b = cb;
            qb.q.v[1].color.a = ca;
            qb.q.v[2].color.r = cr;
            qb.q.v[2].color.g = cg;
            qb.q.v[2].color.b = cb;
            qb.q.v[2].color.a = ca;
            qb.q.v[3].color.r = cr;
            qb.q.v[3].color.g = cg;
            qb.q.v[3].color.b = cb;
            qb.q.v[3].color.a = ca;
            p[0] = s->p1[j][i];
            p[1] = s->p1[j + 1][i];
            p[2] = s->p1[j + 1][i + 1];
            p[3] = s->p1[j][i + 1];
            fx_quad_screen_uv(&qa.q, p, 1.0f);
            p[0] = s->p2[j][i];
            p[1] = s->p2[j + 1][i];
            p[2] = s->p2[j + 1][i + 1];
            p[3] = s->p2[j][i + 1];
            fx_quad_screen_uv(&qb.q, p, 1.0f);
            qa.q.v[0].pos = s->p0[j][i];
            qa.q.v[1].pos = s->p0[j + 1][i];
            qa.q.v[2].pos = s->p0[j + 1][i + 1];
            qa.q.v[3].pos = s->p0[j][i + 1];
            qb.q.v[0].pos = s->p0[j][i];
            qb.q.v[1].pos = s->p0[j + 1][i];
            qb.q.v[2].pos = s->p0[j + 1][i + 1];
            qb.q.v[3].pos = s->p0[j][i + 1];
            gfx_submit(&qa.q.hdr, ot, 0);
            gfx_submit(&qb.q.hdr, ot, 0);
        }
    }
    gfx_queue_tex_capture(3, ot, 0);
}

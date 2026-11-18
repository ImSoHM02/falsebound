/* Copied from fx_sparks128_draw (z267: 64 sparks, projected through the matrix of the current target). */
#include <effect/lib/fxscreen_ribbon_multi.h>

/*
 * Draws z267's 64 glow sprites for the target w->cur while their progress is inside (0, 0x4000): like
 * fx_sparks128_draw, but the points (relative to the spark origins) go through the controller matrix kept for that
 * target (tmtx), so every target gets the same swarm.
 */
static void fx_sparks64_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    GfxOT* ot;
    FxQuad1C quad;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec cen_view;
    f32 zr;
    s32 cur;
    s32 i;
    s32 base;
    s32 angle;
    f32 sin_a;
    f32 cos_a;
    f32 sprite_r;

    ot = gfx_get_ot();
    cur = w->cur;
    base = w->spin * w->frame;
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[3], 0);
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
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 64; i++) {
        if (w->prog64[i] > 0 && w->prog64[i] < 0x4000) {
            angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col64[0];
            cg = w->col64[1];
            cb = w->col64[2];
            ca = s->alpha64[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&s->pts64[i], w->tmtx[cur], &dead.pos, &zr);
            sprite_r = s->size64[i];
            cen_view = dead.pos;
            sin_a = sprite_r * math_sin(angle - 0x2000);
            cos_a = sprite_r * math_sin(angle + 0x2000);
            quad.v[0].pos = cen_view;
            quad.v[1].pos = cen_view;
            quad.v[2].pos = cen_view;
            quad.v[3].pos = cen_view;
            quad.v[0].pos.x += sin_a;
            quad.v[0].pos.y += cos_a;
            quad.v[1].pos.x -= cos_a;
            quad.v[1].pos.y += sin_a;
            quad.v[2].pos.x -= sin_a;
            quad.v[2].pos.y -= cos_a;
            quad.v[3].pos.x += cos_a;
            quad.v[3].pos.y -= sin_a;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * (zr - s->size64[i])));
        }
    }
}

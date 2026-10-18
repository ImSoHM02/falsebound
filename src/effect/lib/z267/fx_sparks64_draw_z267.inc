/* Copied from fx_sparks128_draw (z267: 64 sparks, projected through the matrix of the current target). */
#include <effect/lib/fxz267.h>

/*
 * Draws z267's 64 glow sprites for the target w->cur while their progress is inside (0, 0x4000): like
 * fx_sparks128_draw, but the points (relative to the spark origins) go through the controller matrix kept for that
 * target (tmtx), so every target gets the same swarm.
 */
static void fx_sparks64_draw_z267(void* unused, FxZ267Work* w, FxZ267Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec c;
    f32 zr;
    s32 i;
    s32 base;
    s32 cur;
    s32 t;
    f32 sn;
    f32 cs;
    f32 sz;

    ot = fn_800A1998();
    cur = w->cur;
    base = w->n2d94 * w->frame;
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
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 64; i++) {
        if (w->prog64[i] > 0 && w->prog64[i] < 0x4000) {
            t = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->c2da8[0];
            cg = w->c2da8[1];
            cb = w->c2da8[2];
            ca = s->alpha64[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts64[i], w->tmtx[cur], &dead.pos, &zr);
            sz = s->size64[i];
            c = dead.pos;
            sn = sz * fn_800A99F4(t - 0x2000);
            cs = sz * fn_800A99F4(t + 0x2000);
            q.v[0].pos = c;
            q.v[1].pos = c;
            q.v[2].pos = c;
            q.v[3].pos = c;
            q.v[0].pos.x += sn;
            q.v[0].pos.y += cs;
            q.v[1].pos.x -= cs;
            q.v[1].pos.y += sn;
            q.v[2].pos.x -= sn;
            q.v[2].pos.y -= cs;
            q.v[3].pos.x += cs;
            q.v[3].pos.y -= sn;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (zr - s->size64[i])));
        }
    }
}

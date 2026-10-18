/*
 * Moves and draws a pool of twirling motes (FxMote, 0x34 bytes): the sprite
 * drifts along vel scaled by (1 + cos(age phase)) / 2 like fx_sprites_step,
 * ends when it falls below the ground (y < 0), and is drawn as a square of
 * side 4 * size turned by `spin` degrees per frame of age. Texture, atlas
 * cell, blend, fade and corner rotation are as in fx_debris_step (flag 0x02
 * here selects texture mode 2 and also dims odd frames).
 */
#include "effect/lib/atlas_tbl.inc"
static const GfxUV fx_mote_uv2[4] = { { 0.0f, 0.0f }, { 2.0f, 0.0f }, { 2.0f, 2.0f }, { 0.0f, 2.0f } };
static const GfxUV fx_mote_uv1[4] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };

static s32 fx_motes_step(FxMote* m, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx view;
    Mtx cam;
    Mtx mv;
    Vec c[4];
    f32 depth;
    s32 i;
    s32 tick;
    s32 age;
    f32 w;
    f32 phase;
    f32 ang;
    f32 side;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            m++;
        }
        if (m->life == 0) {
            tick = 0;
        } else if (m->delay != 0) {
            m->delay--;
            tick = 0;
        } else {
            m->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        w = 0.5f * (1.0f + (f32)cos(3.1415927f * (180.0f / m->life_max * (m->life_max - m->life)) / 180.0f));
        m->pos.x = m->pos.x + m->vel.x * w;
        m->pos.y = m->pos.y + m->vel.y * w;
        m->pos.z = m->pos.z + m->vel.z * w;
        if (m->pos.y < 0.0f) {
            m->life = 0;
            m->pos.y = 0.0f;
        }
        m->size = m->size + m->dsize;
        cam_get_billboard_mtx(cam);
        math_mtx_translate_apply(cam, &m->pos);
        PSMTXConcat(view, cam, mv);
        q.hdr.flags = 0x806;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x70;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        if (m->variant != 0) {
            FxAtlas atlas = fx_atlas_tbl;
            GfxUV t[4];

            prim_set_tex(&q.hdr, m->tex, 0, 0, 0, 1, 1);
            t[0].u = atlas.c[m->variant][0];
            t[0].v = atlas.c[m->variant][2];
            t[1].u = atlas.c[m->variant][1];
            t[1].v = atlas.c[m->variant][2];
            t[2].u = atlas.c[m->variant][1];
            t[2].v = atlas.c[m->variant][3];
            t[3].u = atlas.c[m->variant][0];
            t[3].v = atlas.c[m->variant][3];
            q.v[0].uv = t[0];
            q.v[1].uv = t[1];
            q.v[2].uv = t[2];
            q.v[3].uv = t[3];
        } else if (m->flags & 2) {
            prim_set_tex(&q.hdr, m->tex, 0, 2, 2, 1, 1);
            q.v[0].uv = fx_mote_uv2[0];
            q.v[1].uv = fx_mote_uv2[1];
            q.v[2].uv = fx_mote_uv2[2];
            q.v[3].uv = fx_mote_uv2[3];
        } else {
            prim_set_tex(&q.hdr, m->tex, 0, 0, 0, 1, 1);
            q.v[0].uv = fx_mote_uv1[0];
            q.v[1].uv = fx_mote_uv1[1];
            q.v[2].uv = fx_mote_uv1[2];
            q.v[3].uv = fx_mote_uv1[3];
        }
        prim_set_blend_mode(&q.hdr, m->blend);
        prim_set_mtx(&q.hdr, 1);
        q.hdr.flags |= 0x40000;
        q.color = m->color;
        age = m->life_max - m->life;
        if (!(m->flags & 0x40) && m->life < 16) {
            q.color.a = (m->color.a >> 4) * m->life;
        }
        if ((m->flags & 2) && (m->life & 1)) {
            q.color.a = m->color.a >> 1;
        }
        phase = (f32)age * m->spin;
        ang = 3.1415927f * phase / 180.0f;
        side = 2.0f * m->size;
        c[0].x = side * (f32)cos(ang);
        c[0].y = side * (f32)sin(ang);
        ang = 3.1415927f * (90.0f + phase) / 180.0f;
        c[1].x = side * (f32)cos(ang);
        c[1].y = side * (f32)sin(ang);
        ang = 3.1415927f * (180.0f + phase) / 180.0f;
        c[2].x = side * (f32)cos(ang);
        c[2].y = side * (f32)sin(ang);
        ang = 3.1415927f * (270.0f + phase) / 180.0f;
        c[3].x = side * (f32)cos(ang);
        c[3].y = side * (f32)sin(ang);
        c[0].z = 0.0f;
        c[1].z = 0.0f;
        c[2].z = 0.0f;
        c[3].z = 0.0f;
        if (math_prim_to_view(c, mv, &q.hdr, &depth) == 0) {
            continue;
        }
        switch ((m->flags >> 4) & 3) {
        case 1: {
            Vec t = q.v[3].pos;
            q.v[3].pos = q.v[2].pos;
            q.v[2].pos = q.v[1].pos;
            q.v[1].pos = q.v[0].pos;
            q.v[0].pos = t;
            break;
        }
        case 2: {
            Vec t0 = q.v[0].pos;
            Vec t1 = q.v[1].pos;
            q.v[0].pos = q.v[2].pos;
            q.v[2].pos = t0;
            q.v[1].pos = q.v[3].pos;
            q.v[3].pos = t1;
            break;
        }
        case 3: {
            Vec t = q.v[0].pos;
            q.v[0].pos = q.v[1].pos;
            q.v[1].pos = q.v[2].pos;
            q.v[2].pos = q.v[3].pos;
            q.v[3].pos = t;
            break;
        }
        }
        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
    }
    return 1;
}

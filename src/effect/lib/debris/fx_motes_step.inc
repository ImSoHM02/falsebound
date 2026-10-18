/*
 * Moves and draws a pool of twirling motes (FxMote, 0x34 bytes): the sprite
 * drifts along vel scaled by (1 + cos(age phase)) / 2 like fx_sprites_step,
 * ends when it falls below the ground (y < 0), and is drawn as a square of
 * side 4 * size turned by `spin` degrees per frame of age. Texture, atlas
 * cell, blend, fade and corner rotation are as in fx_debris_step (flag 0x01
 * here selects texture mode 2, flag 0x02 dims odd frames).
 */
#include "effect/lib/atlas_tbl.inc"

static s32 fx_motes_step(FxMote* m, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx mv;
    Mtx view;
    Mtx cam;
    Vec c[4];
    Vec t;
    f32 depth[4];
    Vec t3;
    Vec t1;
    Vec t0;
    s32 i;
    s32 tick;
    s32 age;
    f32 w;
    f32 phase;
    f32 k;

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
        k = cos(3.1415927f * (180.0f / m->life_max * (m->life_max - m->life)) / 180.0f);
        w = 0.5f * (1.0f + k);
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
            prim_set_tex(&q.hdr, m->tex, 0, 0, 0, 1, 1);
            fx_cell_uv1c(&q, m->variant);
        } else if (m->flags & 1) {
            static const GfxUV a0 = { 0.0f, 0.0f };
            static const GfxUV a1 = { 2.0f, 0.0f };
            static const GfxUV a2 = { 2.0f, 2.0f };
            static const GfxUV a3 = { 0.0f, 2.0f };

            prim_set_tex(&q.hdr, m->tex, 0, 2, 2, 1, 1);
            q.v[0].uv = a0;
            q.v[1].uv = a1;
            q.v[2].uv = a2;
            q.v[3].uv = a3;
        } else {
            static const GfxUV b0 = { 0.0f, 0.0f };
            static const GfxUV b1 = { 1.0f, 0.0f };
            static const GfxUV b2 = { 1.0f, 1.0f };
            static const GfxUV b3 = { 0.0f, 1.0f };

            prim_set_tex(&q.hdr, m->tex, 0, 0, 0, 1, 1);
            q.v[0].uv = b0;
            q.v[1].uv = b1;
            q.v[2].uv = b2;
            q.v[3].uv = b3;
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
        c[0].x = 2.0f * m->size * (f32)cos(3.1415927f * phase / 180.0f);
        c[0].y = 2.0f * m->size * (f32)sin(3.1415927f * phase / 180.0f);
        c[1].x = 2.0f * m->size * (f32)cos(3.1415927f * (90.0f + phase) / 180.0f);
        c[1].y = 2.0f * m->size * (f32)sin(3.1415927f * (90.0f + phase) / 180.0f);
        c[2].x = 2.0f * m->size * (f32)cos(3.1415927f * (180.0f + phase) / 180.0f);
        c[2].y = 2.0f * m->size * (f32)sin(3.1415927f * (180.0f + phase) / 180.0f);
        c[3].x = 2.0f * m->size * (f32)cos(3.1415927f * (270.0f + phase) / 180.0f);
        c[3].y = 2.0f * m->size * (f32)sin(3.1415927f * (270.0f + phase) / 180.0f);
        c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;
        if (math_prim_to_view(c, mv, &q.hdr, depth) == 0) {
            continue;
        }
        switch ((m->flags >> 4) & 3) {
        case 1:
            t = q.v[3].pos;
            q.v[3].pos = q.v[2].pos;
            q.v[2].pos = q.v[1].pos;
            q.v[1].pos = q.v[0].pos;
            q.v[0].pos = t;
            break;
        case 2:
            t0 = q.v[0].pos;
            q.v[0].pos = q.v[2].pos;
            q.v[2].pos = t0;
            t1 = q.v[1].pos;
            q.v[1].pos = q.v[3].pos;
            q.v[3].pos = t1;
            break;
        case 3:
            t3 = q.v[0].pos;
            q.v[0].pos = q.v[1].pos;
            q.v[1].pos = q.v[2].pos;
            q.v[2].pos = q.v[3].pos;
            q.v[3].pos = t3;
            break;
        }
        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
    }
    return 1;
}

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
    FxQuad1C quad;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec corners[4];
    Vec t;
    f32 depth[4];
    Vec t3;
    Vec t1;
    Vec t0;
    s32 i;
    s32 tick;
    s32 age;
    f32 ease;
    f32 phase;
    f32 wave_cos;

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
        wave_cos = cos(3.1415927f * (180.0f / m->life_max * (m->life_max - m->life)) / 180.0f);
        ease = 0.5f * (1.0f + wave_cos);
        m->pos.x = m->pos.x + m->vel.x * ease;
        m->pos.y = m->pos.y + m->vel.y * ease;
        m->pos.z = m->pos.z + m->vel.z * ease;
        if (m->pos.y < 0.0f) {
            m->life = 0;
            m->pos.y = 0.0f;
        }
        m->size = m->size + m->dsize;
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &m->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        quad.hdr.count_m1 = 3;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        if (m->variant != 0) {
            prim_set_tex(&quad.hdr, m->tex, 0, 0, 0, 1, 1);
            fx_cell_uv1c(&quad, m->variant);
        } else if (m->flags & 1) {
            static const GfxUV a0 = { 0.0f, 0.0f };
            static const GfxUV a1 = { 2.0f, 0.0f };
            static const GfxUV a2 = { 2.0f, 2.0f };
            static const GfxUV a3 = { 0.0f, 2.0f };

            prim_set_tex(&quad.hdr, m->tex, 0, 2, 2, 1, 1);
            quad.v[0].uv = a0;
            quad.v[1].uv = a1;
            quad.v[2].uv = a2;
            quad.v[3].uv = a3;
        } else {
            static const GfxUV b0 = { 0.0f, 0.0f };
            static const GfxUV b1 = { 1.0f, 0.0f };
            static const GfxUV b2 = { 1.0f, 1.0f };
            static const GfxUV b3 = { 0.0f, 1.0f };

            prim_set_tex(&quad.hdr, m->tex, 0, 0, 0, 1, 1);
            quad.v[0].uv = b0;
            quad.v[1].uv = b1;
            quad.v[2].uv = b2;
            quad.v[3].uv = b3;
        }
        prim_set_blend_mode(&quad.hdr, m->blend);
        prim_set_mtx(&quad.hdr, 1);
        quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        quad.color = m->color;
        age = m->life_max - m->life;
        if (!(m->flags & 0x40) && m->life < 16) {
            quad.color.a = (m->color.a >> 4) * m->life;
        }
        if ((m->flags & 2) && (m->life & 1)) {
            quad.color.a = m->color.a >> 1;
        }
        phase = (f32)age * m->spin;
        corners[0].x = 2.0f * m->size * (f32)cos(3.1415927f * phase / 180.0f);
        corners[0].y = 2.0f * m->size * (f32)sin(3.1415927f * phase / 180.0f);
        corners[1].x = 2.0f * m->size * (f32)cos(3.1415927f * (90.0f + phase) / 180.0f);
        corners[1].y = 2.0f * m->size * (f32)sin(3.1415927f * (90.0f + phase) / 180.0f);
        corners[2].x = 2.0f * m->size * (f32)cos(3.1415927f * (180.0f + phase) / 180.0f);
        corners[2].y = 2.0f * m->size * (f32)sin(3.1415927f * (180.0f + phase) / 180.0f);
        corners[3].x = 2.0f * m->size * (f32)cos(3.1415927f * (270.0f + phase) / 180.0f);
        corners[3].y = 2.0f * m->size * (f32)sin(3.1415927f * (270.0f + phase) / 180.0f);
        corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0.0f;
        if (math_prim_to_view(corners, model_view, &quad.hdr, depth) == 0) {
            continue;
        }
        switch ((m->flags >> 4) & 3) {
        case 1:
            t = quad.v[3].pos;
            quad.v[3].pos = quad.v[2].pos;
            quad.v[2].pos = quad.v[1].pos;
            quad.v[1].pos = quad.v[0].pos;
            quad.v[0].pos = t;
            break;
        case 2:
            t0 = quad.v[0].pos;
            quad.v[0].pos = quad.v[2].pos;
            quad.v[2].pos = t0;
            t1 = quad.v[1].pos;
            quad.v[1].pos = quad.v[3].pos;
            quad.v[3].pos = t1;
            break;
        case 3:
            t3 = quad.v[0].pos;
            quad.v[0].pos = quad.v[1].pos;
            quad.v[1].pos = quad.v[2].pos;
            quad.v[2].pos = quad.v[3].pos;
            quad.v[3].pos = t3;
            break;
        }
        gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
    }
    return 1;
}

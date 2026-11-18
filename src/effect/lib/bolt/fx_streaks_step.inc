/*
 * Moves and draws a pool of streaks (FxStreak, 0x3C bytes): the entry's position moves by `vel` every frame. Each
 * of its `nseg` steps from the table (6 bytes: three pairs of bytes whose differences, scaled by `scale / 255`,
 * give the offset per frame of age) is placed at pos + offset * age, and a camera-facing cross of half width
 * `half` there is joined to the previous one by a quad. The alpha ramps in and out over the first 16 frames
 * unless flag 0x40 is set.
 */
static s32 fx_streaks_step(FxStreak* st, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    static const GfxUV uw2 = { 1.0f, 0.5f };
    static const GfxUV uw3 = { 0.0f, 0.5f };
    FxQuadT qa;
    FxQuad78 qb;
    Mtx model_view;
    Mtx view;
    Mtx m;
    Vec corner[4];
    f32 depth2[4];
    f32 depth;
    s32 i;
    s32 tick;
    s32 age;
    u8 idx;
    s32 k;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 scale;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            st++;
        }
        if (st->life == 0) {
            tick = 0;
        } else if (st->delay != 0) {
            st->delay--;
            tick = 0;
        } else {
            st->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        idx = st->seed;
        if (st->life < st->grow_end) {
            age = st->life_max - st->grow_end;
        } else {
            age = st->life_max - st->life;
        }
        st->pos.x = st->pos.x + st->vel.x;
        st->pos.y = st->pos.y + st->vel.y;
        st->pos.z = st->pos.z + st->vel.z;
        qb.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        qa.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        qb.hdr.count_m1 = 3;
        qb.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        qb.hdr.tex_layers = 0;
        qb.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        qa.q.hdr.count_m1 = 3;
        qb.hdr.next = NULL;
        qa.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        qa.q.hdr.tex_layers = 0;
        qa.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        qa.q.hdr.next = NULL;
        prim_set_blend_mode(&qa.q.hdr, st->blend);
        prim_set_mtx(&qa.q.hdr, 1);
        prim_set_mtx(&qb.hdr, 1);
        qa.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        qb.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        qa.q.v[0].color = st->c0;
        qa.q.v[1].color = st->c0;
        qa.q.v[2].color = st->c1;
        qa.q.v[3].color = st->c1;
        if (st->life < 0x10 && !(st->flags & 0x40)) {
            qa.q.v[0].color.a = qa.q.v[1].color.a = (st->c0.a >> 4) * st->life;
            qa.q.v[2].color.a = qa.q.v[3].color.a = (st->c1.a >> 4) * st->life;
        } else {
            qa.q.v[0].color.a = qa.q.v[1].color.a = st->c0.a;
            qa.q.v[2].color.a = qa.q.v[3].color.a = st->c1.a;
        }
        prim_set_tex(&qa.q.hdr, st->tex, 0, 0, 0, 1, 1);
        qa.q.v[0].uv = uv0;
        qa.q.v[1].uv = uv1;
        if (st->flags & 1) {
            qa.q.v[2].uv = uv2;
            qa.q.v[3].uv = uv3;
        } else {
            qa.q.v[2].uv = uw2;
            qa.q.v[3].uv = uw3;
        }
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &st->pos);
        PSMTXConcat(view, m, model_view);
        corner[0].x = corner[0].y = corner[0].z = 0.0f;
        if (math_world_to_view(&corner[0], model_view, &qa.q.v[2].pos, &depth) != 0) {
            qa.q.v[3].pos = qa.q.v[2].pos;
            for (k = 0; k < st->nseg; k++) {
                scale = st->scale;
                dx = scale * (f32)(st->table[idx] - st->table[idx + 1]) / 255.0f;
                dy = scale * (f32)(st->table[idx + 2] - st->table[idx + 3]) / 255.0f;
                dz = scale * (f32)(st->table[idx + 4] - st->table[idx + 5]) / 255.0f;
                idx += 6;
                corner[0].x = st->pos.x + dx * (f32)age;
                corner[0].y = st->pos.y + dy * (f32)age;
                corner[0].z = st->pos.z + dz * (f32)age;
                cam_get_billboard_mtx(m);
                math_mtx_translate_apply(m, &corner[0]);
                PSMTXConcat(view, m, model_view);
                corner[1].x = corner[2].x = st->half;
                corner[0].x = corner[3].x = -st->half;
                corner[0].y = corner[1].y = st->half;
                corner[2].y = corner[3].y = -st->half;
                corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
                if (math_prim_to_view(corner, model_view, &qb.hdr, depth2) != 0) {
                    qa.q.v[0].pos = qb.v[0].pos;
                    qa.q.v[1].pos = qb.v[2].pos;
                    gfx_submit(&qa.q.hdr, ot, (u32)(4.0f * depth));
                    qa.q.v[0].pos = qb.v[1].pos;
                    qa.q.v[1].pos = qb.v[3].pos;
                    gfx_submit(&qa.q.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
    return 1;
}

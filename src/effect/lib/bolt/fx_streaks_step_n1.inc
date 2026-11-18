/*
 * Draws a pool of six-ray streaks (FxStreak2, 0x38 bytes; z180): from the entry's position six rays leave along
 * +-x, +-y, +-z (turned by `rot`), each `speed` per frame of age (the age is life_max - life plus `bias`). At the end
 * of a ray a small cross of half width `half` is projected and joined to the projected position of the entry by a
 * quad, using the two cross corners that lie further apart in x (or in y). The near colour fades in all four
 * channels over the last 16 frames unless flag 0x40 is set.
 */
static s32 fx_streaks_step_n1(FxStreak2* st, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    FxQuadT qa;
    FxQuad78 qb;
    Mtx model_view;
    Mtx view;
    Mtx m;
    Vec corner[4];
    Mtx turn_mtx;
    f32 depth2[4];
    Vec dir_step;
    f32 depth;
    s32 i;
    s32 tick;
    s32 age;
    s32 k;
    u8 life;
    u8 lmax;
    f32 v_max;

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
        life = st->life;
        lmax = st->life_max;
        age = lmax - life;
        qb.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        qa.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        qb.hdr.count_m1 = 3;
        qa.q.hdr.count_m1 = 3;
        qb.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        qb.hdr.tex_layers = 0;
        qb.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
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
            qa.q.v[0].color.r = qa.q.v[1].color.r = (st->c0.r >> 4) * st->life;
            qa.q.v[0].color.g = qa.q.v[1].color.g = (st->c0.g >> 4) * st->life;
            qa.q.v[0].color.b = qa.q.v[1].color.b = (st->c0.b >> 4) * st->life;
            qa.q.v[0].color.a = qa.q.v[1].color.a = (st->c0.a >> 4) * st->life;
        }
        prim_set_tex(&qa.q.hdr, st->tex, 0, 0, 1, 1, 1);
        qa.q.v[0].uv = uv0;
        qa.q.v[1].uv = uv1;
        {
            GfxUV uv2 = { 1.0f, 0.0f };

            v_max = st->vmax;
            uv2.v = v_max;
            qa.q.v[2].uv = uv2;
            {
                GfxUV uv3 = { 0.0f, 0.0f };

                uv3.v = v_max;
                qa.q.v[3].uv = uv3;
            }
        }
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &st->pos);
        PSMTXConcat(view, m, model_view);
        corner[0].x = corner[0].y = corner[0].z = 0.0f;
        if (math_world_to_view(&corner[0], model_view, &qa.q.v[2].pos, &depth) != 0) {
            qa.q.v[3].pos = qa.q.v[2].pos;
            for (k = 0; k < 6; k++) {
                dir_step.x = dir_step.y = dir_step.z = 0.0f;
                switch (k) {
                case 0:
                    dir_step.x = st->speed;
                    break;
                case 1:
                    dir_step.x = -st->speed;
                    break;
                case 2:
                    dir_step.y = st->speed;
                    break;
                case 3:
                    dir_step.y = -st->speed;
                    break;
                case 4:
                    dir_step.z = st->speed;
                    break;
                case 5:
                    dir_step.z = -st->speed;
                    break;
                }
                math_mtx_euler(turn_mtx, &st->rot);
                PSMTXMultVec(turn_mtx, &dir_step, &dir_step);
                corner[0].x = st->pos.x + dir_step.x * (f32)(age + st->bias);
                corner[0].y = st->pos.y + dir_step.y * (f32)(age + st->bias);
                corner[0].z = st->pos.z + dir_step.z * (f32)(age + st->bias);
                cam_get_billboard_mtx(m);
                math_mtx_translate_apply(m, &corner[0]);
                PSMTXConcat(view, m, model_view);
                corner[0].x = -st->half;
                corner[0].y = 0.0f;
                corner[1].x = 0.0f;
                corner[1].y = st->half;
                corner[2].x = st->half;
                corner[2].y = 0.0f;
                corner[3].x = 0.0f;
                corner[3].y = -st->half;
                corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
                if (math_prim_to_view(corner, model_view, &qb.hdr, depth2) != 0) {
                    if ((f32)__fabs(qb.v[0].pos.x - qa.q.v[2].pos.x) > (f32)__fabs(qb.v[0].pos.y - qa.q.v[2].pos.y)) {
                        qa.q.v[0].pos = qb.v[1].pos;
                        qa.q.v[1].pos = qb.v[3].pos;
                    } else {
                        qa.q.v[0].pos = qb.v[0].pos;
                        qa.q.v[1].pos = qb.v[2].pos;
                    }
                    gfx_submit(&qa.q.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
    return 1;
}

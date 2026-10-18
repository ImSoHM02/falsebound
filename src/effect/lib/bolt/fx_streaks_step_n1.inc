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
    Mtx mm;
    Mtx view;
    Mtx m;
    Mtx rm;
    Vec c[4];
    Vec d;
    f32 depth2;
    f32 depth;
    s32 i;
    s32 k;
    s32 tick;
    s32 age;
    u8 life;
    u8 lmax;
    f32 vm;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        GfxUV t2 = { 1.0f, 0.0f };
        GfxUV t3 = { 0.0f, 0.0f };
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
        qb.hdr.flags = 0x886;
        qa.q.hdr.flags = 0x886;
        qb.hdr.count_m1 = 3;
        qa.q.hdr.count_m1 = 3;
        qb.hdr.tag = 0x78;
        qb.hdr.tex_layers = 0;
        qb.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        qb.hdr.next = NULL;
        qa.q.hdr.tag = 0x78;
        qa.q.hdr.tex_layers = 0;
        qa.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        qa.q.hdr.next = NULL;
        prim_set_blend_mode(&qa.q.hdr, st->blend);
        prim_set_mtx(&qa.q.hdr, 1);
        prim_set_mtx(&qb.hdr, 1);
        qa.q.hdr.flags |= 0x40000;
        qb.hdr.flags |= 0x40000;
        qa.q.v[0].color = st->c0;
        qa.q.v[1].color = st->c0;
        qa.q.v[2].color = st->c1;
        qa.q.v[3].color = st->c1;
        if (st->life < 0x10 && !(st->flags & 0x40)) {
            qa.q.v[1].color.r = qa.q.v[0].color.r = (st->c0.r >> 4) * st->life;
            qa.q.v[1].color.g = qa.q.v[0].color.g = (st->c0.g >> 4) * st->life;
            qa.q.v[1].color.b = qa.q.v[0].color.b = (st->c0.b >> 4) * st->life;
            qa.q.v[1].color.a = qa.q.v[0].color.a = (st->c0.a >> 4) * st->life;
        }
        prim_set_tex(&qa.q.hdr, st->tex, 0, 0, 1, 1, 1);
        vm = st->vmax;
        t2.v = vm;
        t3.v = vm;
        qa.q.v[0].uv = uv0;
        qa.q.v[1].uv = uv1;
        qa.q.v[2].uv = t2;
        qa.q.v[3].uv = t3;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &st->pos);
        PSMTXConcat(view, m, mm);
        c[0].x = 0.0f;
        c[0].y = 0.0f;
        c[0].z = 0.0f;
        if (math_world_to_view(&c[0], mm, &qa.q.v[2].pos, &depth) != 0) {
            qa.q.v[3].pos = qa.q.v[2].pos;
            for (k = 0; k < 6; k++) {
                d.x = 0.0f;
                d.y = 0.0f;
                d.z = 0.0f;
                switch (k) {
                case 0:
                    d.x = st->speed;
                    break;
                case 1:
                    d.x = -st->speed;
                    break;
                case 2:
                    d.y = st->speed;
                    break;
                case 3:
                    d.y = -st->speed;
                    break;
                case 4:
                    d.z = st->speed;
                    break;
                case 5:
                    d.z = -st->speed;
                    break;
                }
                math_mtx_euler(rm, &st->rot);
                PSMTXMultVec(rm, &d, &d);
                age = (lmax - life) + st->bias;
                c[0].x = st->pos.x + d.x * (f32)age;
                c[0].y = st->pos.y + d.y * (f32)age;
                c[0].z = st->pos.z + d.z * (f32)age;
                cam_get_billboard_mtx(m);
                math_mtx_translate_apply(m, &c[0]);
                PSMTXConcat(view, m, mm);
                c[0].x = -st->half;
                c[0].y = 0.0f;
                c[0].z = 0.0f;
                c[1].x = 0.0f;
                c[1].y = st->half;
                c[1].z = 0.0f;
                c[2].x = st->half;
                c[2].y = 0.0f;
                c[2].z = 0.0f;
                c[3].x = 0.0f;
                c[3].y = -st->half;
                c[3].z = 0.0f;
                if (math_prim_to_view(c, mm, &qb.hdr, &depth2) != 0) {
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

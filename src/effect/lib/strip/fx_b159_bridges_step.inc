/*
 * Moves and draws a pool of bridges (FxB159Bridge, 0x2C bytes): a square of half size `size` facing the camera is
 * projected at each end (a and b); the bridge is drawn as four quads from the middle of the first square to the
 * middle of the second, each to one edge middle of the two squares (colour_a at the middles, colour_b at the edges).
 * The colours fade in over the first 8 frames and out over the last 8 unless flag 0x40 is set; flag 0x80 sorts at
 * priority 1. The original tests `(flags | 1) != 0` for the screen-copy flag, so it is always set.
 */
static s32 fx_b159_bridges_step(FxB159Bridge* e, GfxOT* ot, s32 count)
{
    FxQuadPos qb;
    FxQuadPos qa;
    FxQuadCP q;
    Mtx mm;
    Mtx view;
    Mtx m;
    Vec c[4];
    Vec pq[2];
    f32 depth[4];
    s32 i;
    s32 k;
    s32 tick;
    s32 age;
    f32 s;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            e++;
        }
        if (e->life == 0) {
            tick = 0;
        } else if (e->delay != 0) {
            e->delay--;
            tick = 0;
        } else {
            e->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        q.hdr.flags = 0x86;
        q.hdr.tag = 0x58;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9B9B9B9Bull;
        q.hdr.next = NULL;
        qa.hdr.flags = 6;
        qa.hdr.tag = 0x48;
        qa.hdr.count_m1 = 3;
        qa.hdr.tex_layers = 0;
        qa.hdr.vtx_prog = 0x9999Bull;
        qa.hdr.next = NULL;
        qb.hdr.flags = 6;
        qb.hdr.tag = 0x48;
        qb.hdr.count_m1 = 3;
        qb.hdr.tex_layers = 0;
        qb.hdr.vtx_prog = 0x9999Bull;
        qb.hdr.next = NULL;
        prim_set_mtx(&q.hdr, 1);
        prim_set_mtx(&qa.hdr, 1);
        prim_set_mtx(&qb.hdr, 1);
        if ((e->flags | 1) != 0) {
            q.hdr.flags |= 0x40000;
            qa.hdr.flags |= 0x40000;
            qb.hdr.flags |= 0x40000;
        }
        prim_set_blend_mode(&q.hdr, 1);
        q.v[1].color = e->color_a;
        q.v[0].color = e->color_a;
        q.v[3].color = e->color_b;
        q.v[2].color = e->color_b;
        s = e->size;
        c[0].x = -s;
        c[0].y = -s;
        c[0].z = 0.0f;
        c[1].x = s;
        c[1].y = -s;
        c[1].z = 0.0f;
        c[2].x = s;
        c[2].y = s;
        c[2].z = 0.0f;
        c[3].x = -s;
        c[3].y = s;
        c[3].z = 0.0f;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->a);
        PSMTXConcat(view, m, mm);
        math_prim_to_view(c, mm, &qa.hdr, depth);
        pq[0].x = qa.pos[0].x + 0.5f * (qa.pos[1].x - qa.pos[0].x);
        pq[0].y = qa.pos[2].y + 0.5f * (qa.pos[1].y - qa.pos[2].y);
        pq[0].z = qa.pos[0].z;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->b);
        PSMTXConcat(view, m, mm);
        math_prim_to_view(c, mm, &qb.hdr, depth);
        pq[1].x = qb.pos[0].x + 0.5f * (qb.pos[1].x - qb.pos[0].x);
        pq[1].y = qb.pos[2].y + 0.5f * (qb.pos[1].y - qb.pos[2].y);
        pq[1].z = qb.pos[0].z;
        q.v[0].pos = pq[0];
        q.v[1].pos = pq[1];
        for (k = 0; k < 4; k++) {
            switch (k) {
            case 0:
                q.v[2].pos.x = qb.pos[0].x;
                q.v[2].pos.y = pq[1].y;
                q.v[2].pos.z = qb.pos[0].z;
                q.v[3].pos.x = qa.pos[0].x;
                q.v[3].pos.y = pq[0].y;
                q.v[3].pos.z = pq[0].z;
                break;
            case 1:
                q.v[2].pos.x = qb.pos[1].x;
                q.v[2].pos.y = pq[1].y;
                q.v[2].pos.z = qb.pos[0].z;
                q.v[3].pos.x = qa.pos[1].x;
                q.v[3].pos.y = pq[0].y;
                q.v[3].pos.z = pq[0].z;
                break;
            case 2:
                q.v[2].pos.x = pq[1].x;
                q.v[2].pos.y = qb.pos[2].y;
                q.v[2].pos.z = qb.pos[0].z;
                q.v[3].pos.x = pq[0].x;
                q.v[3].pos.y = qa.pos[2].y;
                q.v[3].pos.z = pq[0].z;
                break;
            case 3:
                q.v[2].pos.x = pq[1].x;
                q.v[2].pos.y = qb.pos[3].y;
                q.v[2].pos.z = qb.pos[0].z;
                q.v[3].pos.x = pq[0].x;
                q.v[3].pos.y = qa.pos[3].y;
                q.v[3].pos.z = pq[0].z;
                break;
            }
            q.v[1].color = e->color_a;
            q.v[0].color = e->color_a;
            q.v[3].color = e->color_b;
            q.v[2].color = e->color_b;
            if (e->life < 8 && !(e->flags & 0x40)) {
                q.v[0].color.a = q.v[1].color.a = (e->color_a.a >> 3) * e->life;
                q.v[2].color.a = q.v[3].color.a = (e->color_b.a >> 3) * e->life;
            }
            age = e->life_max - e->life;
            if (age < 8 && !(e->flags & 0x40)) {
                q.v[0].color.a = q.v[1].color.a = (e->color_a.a >> 3) * age;
                q.v[2].color.a = q.v[3].color.a = (e->color_b.a >> 3) * age;
            }
            if (e->flags & 0x80) {
                gfx_submit(&q.hdr, ot, 1);
            } else {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

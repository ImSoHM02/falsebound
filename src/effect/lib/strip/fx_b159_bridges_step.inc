/*
 * Moves and draws a pool of bridges (FxB159Bridge, 0x2C bytes): a square of half size `size` facing the camera is
 * projected at each end (a and b); the bridge is drawn as four quads from the middle of the first square to the
 * middle of the second, each to one edge middle of the two squares (colour_a at the middles, colour_b at the edges).
 * The colours fade in over the first 8 frames and out over the last 8 unless flag 0x40 is set; flag 0x80 sorts at
 * priority 1. The original tests `(flags | 1) != 0` for the screen-copy flag, so it is always set.
 */
/* The prim header setter of fx_bolts_step (src/effect/lib/bolt/fx_bolts_step.inc), an inline helper there too. */
static inline void fx_b159_prim_hdr(GfxPrim* p, u32 flags, u32 tag, u64 prog)
{
    p->flags = flags;
    p->tag = tag;
    p->count_m1 = 3;
    p->tex_layers = 0;
    p->vtx_prog = prog;
    p->next = NULL;
}

static s32 fx_b159_bridges_step(FxB159Bridge* e, GfxOT* ot, s32 count)
{
    FxQuadPos qp[2];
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
        fx_b159_prim_hdr(&q.hdr, 0x86, 0x58, 0x9B9B9B9Bull);
        fx_b159_prim_hdr(&qp[0].hdr, 6, 0x48, 0x9999Bull);
        fx_b159_prim_hdr(&qp[1].hdr, 6, 0x48, 0x9999Bull);
        prim_set_mtx(&q.hdr, 1);
        prim_set_mtx(&qp[0].hdr, 1);
        prim_set_mtx(&qp[1].hdr, 1);
        if ((e->flags | 1) != 0) {
            q.hdr.flags |= 0x40000;
            qp[0].hdr.flags |= 0x40000;
            qp[1].hdr.flags |= 0x40000;
        }
        prim_set_blend_mode(&q.hdr, 1);
        q.v[1].color = e->color_a;
        q.v[0].color = e->color_a;
        q.v[3].color = e->color_b;
        q.v[2].color = e->color_b;
        s = e->size;
        c[1].x = c[2].x = s;
        c[0].x = c[3].x = -s;
        c[0].y = c[1].y = -s;
        c[2].y = c[3].y = s;
        c[0].z = c[1].z = c[2].z = c[3].z = 0.0f;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->a);
        PSMTXConcat(view, m, mm);
        math_prim_to_view(c, mm, &qp[0].hdr, depth);
        pq[0].x = qp[0].pos[0].x + 0.5f * (qp[0].pos[1].x - qp[0].pos[0].x);
        pq[0].y = qp[0].pos[2].y + 0.5f * (qp[0].pos[1].y - qp[0].pos[2].y);
        pq[0].z = qp[0].pos[0].z;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->b);
        PSMTXConcat(view, m, mm);
        math_prim_to_view(c, mm, &qp[1].hdr, depth);
        pq[1].x = qp[1].pos[0].x + 0.5f * (qp[1].pos[1].x - qp[1].pos[0].x);
        pq[1].y = qp[1].pos[2].y + 0.5f * (qp[1].pos[1].y - qp[1].pos[2].y);
        pq[1].z = qp[1].pos[0].z;
        q.v[0].pos = pq[0];
        q.v[1].pos = pq[1];
        for (k = 0; k < 4; k++) {
            switch (k) {
            case 0:
                q.v[2].pos.x = qp[1].pos[0].x;
                q.v[2].pos.y = pq[1].y;
                q.v[2].pos.z = pq[1].z;
                q.v[3].pos.x = qp[0].pos[0].x;
                q.v[3].pos.y = pq[0].y;
                q.v[3].pos.z = pq[0].z;
                break;
            case 1:
                q.v[2].pos.x = qp[1].pos[1].x;
                q.v[2].pos.y = pq[1].y;
                q.v[2].pos.z = pq[1].z;
                q.v[3].pos.x = qp[0].pos[1].x;
                q.v[3].pos.y = pq[0].y;
                q.v[3].pos.z = pq[0].z;
                break;
            case 2:
                q.v[2].pos.x = pq[1].x;
                q.v[2].pos.y = qp[1].pos[2].y;
                q.v[2].pos.z = pq[1].z;
                q.v[3].pos.x = pq[0].x;
                q.v[3].pos.y = qp[0].pos[2].y;
                q.v[3].pos.z = pq[0].z;
                break;
            case 3:
                q.v[2].pos.x = pq[1].x;
                q.v[2].pos.y = qp[1].pos[3].y;
                q.v[2].pos.z = pq[1].z;
                q.v[3].pos.x = pq[0].x;
                q.v[3].pos.y = qp[0].pos[3].y;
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

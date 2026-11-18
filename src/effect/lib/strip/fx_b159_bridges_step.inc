/*
 * Moves and draws a pool of bridges (FxB159Bridge, 0x2C bytes): a square of half size `size` facing the camera is
 * projected at each end (a and b). The bridge is drawn as four quads from the middle of the first square to the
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
    FxQuadPos end_q[2];
    FxQuadCP q;
    Mtx model_view;
    Mtx view;
    Mtx m;
    Vec corner[4];
    Vec ends[2];
    f32 depth[4];
    s32 i;
    s32 k;
    s32 tick;
    s32 age;
    f32 half;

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
        fx_b159_prim_hdr(&q.hdr, GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS, GFX_PRIM_SIZE_COLOR_POS_X4, GFX_VTX_PROG_COLOR_POS_X4);
        fx_b159_prim_hdr(&end_q[0].hdr, GFX_PRIM_QUADS, GFX_PRIM_SIZE_ONE_COLOR_POS_X4, GFX_VTX_PROG_ONE_COLOR_POS_X4);
        fx_b159_prim_hdr(&end_q[1].hdr, GFX_PRIM_QUADS, GFX_PRIM_SIZE_ONE_COLOR_POS_X4, GFX_VTX_PROG_ONE_COLOR_POS_X4);
        prim_set_mtx(&q.hdr, 1);
        prim_set_mtx(&end_q[0].hdr, 1);
        prim_set_mtx(&end_q[1].hdr, 1);
        if ((e->flags | 1) != 0) {
            q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
            end_q[0].hdr.flags |= GFX_PRIM_Z_ALWAYS;
            end_q[1].hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        prim_set_blend_mode(&q.hdr, 1);
        q.v[1].color = e->color_a;
        q.v[0].color = e->color_a;
        q.v[3].color = e->color_b;
        q.v[2].color = e->color_b;
        half = e->size;
        corner[1].x = corner[2].x = half;
        corner[0].x = corner[3].x = -half;
        corner[0].y = corner[1].y = -half;
        corner[2].y = corner[3].y = half;
        corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->a);
        PSMTXConcat(view, m, model_view);
        math_prim_to_view(corner, model_view, &end_q[0].hdr, depth);
        ends[0].x = end_q[0].pos[0].x + 0.5f * (end_q[0].pos[1].x - end_q[0].pos[0].x);
        ends[0].y = end_q[0].pos[2].y + 0.5f * (end_q[0].pos[1].y - end_q[0].pos[2].y);
        ends[0].z = end_q[0].pos[0].z;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->b);
        PSMTXConcat(view, m, model_view);
        math_prim_to_view(corner, model_view, &end_q[1].hdr, depth);
        ends[1].x = end_q[1].pos[0].x + 0.5f * (end_q[1].pos[1].x - end_q[1].pos[0].x);
        ends[1].y = end_q[1].pos[2].y + 0.5f * (end_q[1].pos[1].y - end_q[1].pos[2].y);
        ends[1].z = end_q[1].pos[0].z;
        q.v[0].pos = ends[0];
        q.v[1].pos = ends[1];
        for (k = 0; k < 4; k++) {
            switch (k) {
            case 0:
                q.v[2].pos.x = end_q[1].pos[0].x;
                q.v[2].pos.y = ends[1].y;
                q.v[2].pos.z = ends[1].z;
                q.v[3].pos.x = end_q[0].pos[0].x;
                q.v[3].pos.y = ends[0].y;
                q.v[3].pos.z = ends[0].z;
                break;
            case 1:
                q.v[2].pos.x = end_q[1].pos[1].x;
                q.v[2].pos.y = ends[1].y;
                q.v[2].pos.z = ends[1].z;
                q.v[3].pos.x = end_q[0].pos[1].x;
                q.v[3].pos.y = ends[0].y;
                q.v[3].pos.z = ends[0].z;
                break;
            case 2:
                q.v[2].pos.x = ends[1].x;
                q.v[2].pos.y = end_q[1].pos[2].y;
                q.v[2].pos.z = ends[1].z;
                q.v[3].pos.x = ends[0].x;
                q.v[3].pos.y = end_q[0].pos[2].y;
                q.v[3].pos.z = ends[0].z;
                break;
            case 3:
                q.v[2].pos.x = ends[1].x;
                q.v[2].pos.y = end_q[1].pos[3].y;
                q.v[2].pos.z = ends[1].z;
                q.v[3].pos.x = ends[0].x;
                q.v[3].pos.y = end_q[0].pos[3].y;
                q.v[3].pos.z = ends[0].z;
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

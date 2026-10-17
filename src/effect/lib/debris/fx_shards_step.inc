/*
 * Moves and draws a pool of tumbling triangular shards (FxShard, 0x34 bytes): each shard drifts by `vel`, turns by
 * `spin` degrees per frame about each axis, and is drawn as one triangle (3-4-5 proportions, size scaled by the
 * remaining life) with a single colour. Only the front-facing triangles are drawn, with their colour dimmed
 * (shifted down by 2 in blend mode 2, doubled otherwise); flag 0x80 draws at priority 0 instead of by depth.
 */
static s32 fx_shards_step(FxShard* f, GfxOT* ot, s32 count)
{
    Mtx mvp;
    Mtx view;
    Mtx m;
    FxTriC q;
    Vec c[4];
    f32 depth[4];
    s32 i;
    s32 tick;
    f32 s;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            f++;
        }
        if (f->life == 0) {
            tick = 0;
        } else if (f->delay != 0) {
            f->delay--;
            tick = 0;
        } else {
            f->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        f->pos.x = f->pos.x + f->vel.x;
        f->pos.y = f->pos.y + f->vel.y;
        f->pos.z = f->pos.z + f->vel.z;
        f->rot.x = f->rot.x + 3.1415927f * (f32)f->spin[0] / 180.0f;
        f->rot.y = f->rot.y + 3.1415927f * (f32)f->spin[1] / 180.0f;
        f->rot.z = f->rot.z + 3.1415927f * (f32)f->spin[2] / 180.0f;
        s = (f32)f->life * (f->size / (f32)f->life_max);
        math_mtx_euler(m, &f->rot);
        math_mtx_translate_apply(m, &f->pos);
        PSMTXConcat(view, m, mvp);
        q.hdr.flags = 3;
        q.hdr.tag = 0x40;
        q.hdr.count_m1 = 2;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x999B;
        q.hdr.next = NULL;
        prim_set_blend_mode(&q.hdr, f->blend);
        prim_set_mtx(&q.hdr, 1);
        s = s / 5.0f;
        q.color = f->color;
        c[0].x = 0.0f;
        c[0].y = 5.0f * s;
        c[1].x = 4.0f * s;
        c[1].y = -3.0f * s;
        c[2].x = -4.0f * s;
        c[2].y = -3.0f * s;
        c[3].z = 0.0f;
        c[2].z = 0.0f;
        c[1].z = 0.0f;
        c[0].z = 0.0f;
        if (math_prim_to_view(c, mvp, &q.hdr, depth) != 0) {
            q.color = f->color;
            if ((q.pos[0].x - q.pos[2].x) * (q.pos[1].y - q.pos[2].y) - (q.pos[1].x - q.pos[2].x) * (q.pos[0].y - q.pos[2].y) > 0.0f) {
                if (f->blend == 2) {
                    q.color.r = q.color.r >> 2;
                    q.color.g = q.color.g >> 2;
                    q.color.b = q.color.b >> 2;
                    q.color.a = q.color.a >> 2;
                } else {
                    q.color.r = (q.color.r & 0x7F) << 1;
                    q.color.g = (q.color.g & 0x7F) << 1;
                    q.color.b = (q.color.b & 0x7F) << 1;
                    q.color.a = (q.color.a & 0x7F) << 1;
                }
            }
            if (f->flags & 0x80) {
                gfx_submit(&q.hdr, ot, 0);
            } else {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

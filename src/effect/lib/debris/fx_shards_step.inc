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
    FxTriC tri;
    Vec corners[4];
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
        tri.hdr.flags = GFX_PRIM_TRIANGLES;
        tri.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X3;
        tri.hdr.count_m1 = 2;
        tri.hdr.tex_layers = 0;
        tri.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X3;
        tri.hdr.next = NULL;
        prim_set_blend_mode(&tri.hdr, f->blend);
        prim_set_mtx(&tri.hdr, 1);
        s = s / 5.0f;
        tri.color = f->color;
        corners[0].x = 0.0f;
        corners[0].y = 5.0f * s;
        corners[1].x = 4.0f * s;
        corners[1].y = -3.0f * s;
        corners[2].x = -4.0f * s;
        corners[2].y = -3.0f * s;
        corners[3].z = 0.0f;
        corners[2].z = 0.0f;
        corners[1].z = 0.0f;
        corners[0].z = 0.0f;
        if (math_prim_to_view(corners, mvp, &tri.hdr, depth) != 0) {
            tri.color = f->color;
            if ((tri.pos[0].x - tri.pos[2].x) * (tri.pos[1].y - tri.pos[2].y) - (tri.pos[1].x - tri.pos[2].x) * (tri.pos[0].y - tri.pos[2].y) > 0.0f) {
                if (f->blend == 2) {
                    tri.color.r = tri.color.r >> 2;
                    tri.color.g = tri.color.g >> 2;
                    tri.color.b = tri.color.b >> 2;
                    tri.color.a = tri.color.a >> 2;
                } else {
                    tri.color.r = (tri.color.r & 0x7F) << 1;
                    tri.color.g = (tri.color.g & 0x7F) << 1;
                    tri.color.b = (tri.color.b & 0x7F) << 1;
                    tri.color.a = (tri.color.a & 0x7F) << 1;
                }
            }
            if (f->flags & 0x80) {
                gfx_submit(&tri.hdr, ot, 0);
            } else {
                gfx_submit(&tri.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

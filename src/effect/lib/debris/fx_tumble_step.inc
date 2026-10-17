/*
 * Moves and draws a pool of tumbling flat sprites (FxTumble, 0x28 bytes; b177, b180, z180): like fx_bounce_step
 * without the ground and the texture pointer. Flag 0x02 scales the step by a cosine wave over the sprite's life,
 * flag 0x04 pulls it down by 0.5 a frame; the texture is built-in texture 1 (flag 0x01) or 2 (repeated twice), the
 * sprite fades over its last 16 frames unless flag 0x40 is set, bits 4..5 rotate the corners and flag 0x80 sorts it at
 * depth 1.
 */
static s32 fx_tumble_step(FxTumble* d, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    static const GfxUV ub0 = { 0.0f, 0.0f };
    static const GfxUV ub1 = { 2.0f, 0.0f };
    static const GfxUV ub2 = { 2.0f, 2.0f };
    static const GfxUV ub3 = { 0.0f, 2.0f };
    FxQuad1C q;
    Mtx mv;
    Mtx view;
    Mtx cam;
    Vec c[4];
    f32 depth[4];
    s32 i;
    s32 tick;
    f32 sz;
    f32 k;
    f32 f;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            d++;
        }
        if (d->life == 0) {
            tick = 0;
        } else if (d->delay != 0) {
            d->delay--;
            tick = 0;
        } else {
            d->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        if (d->flags & 2) {
            k = 180.0f / (f32)d->life_max;
            f = 0.5f * (1.0f + (f32)cos(3.14159274f * (k * (f32)(d->life_max - d->life)) / 180.0f));
            d->pos.x = d->pos.x + d->vel.x * f;
            d->pos.y = d->pos.y + d->vel.y * f;
            d->pos.z = d->pos.z + d->vel.z * f;
        } else {
            if (d->flags & 4) {
                d->vel.y = d->vel.y - 0.5f;
            }
            d->pos.x = d->pos.x + d->vel.x;
            d->pos.y = d->pos.y + d->vel.y;
            d->pos.z = d->pos.z + d->vel.z;
        }
        sz = d->size;
        d->size = sz + d->dsize;
        cam_get_billboard_mtx(cam);
        math_mtx_translate_apply(cam, &d->pos);
        PSMTXConcat(view, cam, mv);
        q.hdr.flags = 0x806;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x70;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        if (d->flags & 1) {
            prim_set_tex(&q.hdr, (GameTexBuf*)asset_get_image(4, 0, 1), 0, 0, 0, 1, 1);
            q.v[0].uv = uv0;
            q.v[1].uv = uv1;
            q.v[2].uv = uv2;
            q.v[3].uv = uv3;
            prim_set_blend_mode(&q.hdr, 0);
        } else {
            prim_set_tex(&q.hdr, (GameTexBuf*)asset_get_image(4, 0, 2), 0, 2, 2, 1, 1);
            q.v[0].uv = ub0;
            q.v[1].uv = ub1;
            q.v[2].uv = ub2;
            q.v[3].uv = ub3;
            prim_set_blend_mode(&q.hdr, 1);
        }
        prim_set_mtx(&q.hdr, 1);
        if (d->flags & 8) {
            q.hdr.flags |= 0x40000;
        }
        q.color = d->color;
        if (!(d->flags & 0x40)) {
            if (d->life < 0x10) {
                q.color.a = (d->color.a >> 4) * d->life;
            }
        }
        sz = d->size;
        c[0].x = -sz;
        c[0].y = sz;
        c[0].z = 0.0f;
        c[1].x = sz;
        c[1].y = sz;
        c[1].z = 0.0f;
        c[2].x = sz;
        c[2].y = -sz;
        c[2].z = 0.0f;
        c[3].x = -sz;
        c[3].y = -sz;
        c[3].z = 0.0f;
        if (math_prim_to_view(c, mv, &q.hdr, depth) == 0) {
            continue;
        }
        switch ((d->flags >> 4) & 3) {
        case 1: {
            Vec t = q.v[3].pos;
            q.v[3].pos = q.v[2].pos;
            q.v[2].pos = q.v[1].pos;
            q.v[1].pos = q.v[0].pos;
            q.v[0].pos = t;
            break;
        }
        case 2: {
            Vec t0 = q.v[0].pos;
            Vec t1 = q.v[1].pos;
            q.v[0].pos = q.v[2].pos;
            q.v[2].pos = t0;
            q.v[1].pos = q.v[3].pos;
            q.v[3].pos = t1;
            break;
        }
        case 3: {
            Vec t = q.v[0].pos;
            q.v[0].pos = q.v[1].pos;
            q.v[1].pos = q.v[2].pos;
            q.v[2].pos = q.v[3].pos;
            q.v[3].pos = t;
            break;
        }
        }
        if (d->flags & 0x80) {
            gfx_submit(&q.hdr, ot, 1);
        } else {
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}

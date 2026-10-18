/*
 * Moves and draws a pool of bouncing flat sprites (FxBounce, 0x38 bytes): like
 * fx_debris_step without the texture atlas, but the position advances by the
 * velocity twice (flag 0x02: the first step is scaled by a cosine wave over
 * the sprite's life), the ground bounce (flag 0x01) damps all three velocity
 * components by 0.3 and a sprite can bounce `bounces` times before it dies.
 * The sprite fades out over its last 4 frames unless flag 0x40 is set; flag
 * bits 4..5 rotate the corners.
 */
static s32 fx_bounce_step(FxBounce* d, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    FxQuad1C q;
    Mtx mv;
    Mtx view;
    Mtx cam;
    Vec c[4];
    f32 depth;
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
        d->vel.y = d->vel.y + d->accel;
        if (d->flags & 2) {
            k = 180.0f / (f32)d->life_max;
            f = 0.5f * (d->wave + (f32)cos(3.14159274f * (k * (f32)(d->life_max - d->life)) / 180.0f));
            d->pos.x = d->pos.x + d->vel.x * f;
            d->pos.y = d->pos.y + d->vel.y * f;
            d->pos.z = d->pos.z + d->vel.z * f;
        } else {
            d->pos.x = d->pos.x + d->vel.x;
            d->pos.y = d->pos.y + d->vel.y;
            d->pos.z = d->pos.z + d->vel.z;
        }
        d->pos.x = d->pos.x + d->vel.x;
        d->pos.y = d->pos.y + d->vel.y;
        d->pos.z = d->pos.z + d->vel.z;
        if (d->pos.y < 0.0f) {
            d->pos.y = 0.0f;
            if (d->bounces != 0) {
                d->bounces--;
            } else {
                d->life = 0;
            }
            if (d->flags & 1) {
                d->vel.x = 0.300000012f * d->vel.x;
                d->vel.y = -(0.300000012f * d->vel.y);
                d->vel.z = 0.300000012f * d->vel.z;
            }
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
        prim_set_tex(&q.hdr, d->tex, 0, 0, 0, 1, 1);
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        prim_set_blend_mode(&q.hdr, d->blend);
        prim_set_mtx(&q.hdr, 1);
        q.hdr.flags |= 0x40000;
        q.color = d->color;
        if (!(d->flags & 0x40)) {
            if (d->life < 4) {
                q.color.a = (d->color.a >> 2) * d->life;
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
        if (math_prim_to_view(c, mv, &q.hdr, &depth) == 0) {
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
        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
    }
    return 1;
}

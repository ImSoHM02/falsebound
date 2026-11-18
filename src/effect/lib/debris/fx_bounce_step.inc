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
    FxQuad1C quad;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec tv;
    Vec corners[4];
    f32 depth[4];
    Vec t3;
    s32 i;
    s32 tick;
    f32 sz;
    f32 k;
    f32 ease;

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
            ease = (f32)cos(3.14159274f * (k * (f32)(d->life_max - d->life)) / 180.0f);
            ease = 0.5f * (d->wave + ease);
            d->pos.x = d->pos.x + d->vel.x * ease;
            d->pos.y = d->pos.y + d->vel.y * ease;
            d->pos.z = d->pos.z + d->vel.z * ease;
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
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &d->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        quad.hdr.count_m1 = 3;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        prim_set_tex(&quad.hdr, d->tex, 0, 0, 0, 1, 1);
        quad.v[0].uv = uv0;
        quad.v[1].uv = uv1;
        quad.v[2].uv = uv2;
        quad.v[3].uv = uv3;
        prim_set_blend_mode(&quad.hdr, d->blend);
        prim_set_mtx(&quad.hdr, 1);
        quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        quad.color = d->color;
        if (!(d->flags & 0x40)) {
            if (d->life < 4) {
                quad.color.a = (d->color.a >> 2) * d->life;
            }
        }
        sz = d->size;
        corners[1].x = corners[2].x = sz;
        corners[0].x = corners[3].x = -sz;
        corners[0].y = corners[1].y = sz;
        corners[2].y = corners[3].y = -sz;
        corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0.0f;
        if (math_prim_to_view(corners, model_view, &quad.hdr, depth) == 0) {
            continue;
        }
        switch ((d->flags >> 4) & 3) {
        case 1: {
            tv = quad.v[3].pos;
            quad.v[3].pos = quad.v[2].pos;
            quad.v[2].pos = quad.v[1].pos;
            quad.v[1].pos = quad.v[0].pos;
            quad.v[0].pos = tv;
            break;
        }
        case 2: {
            Vec t1;
            Vec t0;

            t0 = quad.v[0].pos;
            quad.v[0].pos = quad.v[2].pos;
            quad.v[2].pos = t0;
            t1 = quad.v[1].pos;
            quad.v[1].pos = quad.v[3].pos;
            quad.v[3].pos = t1;
            break;
        }
        case 3: {
            t3 = quad.v[0].pos;
            quad.v[0].pos = quad.v[1].pos;
            quad.v[1].pos = quad.v[2].pos;
            quad.v[2].pos = quad.v[3].pos;
            quad.v[3].pos = t3;
            break;
        }
        }
        gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
    }
    return 1;
}

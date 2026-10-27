/*
 * Moves and draws a pool of screen squares (FxB177Square, 0x30 bytes; b177): each square moves by `vel`, grows by
 * `dsize` and turns by `dang` degrees per frame; it is drawn in screen space at the camera's focal distance as one
 * quad whose corners lie at 2 * size from `pos` at ang, ang + 90, ang + 180 and ang + 270 degrees. Flag 0x01 selects
 * texture 0 with blend mode 1, else texture 0x3A with mode 0. The alpha fades in over the first 8 frames and out over
 * the last 16 unless flag 0x40 is set. The body also fetches the view matrix, which it does not use.
 */
static s32 fx_b177_squares_step(FxB177Square* e, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    FxQuad1C q;
    Mtx view;
    GameTexBuf* tex;
    s32 i;
    s32 tick;
    s32 age;
    f32 x0;
    f32 s0;
    f32 x1;
    f32 s1;
    f32 x2;
    f32 s2;
    f32 x3;
    f32 s3;
    f32 ang;
    f32 a;
    f32 z;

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
        age = e->life_max - e->life;
        e->pos.x = e->pos.x + e->vel.x;
        e->pos.y = e->pos.y + e->vel.y;
        e->pos.z = e->pos.z + e->vel.z;
        e->size = e->size + e->dsize;
        e->ang = e->ang + e->dang;
        q.hdr.flags = 0x806;
        q.hdr.tag = 0x70;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        q.hdr.flags |= 0x40000;
        if (e->flags & 1) {
            tex = (GameTexBuf*)asset_get_image(4, 0, 0);
            prim_set_blend_mode(&q.hdr, 1);
        } else {
            tex = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
            prim_set_blend_mode(&q.hdr, 0);
        }
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 1, 1);
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        prim_set_mtx(&q.hdr, 2);
        q.color = e->color;
        if (!(e->flags & 0x40) && age < 8) {
            q.color.a = (e->color.a >> 3) * age;
        }
        if (!(e->flags & 0x40) && e->life < 0x10) {
            q.color.a = (e->color.a >> 4) * e->life;
        }
        ang = e->ang;
        a = 3.1415927f * ang / 180.0f;
        x0 = 2.0f * e->size * (f32)cos(a);
        s0 = 2.0f * e->size * (f32)sin(a);
        a = 3.1415927f * (90.0f + ang) / 180.0f;
        x1 = 2.0f * e->size * (f32)cos(a);
        s1 = 2.0f * e->size * (f32)sin(a);
        a = 3.1415927f * (180.0f + ang) / 180.0f;
        x2 = 2.0f * e->size * (f32)cos(a);
        s2 = 2.0f * e->size * (f32)sin(a);
        a = 3.1415927f * (270.0f + ang) / 180.0f;
        x3 = 2.0f * e->size * (f32)cos(a);
        s3 = 2.0f * e->size * (f32)sin(a);
        q.v[0].pos.x = -320.0f + e->pos.x + x0;
        q.v[1].pos.x = -320.0f + e->pos.x + x1;
        q.v[2].pos.x = -320.0f + e->pos.x + x2;
        q.v[3].pos.x = -320.0f + e->pos.x + x3;
        q.v[0].pos.y = -240.0f + e->pos.y + s0;
        q.v[1].pos.y = -240.0f + e->pos.y + s1;
        q.v[2].pos.y = -240.0f + e->pos.y + s2;
        q.v[3].pos.y = -240.0f + e->pos.y + s3;
        z = cam_get_focal_length(-1);
        q.v[3].pos.z = z;
        q.v[2].pos.z = z;
        q.v[1].pos.z = z;
        q.v[0].pos.z = z;
        gfx_submit(&q.hdr, ot, 2);
    }
    return 1;
}

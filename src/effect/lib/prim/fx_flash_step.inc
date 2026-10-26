/*
 * Draws a pool of screen flashes (FxFlash, 0x10 bytes each; b177, z008, z180): one quad of one colour that covers
 * the whole screen at the focal distance of the current camera (half width 240 times its aspect ratio, half height
 * 240) and reaches `grow` further on every side, sorted at depth 1. Flag 0x01 fades the alpha out over the last
 * 16 frames of life.
 */
static s32 fx_flash_step(FxFlash* b, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    FxQuadT q;
    Mtx view;
    s32 i;
    s32 tex;
    s32 tick;
    f32 ny;
    f32 hh;
    f32 hw;
    f32 z;
    f32 x1;
    f32 y0;
    f32 x0;
    f32 gr;
    f32 y1;
    u8 a;

    cam_copy_view_mtx(view);
    hh = 240.0f;
    ny = -hh;
    for (i = 0; i < count; i++) {
        if (i != 0) {
            b++;
        }
        if (b->life == 0) {
            tick = 0;
        } else if (b->delay != 0) {
            b->delay--;
            tick = 0;
        } else {
            b->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        tex = (s32)fx_tex_slot_get(0);
        q.q.hdr.flags = 0x886;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tag = 0x78;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        q.q.hdr.flags |= 0x40000;
        prim_set_mtx(&q.q.hdr, 2);
        prim_set_blend_mode(&q.q.hdr, b->blend);
        prim_set_tex(&q.q.hdr, (GameTexBuf*)tex, 0, 0, 0, 1, 1);
        q.q.v[3].color = b->color;
        q.q.v[2].color = b->color;
        q.q.v[1].color = b->color;
        q.q.v[0].color = b->color;
        if (b->life < 0x10 && (b->flags & 1)) {
            a = (b->color.a >> 4) * b->life;
            q.q.v[3].color.a = a;
            q.q.v[2].color.a = a;
            q.q.v[1].color.a = a;
            q.q.v[0].color.a = a;
        }
        q.q.v[0].uv = uv0;
        q.q.v[1].uv = uv1;
        q.q.v[2].uv = uv2;
        q.q.v[3].uv = uv3;
        hw = hh * cam_get_aspect(-1);
        z = cam_get_focal_length(-1);
        gr = b->grow;
        x1 = hw + gr;
        x0 = -hw - gr;
        y0 = ny - gr;
        y1 = hh + gr;
        q.q.v[3].pos.z = z;
        q.q.v[2].pos.z = z;
        q.q.v[2].pos.x = x1;
        q.q.v[3].pos.x = x0;
        q.q.v[0].pos.x = x0;
        q.q.v[1].pos.x = x1;
        q.q.v[1].pos.y = y0;
        q.q.v[0].pos.y = y0;
        q.q.v[3].pos.y = y1;
        q.q.v[2].pos.y = y1;
        q.q.v[1].pos.z = z;
        q.q.v[0].pos.z = z;
        gfx_submit(&q.q.hdr, ot, 1);
    }
    return 1;
}

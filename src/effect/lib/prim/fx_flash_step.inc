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
    FxQuadT quad;
    Mtx view;
    s32 i;
    s32 tex;
    s32 tick;
    f32 bottom;
    f32 half_h;
    f32 half_w;
    f32 z;
    f32 right;
    f32 low;
    f32 left;
    f32 grow_px;
    f32 high;
    u8 alpha;

    cam_copy_view_mtx(view);
    half_h = 240.0f;
    bottom = -half_h;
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
        quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        quad.q.hdr.count_m1 = 3;
        quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        quad.q.hdr.tex_layers = 0;
        quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        quad.q.hdr.next = NULL;
        quad.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_mtx(&quad.q.hdr, 2);
        prim_set_blend_mode(&quad.q.hdr, b->blend);
        prim_set_tex(&quad.q.hdr, (GameTexBuf*)tex, 0, 0, 0, 1, 1);
        quad.q.v[3].color = b->color;
        quad.q.v[2].color = b->color;
        quad.q.v[1].color = b->color;
        quad.q.v[0].color = b->color;
        if (b->life < 0x10 && (b->flags & 1)) {
            alpha = (b->color.a >> 4) * b->life;
            quad.q.v[3].color.a = alpha;
            quad.q.v[2].color.a = alpha;
            quad.q.v[1].color.a = alpha;
            quad.q.v[0].color.a = alpha;
        }
        quad.q.v[0].uv = uv0;
        quad.q.v[1].uv = uv1;
        quad.q.v[2].uv = uv2;
        quad.q.v[3].uv = uv3;
        half_w = half_h * cam_get_aspect(-1);
        z = cam_get_focal_length(-1);
        grow_px = b->grow;
        right = half_w + grow_px;
        left = -half_w - grow_px;
        low = bottom - grow_px;
        high = half_h + grow_px;
        quad.q.v[3].pos.z = z;
        quad.q.v[2].pos.z = z;
        quad.q.v[2].pos.x = right;
        quad.q.v[3].pos.x = left;
        quad.q.v[0].pos.x = left;
        quad.q.v[1].pos.x = right;
        quad.q.v[1].pos.y = low;
        quad.q.v[0].pos.y = low;
        quad.q.v[3].pos.y = high;
        quad.q.v[2].pos.y = high;
        quad.q.v[1].pos.z = z;
        quad.q.v[0].pos.z = z;
        gfx_submit(&quad.q.hdr, ot, 1);
    }
    return 1;
}

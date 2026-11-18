/*
 * The opening of effect z008, drawn in screen space for its first 0x24 frames (`frame` counts from 0): the screen
 * picture of texture slot 3 is cut into an upper and a lower half that slide apart sideways (the upper half to the
 * right, the lower to the left, by 640 * (1 + cos(90 + 5.625 k)) with k running 0..16, held for four frames, then
 * back) and come together again. Behind them a black screen fades out over frames 16..31, and two shaded bands of
 * texture 0x3E are laid over the halves (blue towards the middle of the upper half, red towards the bottom of the
 * lower). The halves and bands fade in over the first 8 frames and out over the last 8.
 */
static void fx_bgd_split_draw(GfxOT* ot, s32 frame)
{
    static const GXColor c_half = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_black = { 0x80, 0x80, 0x80, 0x00 };
    static const GfxUV uv_t0 = { 0.0f, 0.0f };
    static const GfxUV uv_t1 = { 1.0f, 0.5f };
    static const GXColor c_top = { 0x80, 0x80, 0x80, 0x00 };
    static const GfxUV uv_b0 = { 0.0f, 0.5f };
    static const GfxUV uv_b1 = { 1.0f, 1.0f };
    static const GXColor c_bottom = { 0x80, 0x80, 0x80, 0x00 };
    static const GfxUV quv0 = { 0.0f, 0.0f };
    static const GfxUV quv1 = { 1.0f, 0.0f };
    static const GfxUV quv2 = { 1.0f, 1.0f };
    static const GfxUV quv3 = { 0.0f, 1.0f };
    static const GXColor c_dark0 = { 0x20, 0x20, 0x80, 0x80 };
    static const GXColor c_light0 = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_light1 = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_dark1 = { 0x80, 0x20, 0x20, 0x80 };
    FxRect1C strip;
    FxQuadC screen_q;
    FxQuadT q;
    GXColor fade_col;
    GXColor top_col;
    GXColor bottom_col;
    GameTexBuf* tex;
    f32 shift;
    f32 edge;
    s32 k;
    u8 alpha;

    screen_q.hdr.flags = GFX_PRIM_QUADS;
    screen_q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_POS_X4;
    screen_q.hdr.count_m1 = 3;
    screen_q.hdr.tex_layers = 0;
    screen_q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_POS_X4;
    screen_q.hdr.next = NULL;
    prim_set_blend_mode(&screen_q.hdr, 1);
    prim_set_mtx(&screen_q.hdr, 2);
    screen_q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
    screen_q.pos[0].x = screen_q.pos[3].x = -320.0f;
    screen_q.pos[1].x = screen_q.pos[2].x = 320.0f;
    screen_q.pos[0].z = screen_q.pos[1].z = screen_q.pos[2].z = screen_q.pos[3].z = 633.0f;
    screen_q.pos[0].y = screen_q.pos[1].y = -240.0f;
    screen_q.pos[2].y = screen_q.pos[3].y = 240.0f;
    tex = (GameTexBuf*)fx_tex_slot_get(3);
    strip.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    strip.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    strip.hdr.count_m1 = 1;
    strip.hdr.tex_layers = 0;
    strip.hdr.vtx_prog = 0x9D9DBull;
    strip.hdr.next = NULL;
    strip.hdr.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_tex_keep_mode(&strip.hdr, tex, 0);
    prim_set_blend_mode(&strip.hdr, 0);
    prim_set_mtx(&strip.hdr, 2);
    strip.v[1].pos.z = 633.0f;
    strip.color = c_half;
    strip.v[0].pos.z = 633.0f;
    if (frame > 0x24) {
        return;
    }
    if (frame >= 0x10 && frame < 0x20) {
        fade_col = c_black;
        fade_col.a = (0x20 - frame) * 8;
        screen_q.color = fade_col;
        gfx_submit(&screen_q.hdr, ot, 0);
    }
    alpha = 0x80;
    if (frame < 8) {
        alpha = frame * 16;
    }
    if (frame >= 0x1C) {
        alpha = (0x24 - frame) * 16;
    }
    k = 0x10;
    if (frame < 0x10) {
        k = frame;
    }
    if (frame >= 0x14) {
        k = frame - 4;
    }
    shift = (f32)cos(3.1415927f * (90.0f + 5.625f * (f32)k) / 180.0f);
    shift = 640.0f * (1.0f + shift);
    strip.v[0].uv = uv_t0;
    strip.v[1].uv = uv_t1;
    strip.v[0].pos.y = -240.0f;
    strip.v[1].pos.y = 0.0f;
    if (frame < 0x10) {
        edge = shift - 320.0f;
        strip.v[0].pos.x = edge;
        strip.v[1].pos.x = 640.0f + edge;
    } else {
        edge = -shift - 320.0f;
        strip.v[0].pos.x = edge;
        strip.v[1].pos.x = 640.0f + edge;
    }
    top_col = c_top;
    top_col.a = alpha;
    strip.color = top_col;
    gfx_submit(&strip.hdr, ot, 0);
    strip.v[0].uv = uv_b0;
    strip.v[1].uv = uv_b1;
    strip.v[0].pos.y = 0.0f;
    strip.v[1].pos.y = 240.0f;
    if (frame < 0x10) {
        edge = -shift - 320.0f;
        strip.v[0].pos.x = edge;
        strip.v[1].pos.x = 640.0f + edge;
    } else {
        edge = shift - 320.0f;
        strip.v[0].pos.x = edge;
        strip.v[1].pos.x = 640.0f + edge;
    }
    bottom_col = c_bottom;
    bottom_col.a = alpha;
    strip.color = bottom_col;
    gfx_submit(&strip.hdr, ot, 0);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0x3E);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 2);
    q.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
    prim_set_blend_mode(&q.q.hdr, 0);
    prim_set_tex(&q.q.hdr, tex, 0, 0, 0, 1, 1);
    q.q.v[2].color = q.q.v[3].color = c_dark0;
    q.q.v[0].color = q.q.v[1].color = c_light0;
    q.q.v[0].uv = quv0;
    q.q.v[1].uv = quv1;
    q.q.v[2].uv = quv2;
    q.q.v[3].uv = quv3;
    q.q.v[0].pos.x = q.q.v[3].pos.x = -320.0f;
    q.q.v[1].pos.x = q.q.v[2].pos.x = 320.0f;
    q.q.v[0].pos.z = q.q.v[1].pos.z = q.q.v[2].pos.z = q.q.v[3].pos.z = 633.0f;
    q.q.v[0].pos.y = q.q.v[1].pos.y = -240.0f;
    q.q.v[2].pos.y = q.q.v[3].pos.y = 0.0f;
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = alpha;
    gfx_submit(&q.q.hdr, ot, 0);
    q.q.v[2].color = q.q.v[3].color = c_light1;
    q.q.v[0].color = q.q.v[1].color = c_dark1;
    q.q.v[0].pos.y = q.q.v[1].pos.y = 0.0f;
    q.q.v[2].pos.y = q.q.v[3].pos.y = 240.0f;
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = alpha;
    gfx_submit(&q.q.hdr, ot, 0);
}

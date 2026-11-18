/*
 * The opening of effect z168, drawn in screen space for its first 0x30 frames (`frame` counts from 0): the screen
 * picture of texture slot 3 (fx_hrp_portrait_draw) is cut into three vertical strips that swing in one after another
 * from the left (frames 4, 12 and 20, eight frames each, as 213 * (1 + cos(90 + 11.25 k))) and drop off the bottom
 * or top from frame 32 (480 * (1 + cos(180 + 5.625 k))). Behind them a black screen fades out over frames 28..43, and
 * three shaded bands of texture 0x3E (green, blue and red at their outer edges) are laid over the strips.
 */
static void fx_hrp_split_draw(GfxOT* ot, s32 frame)
{
    static const GXColor c_strip = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_black = { 0x80, 0x80, 0x80, 0x00 };
    static const GfxUV uv_a0 = { 0.0f, 0.0f };
    static const GfxUV uv_a1 = { 0.3328125f, 1.0f };
    static const GXColor c_a = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_a_in = { 0x80, 0x80, 0x80, 0x00 };
    static const GXColor c_a_out = { 0x80, 0x80, 0x80, 0x00 };
    static const GfxUV uv_b0 = { 0.334375f, 0.0f };
    static const GfxUV uv_b1 = { 0.665625f, 1.0f };
    static const GXColor c_b = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_b_in = { 0x80, 0x80, 0x80, 0x00 };
    static const GXColor c_b_out = { 0x80, 0x80, 0x80, 0x00 };
    static const GfxUV uv_c0 = { 0.665625f, 0.0f };
    static const GfxUV uv_c1 = { 1.0f, 1.0f };
    static const GXColor c_c_in = { 0x80, 0x80, 0x80, 0x00 };
    static const GXColor c_c_out = { 0x80, 0x80, 0x80, 0x00 };
    static const GfxUV q1uv0 = { 0.0f, 0.5f };
    static const GfxUV q1uv1 = { 0.0f, 0.0f };
    static const GfxUV q1uv2 = { 1.0f, 0.0f };
    static const GfxUV q1uv3 = { 1.0f, 0.5f };
    static const GXColor c_q1_in = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_q1_out = { 0x20, 0x80, 0x20, 0x80 };
    static const GfxUV q2uv0 = { 0.0f, 1.0f };
    static const GfxUV q2uv1 = { 0.0f, 0.5f };
    static const GfxUV q2uv2 = { 1.0f, 0.5f };
    static const GfxUV q2uv3 = { 1.0f, 1.0f };
    static const GXColor c_q2_in = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_q2_out = { 0x20, 0x20, 0x80, 0x80 };
    static const GfxUV q3uv0 = { 0.0f, 0.5f };
    static const GfxUV q3uv1 = { 0.0f, 0.0f };
    static const GfxUV q3uv2 = { 1.0f, 0.0f };
    static const GfxUV q3uv3 = { 1.0f, 0.5f };
    static const GXColor c_q3_in = { 0x80, 0x80, 0x80, 0x80 };
    static const GXColor c_q3_out = { 0x80, 0x20, 0x20, 0x80 };
    FxRect1C strip;
    FxQuadC screen_q;
    FxQuadT q;
    GameTexBuf* tex;
    f32 ease;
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
    strip.color = c_strip;
    strip.v[0].pos.z = 633.0f;
    if (frame > 0x30) {
        return;
    }
    if (frame >= 0x1C && frame < 0x2C) {
        GXColor fade_col = c_black;

        fade_col.a = (0x2C - frame) * 8;
        screen_q.color = fade_col;
        gfx_submit(&screen_q.hdr, ot, 0);
    }
    if (frame >= 4) {
        strip.v[0].uv = uv_a0;
        strip.v[1].uv = uv_a1;
        strip.v[0].pos.x = -320.0f;
        strip.v[1].pos.x = -107.0f;
        strip.v[0].pos.y = -240.0f;
        strip.v[1].pos.y = 240.0f;
        strip.color = c_a;
        if (frame < 0xC) {
            GXColor a_in_col;

            k = frame - 4;
            ease = 1.0f + (f32)cos(3.1415927f * (90.0f + 11.25f * (f32)k) / 180.0f);
            a_in_col = c_a_in;
            a_in_col.a = k * 16;
            strip.color = a_in_col;
            edge = -(213.0f * ease) - 320.0f;
            strip.v[0].pos.x = edge;
            strip.v[1].pos.x = 213.0f + edge;
        }
        if (frame >= 0x20) {
            GXColor a_out_col;

            k = frame - 0x20;
            ease = 1.0f + (f32)cos(3.1415927f * (180.0f + 5.625f * (f32)k) / 180.0f);
            a_out_col = c_a_out;
            a_out_col.a = (0x10 - k) * 8;
            strip.color = a_out_col;
            edge = -(480.0f * ease) - 240.0f;
            strip.v[0].pos.y = edge;
            strip.v[1].pos.y = 480.0f + edge;
        }
        gfx_submit(&strip.hdr, ot, 0);
    }
    if (frame >= 0xC) {
        strip.v[0].uv = uv_b0;
        strip.v[1].uv = uv_b1;
        strip.v[0].pos.x = -106.5f;
        strip.v[1].pos.x = 106.5f;
        strip.v[0].pos.y = -240.0f;
        strip.v[1].pos.y = 240.0f;
        strip.color = c_b;
        if (frame < 0x14) {
            GXColor b_in_col;

            k = frame - 0xC;
            ease = 1.0f + (f32)cos(3.1415927f * (90.0f + 11.25f * (f32)k) / 180.0f);
            b_in_col = c_b_in;
            b_in_col.a = k * 16;
            strip.color = b_in_col;
            edge = (213.0f - 213.0f * ease) - 320.0f;
            strip.v[0].pos.x = edge;
            strip.v[1].pos.x = 213.0f + edge;
        }
        if (frame >= 0x20) {
            GXColor b_out_col;

            k = frame - 0x20;
            ease = 1.0f + (f32)cos(3.1415927f * (180.0f + 5.625f * (f32)k) / 180.0f);
            b_out_col = c_b_out;
            b_out_col.a = (0x10 - k) * 8;
            edge = 480.0f * ease - 240.0f;
            strip.color = b_out_col;
            strip.v[0].pos.y = edge;
            strip.v[1].pos.y = 480.0f + edge;
        }
        gfx_submit(&strip.hdr, ot, 2);
    }
    if (frame >= 0x14) {
        strip.v[0].uv = uv_c0;
        strip.v[1].uv = uv_c1;
        strip.v[1].pos.x = 320.0f;
        strip.v[0].pos.x = 106.0f;
        strip.v[0].pos.y = -240.0f;
        strip.v[1].pos.y = 240.0f;
        if (frame < 0x1C) {
            GXColor c_in_col;

            k = frame - 0x14;
            ease = 1.0f + (f32)cos(3.1415927f * (90.0f + 11.25f * (f32)k) / 180.0f);
            c_in_col = c_c_in;
            c_in_col.a = k * 16;
            strip.color = c_in_col;
            edge = (416.0f - 213.0f * ease) - 320.0f;
            strip.v[0].pos.x = edge;
            strip.v[1].pos.x = 213.0f + edge;
        }
        if (frame >= 0x20) {
            GXColor c_out_col;

            k = frame - 0x20;
            ease = 1.0f + (f32)cos(3.1415927f * (180.0f + 5.625f * (f32)k) / 180.0f);
            c_out_col = c_c_out;
            c_out_col.a = (0x10 - k) * 8;
            strip.color = c_out_col;
            edge = -(480.0f * ease) - 240.0f;
            strip.v[0].pos.y = edge;
            strip.v[1].pos.y = 480.0f + edge;
        }
        gfx_submit(&strip.hdr, ot, 4);
    }
    alpha = 0x80;
    if (frame < 4) {
        alpha = frame << 5;
    }
    if (frame >= 0x20) {
        alpha = (0x30 - frame) * 8;
    }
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
    q.q.v[1].color = q.q.v[2].color = c_q1_in;
    q.q.v[0].color = q.q.v[3].color = c_q1_out;
    q.q.v[0].pos.y = q.q.v[1].pos.y = -240.0f;
    q.q.v[2].pos.y = q.q.v[3].pos.y = 240.0f;
    q.q.v[0].pos.z = q.q.v[1].pos.z = q.q.v[2].pos.z = q.q.v[3].pos.z = 633.0f;
    q.q.v[0].uv = q1uv0;
    q.q.v[1].uv = q1uv1;
    q.q.v[2].uv = q1uv2;
    q.q.v[3].uv = q1uv3;
    q.q.v[0].pos.x = q.q.v[3].pos.x = -320.0f;
    q.q.v[1].pos.x = q.q.v[2].pos.x = -107.0f;
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = alpha;
    gfx_submit(&q.q.hdr, ot, 1);
    q.q.v[1].color = q.q.v[2].color = c_q2_in;
    q.q.v[0].color = q.q.v[3].color = c_q2_out;
    q.q.v[0].uv = q2uv0;
    q.q.v[1].uv = q2uv1;
    q.q.v[2].uv = q2uv2;
    q.q.v[3].uv = q2uv3;
    q.q.v[0].pos.x = q.q.v[3].pos.x = -107.0f;
    q.q.v[1].pos.x = q.q.v[2].pos.x = 106.0f;
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = alpha;
    gfx_submit(&q.q.hdr, ot, 3);
    q.q.v[1].color = q.q.v[2].color = c_q3_in;
    q.q.v[0].color = q.q.v[3].color = c_q3_out;
    q.q.v[0].uv = q3uv0;
    q.q.v[1].uv = q3uv1;
    q.q.v[2].uv = q3uv2;
    q.q.v[3].uv = q3uv3;
    q.q.v[0].pos.x = q.q.v[3].pos.x = 106.0f;
    q.q.v[1].pos.x = q.q.v[2].pos.x = 320.0f;
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = alpha;
    gfx_submit(&q.q.hdr, ot, 5);
}

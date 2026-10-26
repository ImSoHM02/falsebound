/*
 * The opening of effect z168, drawn in screen space for its first 0x30 frames (`frame` counts from 0): the screen
 * picture of texture slot 3 (fx_hrp_portrait_draw) is cut into three vertical strips that swing in one after another
 * from the left (frames 4, 12 and 20, eight frames each, as 213 * (1 + cos(90 + 11.25 k))) and drop off the bottom
 * or top from frame 32 (480 * (1 + cos(180 + 5.625 k))); behind them a black screen fades out over frames 28..43, and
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
    FxRect1C r;
    FxQuadC fq;
    FxQuadT q;
    GameTexBuf* tex;
    f32 t;
    f32 x;
    s32 k;
    u8 a;

    fq.hdr.flags = 6;
    fq.hdr.tag = 0x48;
    fq.hdr.count_m1 = 3;
    fq.hdr.tex_layers = 0;
    fq.hdr.vtx_prog = 0x9999Bull;
    fq.hdr.next = NULL;
    prim_set_blend_mode(&fq.hdr, 1);
    prim_set_mtx(&fq.hdr, 2);
    fq.hdr.flags |= 0x40000;
    fq.pos[0].x = fq.pos[3].x = -320.0f;
    fq.pos[1].x = fq.pos[2].x = 320.0f;
    fq.pos[0].z = fq.pos[1].z = fq.pos[2].z = fq.pos[3].z = 633.0f;
    fq.pos[0].y = fq.pos[1].y = -240.0f;
    fq.pos[2].y = fq.pos[3].y = 240.0f;
    tex = (GameTexBuf*)fx_tex_slot_get(3);
    r.hdr.flags = 0x807;
    r.hdr.tag = 0x48;
    r.hdr.count_m1 = 1;
    r.hdr.tex_layers = 0;
    r.hdr.vtx_prog = 0x9D9DBull;
    r.hdr.next = NULL;
    r.hdr.flags |= 0x40000;
    prim_set_tex_keep_mode(&r.hdr, tex, 0);
    prim_set_blend_mode(&r.hdr, 0);
    prim_set_mtx(&r.hdr, 2);
    r.v[1].pos.z = 633.0f;
    r.color = c_strip;
    r.v[0].pos.z = 633.0f;
    if (frame > 0x30) {
        return;
    }
    if (frame >= 0x1C && frame < 0x2C) {
        GXColor c0 = c_black;

        c0.a = (0x2C - frame) * 8;
        fq.color = c0;
        gfx_submit(&fq.hdr, ot, 0);
    }
    if (frame >= 4) {
        r.v[0].uv = uv_a0;
        r.v[1].uv = uv_a1;
        r.v[0].pos.x = -320.0f;
        r.v[1].pos.x = -107.0f;
        r.v[0].pos.y = -240.0f;
        r.v[1].pos.y = 240.0f;
        r.color = c_a;
        if (frame < 0xC) {
            GXColor c1;

            k = frame - 4;
            t = 1.0f + (f32)cos(3.1415927f * (90.0f + 11.25f * (f32)k) / 180.0f);
            c1 = c_a_in;
            c1.a = k * 16;
            r.color = c1;
            x = -(213.0f * t) - 320.0f;
            r.v[0].pos.x = x;
            r.v[1].pos.x = 213.0f + x;
        }
        if (frame >= 0x20) {
            GXColor c2;

            k = frame - 0x20;
            t = 1.0f + (f32)cos(3.1415927f * (180.0f + 5.625f * (f32)k) / 180.0f);
            c2 = c_a_out;
            c2.a = (0x10 - k) * 8;
            r.color = c2;
            x = -(480.0f * t) - 240.0f;
            r.v[0].pos.y = x;
            r.v[1].pos.y = 480.0f + x;
        }
        gfx_submit(&r.hdr, ot, 0);
    }
    if (frame >= 0xC) {
        r.v[0].uv = uv_b0;
        r.v[1].uv = uv_b1;
        r.v[0].pos.x = -106.5f;
        r.v[1].pos.x = 106.5f;
        r.v[0].pos.y = -240.0f;
        r.v[1].pos.y = 240.0f;
        r.color = c_b;
        if (frame < 0x14) {
            GXColor c3;

            k = frame - 0xC;
            t = 1.0f + (f32)cos(3.1415927f * (90.0f + 11.25f * (f32)k) / 180.0f);
            c3 = c_b_in;
            c3.a = k * 16;
            r.color = c3;
            x = (213.0f - 213.0f * t) - 320.0f;
            r.v[0].pos.x = x;
            r.v[1].pos.x = 213.0f + x;
        }
        if (frame >= 0x20) {
            GXColor c4;

            k = frame - 0x20;
            t = 1.0f + (f32)cos(3.1415927f * (180.0f + 5.625f * (f32)k) / 180.0f);
            c4 = c_b_out;
            c4.a = (0x10 - k) * 8;
            x = 480.0f * t - 240.0f;
            r.color = c4;
            r.v[0].pos.y = x;
            r.v[1].pos.y = 480.0f + x;
        }
        gfx_submit(&r.hdr, ot, 2);
    }
    if (frame >= 0x14) {
        r.v[0].uv = uv_c0;
        r.v[1].uv = uv_c1;
        r.v[1].pos.x = 320.0f;
        r.v[0].pos.x = 106.0f;
        r.v[0].pos.y = -240.0f;
        r.v[1].pos.y = 240.0f;
        if (frame < 0x1C) {
            GXColor c5;

            k = frame - 0x14;
            t = 1.0f + (f32)cos(3.1415927f * (90.0f + 11.25f * (f32)k) / 180.0f);
            c5 = c_c_in;
            c5.a = k * 16;
            r.color = c5;
            x = (416.0f - 213.0f * t) - 320.0f;
            r.v[0].pos.x = x;
            r.v[1].pos.x = 213.0f + x;
        }
        if (frame >= 0x20) {
            GXColor c6;

            k = frame - 0x20;
            t = 1.0f + (f32)cos(3.1415927f * (180.0f + 5.625f * (f32)k) / 180.0f);
            c6 = c_c_out;
            c6.a = (0x10 - k) * 8;
            r.color = c6;
            x = -(480.0f * t) - 240.0f;
            r.v[0].pos.y = x;
            r.v[1].pos.y = 480.0f + x;
        }
        gfx_submit(&r.hdr, ot, 4);
    }
    a = 0x80;
    if (frame < 4) {
        a = frame << 5;
    }
    if (frame >= 0x20) {
        a = (0x30 - frame) * 8;
    }
    tex = (GameTexBuf*)asset_get_image(4, 0, 0x3E);
    q.q.hdr.flags = 0x886;
    q.q.hdr.tag = 0x78;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 2);
    q.q.hdr.flags |= 0x40000;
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
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = a;
    gfx_submit(&q.q.hdr, ot, 1);
    q.q.v[1].color = q.q.v[2].color = c_q2_in;
    q.q.v[0].color = q.q.v[3].color = c_q2_out;
    q.q.v[0].uv = q2uv0;
    q.q.v[1].uv = q2uv1;
    q.q.v[2].uv = q2uv2;
    q.q.v[3].uv = q2uv3;
    q.q.v[0].pos.x = q.q.v[3].pos.x = -107.0f;
    q.q.v[1].pos.x = q.q.v[2].pos.x = 106.0f;
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = a;
    gfx_submit(&q.q.hdr, ot, 3);
    q.q.v[1].color = q.q.v[2].color = c_q3_in;
    q.q.v[0].color = q.q.v[3].color = c_q3_out;
    q.q.v[0].uv = q3uv0;
    q.q.v[1].uv = q3uv1;
    q.q.v[2].uv = q3uv2;
    q.q.v[3].uv = q3uv3;
    q.q.v[0].pos.x = q.q.v[3].pos.x = 106.0f;
    q.q.v[1].pos.x = q.q.v[2].pos.x = 320.0f;
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = a;
    gfx_submit(&q.q.hdr, ot, 5);
}

/*
 * The opening of effect z008, drawn in screen space for its first 0x24 frames (`frame` counts from 0): the screen
 * picture of texture slot 3 is cut into an upper and a lower half that slide apart sideways (the upper half to the
 * right, the lower to the left, by 640 * (1 + cos(90 + 5.625 k)) with k running 0..16, held for four frames, then
 * back) and come together again; behind them a black screen fades out over frames 16..31, and two shaded bands of
 * texture 0x3E are laid over the halves (blue towards the middle of the upper half, red towards the bottom of the lower). The halves and bands fade in
 * over the first 8 frames and out over the last 8.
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
    FxRect1C r;
    FxQuadC fq;
    FxQuadT q;
    GXColor c0;
    GXColor c1;
    GXColor c2;
    GameTexBuf* tex;
    f32 w;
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
    r.color = c_half;
    r.v[0].pos.z = 633.0f;
    if (frame > 0x24) {
        return;
    }
    if (frame >= 0x10 && frame < 0x20) {
        c0 = c_black;
        c0.a = (0x20 - frame) * 8;
        fq.color = c0;
        gfx_submit(&fq.hdr, ot, 0);
    }
    a = 0x80;
    if (frame < 8) {
        a = frame * 16;
    }
    if (frame >= 0x1C) {
        a = (0x24 - frame) * 16;
    }
    k = 0x10;
    if (frame < 0x10) {
        k = frame;
    }
    if (frame >= 0x14) {
        k = frame - 4;
    }
    w = (f32)cos(3.1415927f * (90.0f + 5.625f * (f32)k) / 180.0f);
    w = 640.0f * (1.0f + w);
    r.v[0].uv = uv_t0;
    r.v[1].uv = uv_t1;
    r.v[0].pos.y = -240.0f;
    r.v[1].pos.y = 0.0f;
    if (frame < 0x10) {
        x = w - 320.0f;
        r.v[0].pos.x = x;
        r.v[1].pos.x = 640.0f + x;
    } else {
        x = -w - 320.0f;
        r.v[0].pos.x = x;
        r.v[1].pos.x = 640.0f + x;
    }
    c1 = c_top;
    c1.a = a;
    r.color = c1;
    gfx_submit(&r.hdr, ot, 0);
    r.v[0].uv = uv_b0;
    r.v[1].uv = uv_b1;
    r.v[0].pos.y = 0.0f;
    r.v[1].pos.y = 240.0f;
    if (frame < 0x10) {
        x = -w - 320.0f;
        r.v[0].pos.x = x;
        r.v[1].pos.x = 640.0f + x;
    } else {
        x = w - 320.0f;
        r.v[0].pos.x = x;
        r.v[1].pos.x = 640.0f + x;
    }
    c2 = c_bottom;
    c2.a = a;
    r.color = c2;
    gfx_submit(&r.hdr, ot, 0);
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
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = a;
    gfx_submit(&q.q.hdr, ot, 0);
    q.q.v[2].color = q.q.v[3].color = c_light1;
    q.q.v[0].color = q.q.v[1].color = c_dark1;
    q.q.v[0].pos.y = q.q.v[1].pos.y = 0.0f;
    q.q.v[2].pos.y = q.q.v[3].pos.y = 240.0f;
    q.q.v[0].color.a = q.q.v[1].color.a = q.q.v[2].color.a = q.q.v[3].color.a = a;
    gfx_submit(&q.q.hdr, ot, 0);
}

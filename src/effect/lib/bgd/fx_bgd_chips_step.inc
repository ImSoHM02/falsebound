/*
 * Moves and draws a pool of rising chips (FxBgdChip, 0x28 bytes; z008): each chip rises by `vy` per frame, turns by
 * `spin` degrees per frame about each axis and is drawn as one textured quad of grey 0x10101080: shapes 0 and 1 are
 * slivers (a triangle with a doubled corner), 2..4 squares and 5..7 rectangles of 2 : 3; the texture is id 0x16, 0x17,
 * 0x18 in turn (shapes 0, 2, 5: 0x16; 1, 3, 6: 0x17; 4, 7: 0x18). Flag 0x01 sets the screen-copy flag. Shapes above 7
 * would keep an unset texture (the start draws 0..7 only).
 */
static s32 fx_bgd_chips_step(FxBgdChip* f, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    static const GXColor col = { 0x10, 0x10, 0x10, 0x80 };
    FxQuad1C q;
    Mtx mvp;
    Mtx view;
    Mtx m;
    Vec c[4];
    f32 depth[4];
    GameTexBuf* tex;
    GameTexBuf* t16;
    GameTexBuf* t17;
    GameTexBuf* t18;
    s32 i;
    s32 tick;
    f32 s;

    cam_copy_view_mtx(view);
    t16 = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    t17 = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    t18 = (GameTexBuf*)asset_get_image(4, 0, 0x18);
#ifdef TARGET_PC
    tex = t16;
#endif
    for (i = 0; i < count; i++) {
        if (i != 0) {
            f++;
        }
        if (f->life == 0) {
            tick = 0;
        } else if (f->delay != 0) {
            f->delay--;
            tick = 0;
        } else {
            f->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        f->pos.y = f->pos.y + f->vy;
        f->rot.x = f->rot.x + 3.1415927f * (f32)f->spin[0] / 180.0f;
        f->rot.y = f->rot.y + 3.1415927f * (f32)f->spin[1] / 180.0f;
        f->rot.z = f->rot.z + 3.1415927f * (f32)f->spin[2] / 180.0f;
        s = f->size;
        math_mtx_euler(m, &f->rot);
        math_mtx_translate_apply(m, &f->pos);
        PSMTXConcat(view, m, mvp);
        c[3].z = 0.0f;
        c[2].z = 0.0f;
        c[1].z = 0.0f;
        c[0].z = 0.0f;
        switch (f->shape) {
        case 0:
            tex = t16;
            s = s / 2.0f;
            c[0].x = 0.0f;
            c[1].x = 0.0f;
            c[2].y = s;
            c[3].y = s;
            c[0].y = -s;
            c[1].y = -s;
            c[2].x = -s;
            c[3].x = -s;
            break;
        case 1:
            tex = t17;
            s = s / 2.0f;
            c[0].x = 0.0f;
            c[1].x = 0.0f;
            c[2].y = s;
            c[3].y = s;
            c[0].y = -s;
            c[1].y = -s;
            c[2].x = -s;
            c[3].x = -s;
            break;
        case 2:
            tex = t16;
            s = s / 2.0f;
            c[3].y = s;
            c[2].y = s;
            c[1].y = -s;
            c[0].y = -s;
            c[3].x = -s;
            c[0].x = -s;
            c[2].x = s;
            c[1].x = s;
            break;
        case 3:
            tex = t17;
            s = s / 2.0f;
            c[3].y = s;
            c[2].y = s;
            c[1].y = -s;
            c[0].y = -s;
            c[3].x = -s;
            c[0].x = -s;
            c[2].x = s;
            c[1].x = s;
            break;
        case 4:
            tex = t18;
            s = s / 2.0f;
            c[3].y = s;
            c[2].y = s;
            c[1].y = -s;
            c[0].y = -s;
            c[3].x = -s;
            c[0].x = -s;
            c[2].x = s;
            c[1].x = s;
            break;
        case 5:
            tex = t16;
            c[2].x = s;
            c[3].x = -s;
            c[0].x = -s;
            c[1].x = s;
            c[1].y = -s * 1.5f;
            c[0].y = -s * 1.5f;
            c[3].y = s * 1.5f;
            c[2].y = s * 1.5f;
            break;
        case 6:
            tex = t17;
            c[2].x = s;
            c[3].x = -s;
            c[0].x = -s;
            c[1].x = s;
            c[1].y = -s * 1.5f;
            c[0].y = -s * 1.5f;
            c[3].y = s * 1.5f;
            c[2].y = s * 1.5f;
            break;
        case 7:
            tex = t18;
            c[2].x = s;
            c[3].x = -s;
            c[0].x = -s;
            c[1].x = s;
            c[1].y = -s * 1.5f;
            c[0].y = -s * 1.5f;
            c[3].y = s * 1.5f;
            c[2].y = s * 1.5f;
            break;
        }
        q.hdr.flags = 0x806;
        q.hdr.tag = 0x70;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        prim_set_blend_mode(&q.hdr, 0);
        prim_set_mtx(&q.hdr, 1);
        if (f->flags & 1) {
            q.hdr.flags |= 0x40000;
        }
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 1, 1);
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        q.color = col;
        if (math_prim_to_view(c, mvp, &q.hdr, depth) != 0) {
            gfx_submit(&q.hdr, ot, 1);
        }
    }
    return 1;
}

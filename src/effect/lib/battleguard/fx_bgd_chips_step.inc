/*
 * Moves and draws a pool of rising chips (FxBgdChip, 0x28 bytes; z008): each chip rises by `vy` per frame, turns by
 * `spin` degrees per frame about each axis and is drawn as one textured quad of grey 0x10101080: shapes 0 and 1 are
 * slivers (a triangle with a doubled corner), 2..4 squares and 5..7 rectangles of 2 : 3. The texture is id 0x16, 0x17,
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
    Vec corner[4];
    f32 depth[4];
    GameTexBuf* texs[3];
    s32 i;
    s32 tick;
    GameTexBuf* tex;
    f32 extent;

    cam_copy_view_mtx(view);
    texs[0] = (GameTexBuf*)asset_get_image(4, 0, 0x16);
    texs[1] = (GameTexBuf*)asset_get_image(4, 0, 0x17);
    texs[2] = (GameTexBuf*)asset_get_image(4, 0, 0x18);
#ifdef TARGET_PC
    tex = texs[0];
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
        extent = f->size;
        math_mtx_euler(m, &f->rot);
        math_mtx_translate_apply(m, &f->pos);
        PSMTXConcat(view, m, mvp);
        corner[3].z = 0.0f;
        corner[2].z = 0.0f;
        corner[1].z = 0.0f;
        corner[0].z = 0.0f;
        switch (f->shape) {
        case 0:
            tex = texs[0];
            extent = extent / 2.0f;
            corner[0].x = 0.0f;
            corner[1].x = 0.0f;
            corner[2].y = extent;
            corner[3].y = extent;
            corner[0].y = -extent;
            corner[1].y = -extent;
            corner[2].x = -extent;
            corner[3].x = -extent;
            break;
        case 1:
            tex = texs[1];
            extent = extent / 2.0f;
            corner[0].x = 0.0f;
            corner[1].x = 0.0f;
            corner[2].y = extent;
            corner[3].y = extent;
            corner[0].y = -extent;
            corner[1].y = -extent;
            corner[2].x = -extent;
            corner[3].x = -extent;
            break;
        case 2:
            tex = texs[0];
            extent = extent / 2.0f;
            corner[3].y = extent;
            corner[2].y = extent;
            corner[1].y = -extent;
            corner[0].y = -extent;
            corner[3].x = -extent;
            corner[0].x = -extent;
            corner[2].x = extent;
            corner[1].x = extent;
            break;
        case 3:
            tex = texs[1];
            extent = extent / 2.0f;
            corner[3].y = extent;
            corner[2].y = extent;
            corner[1].y = -extent;
            corner[0].y = -extent;
            corner[3].x = -extent;
            corner[0].x = -extent;
            corner[2].x = extent;
            corner[1].x = extent;
            break;
        case 4:
            tex = texs[2];
            extent = extent / 2.0f;
            corner[3].y = extent;
            corner[2].y = extent;
            corner[1].y = -extent;
            corner[0].y = -extent;
            corner[3].x = -extent;
            corner[0].x = -extent;
            corner[2].x = extent;
            corner[1].x = extent;
            break;
        case 5:
            tex = texs[0];
            corner[2].x = extent;
            corner[3].x = -extent;
            corner[0].x = -extent;
            corner[1].x = extent;
            corner[0].y = corner[1].y = -extent * 1.5f;
            corner[2].y = corner[3].y = extent * 1.5f;
            break;
        case 6:
            tex = texs[1];
            corner[2].x = extent;
            corner[3].x = -extent;
            corner[0].x = -extent;
            corner[1].x = extent;
            corner[0].y = corner[1].y = -extent * 1.5f;
            corner[2].y = corner[3].y = extent * 1.5f;
            break;
        case 7:
            tex = texs[2];
            corner[2].x = extent;
            corner[3].x = -extent;
            corner[0].x = -extent;
            corner[1].x = extent;
            corner[0].y = corner[1].y = -extent * 1.5f;
            corner[2].y = corner[3].y = extent * 1.5f;
            break;
        }
        q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        q.hdr.next = NULL;
        prim_set_blend_mode(&q.hdr, 0);
        prim_set_mtx(&q.hdr, 1);
        if (f->flags & 1) {
            q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 1, 1);
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        q.color = col;
        if (math_prim_to_view(corner, mvp, &q.hdr, depth) != 0) {
            gfx_submit(&q.hdr, ot, 1);
        }
    }
    return 1;
}

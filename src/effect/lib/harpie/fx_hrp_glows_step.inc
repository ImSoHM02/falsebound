/*
 * Moves and draws a pool of glows (FxHrpGlow, 0x14 bytes; z168): a camera-facing square of texture 0x3F at `pos`
 * whose half size grows from 0 to `size` over the first half of the life and shrinks back over the second. Grey
 * 0x80808080, faded over the last 16 frames unless flag 0x40 is set. Flag 0x80 sorts at priority 0.
 */
static s32 fx_hrp_glows_step(FxHrpGlow* e, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    static const GXColor col = { 0x80, 0x80, 0x80, 0x80 };
    FxQuad1C q;
    Mtx model_view;
    Mtx view;
    Mtx m;
    Vec corner[4];
    f32 depth[4];
    s32 i;
    s32 age;
    s32 tick;
    GameTexBuf* tex;
    f32 half;
    f32 grow_k;

    cam_copy_view_mtx(view);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0x3F);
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
        grow_k = 2.0f * e->size / (f32)e->life_max;
        if (age < e->life_max / 2) {
            half = grow_k * (f32)age;
        } else {
            half = grow_k * (f32)e->life;
        }
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->pos);
        PSMTXConcat(view, m, model_view);
        q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        q.hdr.next = NULL;
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 1, 1);
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        q.color = col;
        if (!(e->flags & 0x40) && e->life < 0x10) {
            q.color.a = e->life * 8;
        }
        corner[0].x = corner[3].x = -half;
        corner[1].x = corner[2].x = half;
        corner[0].y = corner[1].y = half;
        corner[2].y = corner[3].y = -half;
        corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
        if (math_prim_to_view(corner, model_view, &q.hdr, depth) != 0) {
            if (e->flags & 0x80) {
                gfx_submit(&q.hdr, ot, 0);
            } else {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

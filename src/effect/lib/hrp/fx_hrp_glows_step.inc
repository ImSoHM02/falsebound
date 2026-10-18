/*
 * Moves and draws a pool of glows (FxHrpGlow, 0x14 bytes; z168): a camera-facing square of texture 0x3F at `pos`
 * whose half size grows from 0 to `size` over the first half of the life and shrinks back over the second; grey
 * 0x80808080, faded over the last 16 frames unless flag 0x40 is set; flag 0x80 sorts at priority 0.
 */
static s32 fx_hrp_glows_step(FxHrpGlow* e, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    static const GXColor col = { 0x80, 0x80, 0x80, 0x80 };
    FxQuad1C q;
    Mtx mm;
    Mtx view;
    Mtx m;
    Vec c[4];
    f32 depth[4];
    GameTexBuf* tex;
    s32 i;
    s32 tick;
    s32 age;
    f32 r;
    f32 s;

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
        s = 2.0f * e->size / (f32)e->life_max;
        if (age < e->life_max / 2) {
            r = s * (f32)age;
        } else {
            r = s * (f32)e->life;
        }
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->pos);
        PSMTXConcat(view, m, mm);
        q.hdr.flags = 0x806;
        q.hdr.tag = 0x70;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 1, 1);
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        q.color = col;
        q.hdr.flags |= 0x40000;
        if (!(e->flags & 0x40) && e->life < 0x10) {
            q.color.a = e->life * 8;
        }
        c[0].x = -r;
        c[0].y = r;
        c[0].z = 0.0f;
        c[1].x = r;
        c[1].y = r;
        c[1].z = 0.0f;
        c[2].x = r;
        c[2].y = -r;
        c[2].z = 0.0f;
        c[3].x = -r;
        c[3].y = -r;
        c[3].z = 0.0f;
        if (math_prim_to_view(c, mm, &q.hdr, depth) != 0) {
            if (e->flags & 0x80) {
                gfx_submit(&q.hdr, ot, 0);
            } else {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

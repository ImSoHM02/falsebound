/*
 * Moves and draws a pool of turning tiles (FxB177Tile, 0x34 bytes; b177): during the first `move` frames a tile moves
 * by vel * (1 + cos(180 * age / move)) / 2 per frame (easing to a stop), it grows by `dsize` and turns by `dang`
 * degrees per frame. It is drawn as a camera-facing square at `pos` with corners at 2 * size and angles ang, ang + 90,
 * ang + 180, ang + 270. Flag 0x01 selects texture 0 with blend mode 1 (else texture 0x3A, mode 0), 0x02 sets the
 * screen-copy flag, 0x40 keeps the alpha (else it fades over the last 16 frames), 0x80 sorts at priority 1.
 */
static s32 fx_b177_tiles_step(FxB177Tile* e, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    FxQuad1C q;
    Mtx model_view;
    Mtx view;
    Mtx m;
    Vec corner[4];
    f32 depth[4];
    GameTexBuf* tex;
    s32 i;
    s32 tick;
    s32 age;
    f32 ease;
    f32 ang;
    f32 rad;

    cam_copy_view_mtx(view);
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
        if (age < e->move) {
            ease = (f32)cos(3.1415927f * (180.0f / (f32)e->move * (f32)age) / 180.0f);
            ease = 0.5f * (1.0f + ease);
            e->pos.x = e->pos.x + e->vel.x * ease;
            e->pos.y = e->pos.y + e->vel.y * ease;
            e->pos.z = e->pos.z + e->vel.z * ease;
        }
        e->size = e->size + e->dsize;
        e->ang = e->ang + e->dang;
        cam_get_billboard_mtx(m);
        math_mtx_translate_apply(m, &e->pos);
        PSMTXConcat(view, m, model_view);
        q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        q.hdr.next = NULL;
        if (e->flags & 1) {
            tex = (GameTexBuf*)asset_get_image(4, 0, 0);
            prim_set_blend_mode(&q.hdr, 1);
        } else {
            tex = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
            prim_set_blend_mode(&q.hdr, 0);
        }
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 1, 1);
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        prim_set_mtx(&q.hdr, 1);
        if (e->flags & 2) {
            q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        q.color = e->color;
        if (!(e->flags & 0x40) && e->life < 0x10) {
            q.color.a = (e->color.a >> 4) * e->life;
        }
        ang = e->ang;
        corner[0].x = 2.0f * e->size * (f32)cos(3.1415927f * ang / 180.0f);
        corner[0].y = 2.0f * e->size * (f32)sin(3.1415927f * ang / 180.0f);
        rad = 3.1415927f * (90.0f + ang) / 180.0f;
        corner[1].x = 2.0f * e->size * (f32)cos(rad);
        corner[1].y = 2.0f * e->size * (f32)sin(rad);
        rad = 3.1415927f * (180.0f + ang) / 180.0f;
        corner[2].x = 2.0f * e->size * (f32)cos(rad);
        corner[2].y = 2.0f * e->size * (f32)sin(rad);
        rad = 3.1415927f * (270.0f + ang) / 180.0f;
        corner[3].x = 2.0f * e->size * (f32)cos(rad);
        corner[3].y = 2.0f * e->size * (f32)sin(rad);
        corner[3].z = 0.0f;
        corner[2].z = 0.0f;
        corner[1].z = 0.0f;
        corner[0].z = 0.0f;
        if (math_prim_to_view(corner, model_view, &q.hdr, depth) != 0) {
            if (e->flags & 0x80) {
                gfx_submit(&q.hdr, ot, 1);
            } else {
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

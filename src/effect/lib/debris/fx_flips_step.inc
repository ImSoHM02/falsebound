/*
 * Moves and draws a pool of flip-book sprites (FxFlip, 0x30 bytes): the position advances by the velocity (flag 0x08:
 * scaled by a cosine wave over the sprite's life), the ground (y < 0) stops it, kills it (flag 0x02) or bounces it
 * with 0.7 (flag 0x01), and the quad (a fixed texture, size growing by `dsize`) shows one of four cells of a 4 x 2
 * atlas chosen by the age modulo 4. The alpha ramps out over the last 4 frames unless flag 0x40 is set; flag 0x04
 * halves it on odd lives; flag bits 4..5 rotate the corners.
 */
static s32 fx_flips_step(FxFlip* f, GfxOT* ot, s32 count)
{
    static const GfxUV a0 = { 0.0f, 0.0f };
    static const GfxUV a1 = { 0.25f, 0.0f };
    static const GfxUV a2 = { 0.25f, 0.5f };
    static const GfxUV a3 = { 0.0f, 0.5f };
    static const GfxUV b0 = { 0.25f, 0.0f };
    static const GfxUV b1 = { 0.5f, 0.0f };
    static const GfxUV b2 = { 0.5f, 0.5f };
    static const GfxUV b3 = { 0.25f, 0.5f };
    static const GfxUV c0 = { 0.5f, 0.0f };
    static const GfxUV c1 = { 0.75f, 0.0f };
    static const GfxUV c2 = { 0.75f, 0.5f };
    static const GfxUV c3 = { 0.5f, 0.5f };
    static const GfxUV d0 = { 0.75f, 0.0f };
    static const GfxUV d1 = { 1.0f, 0.0f };
    static const GfxUV d2 = { 1.0f, 0.5f };
    static const GfxUV d3 = { 0.75f, 0.5f };
    FxQuad1C quad;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec corners[4];
    Vec t;
    f32 depth[4];
    Vec t3;
    Vec t1;
    Vec t0;
    s32 i;
    GameTexBuf* tex;
    s32 tick;
    s32 age;
    f32 sz;
    f32 k;
    f32 ease;
    f32 wave_cos;

    cam_copy_view_mtx(view);
    tex = (GameTexBuf*)asset_get_image(4, 0, 0x37);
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
        f->vel.y = f->vel.y + f->accel;
        if (f->flags & 8) {
            k = 180.0f / (f32)f->life_max;
            wave_cos = cos(3.14159274f * (k * (f32)(f->life_max - f->life)) / 180.0f);
            ease = 0.5f * (f->wave + wave_cos);
            f->pos.x = f->pos.x + f->vel.x * ease;
            f->pos.y = f->pos.y + f->vel.y * ease;
            f->pos.z = f->pos.z + f->vel.z * ease;
        } else {
            f->pos.x = f->pos.x + f->vel.x;
            f->pos.y = f->pos.y + f->vel.y;
            f->pos.z = f->pos.z + f->vel.z;
        }
        if (f->pos.y < 0.0f) {
            f->pos.y = 0.0f;
            if (f->flags & 2) {
                f->life = 0;
            }
            if (f->flags & 1) {
                f->vel.y = -(0.7f * f->vel.y);
            }
        }
        sz = f->size;
        f->size = sz + f->dsize;
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &f->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        age = f->life_max - f->life;
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        quad.hdr.count_m1 = 3;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        prim_set_mtx(&quad.hdr, 1);
        quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        prim_set_blend_mode(&quad.hdr, 1);
        prim_set_tex(&quad.hdr, tex, 0, 0, 0, 1, 1);
        switch (age & 3) {
        case 0:
            quad.v[0].uv = a0;
            quad.v[1].uv = a1;
            quad.v[2].uv = a2;
            quad.v[3].uv = a3;
            break;
        case 1:
            quad.v[0].uv = b0;
            quad.v[1].uv = b1;
            quad.v[2].uv = b2;
            quad.v[3].uv = b3;
            break;
        case 2:
            quad.v[0].uv = c0;
            quad.v[1].uv = c1;
            quad.v[2].uv = c2;
            quad.v[3].uv = c3;
            break;
        case 3:
            quad.v[0].uv = d0;
            quad.v[1].uv = d1;
            quad.v[2].uv = d2;
            quad.v[3].uv = d3;
            break;
        }
        quad.color = f->color;
        if (!(f->flags & 0x40)) {
            if (f->life < 4) {
                quad.color.a = (f->color.a >> 2) * f->life;
            }
        }
        if ((f->flags & 4) && (f->life & 1)) {
            quad.color.a = f->color.a >> 1;
        }
        sz = f->size;
        corners[1].x = corners[2].x = sz;
        corners[0].x = corners[3].x = -sz;
        corners[0].y = corners[1].y = sz;
        corners[2].y = corners[3].y = -sz;
        corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0.0f;
        if (math_prim_to_view(corners, model_view, &quad.hdr, depth) != 0) {
            switch ((f->flags >> 4) & 3) {
            case 1:
                t = quad.v[3].pos;
                quad.v[3].pos = quad.v[2].pos;
                quad.v[2].pos = quad.v[1].pos;
                quad.v[1].pos = quad.v[0].pos;
                quad.v[0].pos = t;
                break;
            case 2:
                t0 = quad.v[0].pos;
                quad.v[0].pos = quad.v[2].pos;
                quad.v[2].pos = t0;
                t1 = quad.v[1].pos;
                quad.v[1].pos = quad.v[3].pos;
                quad.v[3].pos = t1;
                break;
            case 3:
                t3 = quad.v[0].pos;
                quad.v[0].pos = quad.v[1].pos;
                quad.v[1].pos = quad.v[2].pos;
                quad.v[2].pos = quad.v[3].pos;
                quad.v[3].pos = t3;
                break;
            }
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}

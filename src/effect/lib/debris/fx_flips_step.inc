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
    FxQuad1C q;
    Mtx mm;
    Mtx view;
    Mtx cam;
    Vec c[4];
    f32 depth;
    GameTexBuf* tex;
    s32 i;
    s32 tick;
    f32 sz;
    f32 k;
    f32 w;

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
            w = 0.5f * (f->wave + (f32)cos(3.14159274f * (k * (f32)(f->life_max - f->life)) / 180.0f));
            f->pos.x = f->pos.x + f->vel.x * w;
            f->pos.y = f->pos.y + f->vel.y * w;
            f->pos.z = f->pos.z + f->vel.z * w;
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
        cam_get_billboard_mtx(cam);
        math_mtx_translate_apply(cam, &f->pos);
        PSMTXConcat(view, cam, mm);
        q.hdr.flags = 0x806;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x70;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        prim_set_mtx(&q.hdr, 1);
        q.hdr.flags |= 0x40000;
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 1, 1);
        switch ((f->life_max - f->life) & 3) {
        case 0:
            q.v[0].uv = a0;
            q.v[1].uv = a1;
            q.v[2].uv = a2;
            q.v[3].uv = a3;
            break;
        case 1:
            q.v[0].uv = b0;
            q.v[1].uv = b1;
            q.v[2].uv = b2;
            q.v[3].uv = b3;
            break;
        case 2:
            q.v[0].uv = c0;
            q.v[1].uv = c1;
            q.v[2].uv = c2;
            q.v[3].uv = c3;
            break;
        case 3:
            q.v[0].uv = d0;
            q.v[1].uv = d1;
            q.v[2].uv = d2;
            q.v[3].uv = d3;
            break;
        }
        q.color = f->color;
        if (!(f->flags & 0x40)) {
            if (f->life < 4) {
                q.color.a = (f->color.a >> 2) * f->life;
            }
        }
        if ((f->flags & 4) && (f->life & 1)) {
            q.color.a = f->color.a >> 1;
        }
        sz = f->size;
        c[0].x = -sz;
        c[0].y = sz;
        c[0].z = 0.0f;
        c[1].x = sz;
        c[1].y = sz;
        c[1].z = 0.0f;
        c[2].x = sz;
        c[2].y = -sz;
        c[2].z = 0.0f;
        c[3].x = -sz;
        c[3].y = -sz;
        c[3].z = 0.0f;
        if (math_prim_to_view(c, mm, &q.hdr, &depth) != 0) {
            switch ((f->flags >> 4) & 3) {
            case 1: {
                Vec t = q.v[3].pos;
                q.v[3].pos = q.v[2].pos;
                q.v[2].pos = q.v[1].pos;
                q.v[1].pos = q.v[0].pos;
                q.v[0].pos = t;
                break;
            }
            case 2: {
                Vec t0 = q.v[0].pos;
                Vec t1 = q.v[1].pos;
                q.v[0].pos = q.v[2].pos;
                q.v[2].pos = t0;
                q.v[1].pos = q.v[3].pos;
                q.v[3].pos = t1;
                break;
            }
            case 3: {
                Vec t = q.v[0].pos;
                q.v[0].pos = q.v[1].pos;
                q.v[1].pos = q.v[2].pos;
                q.v[2].pos = q.v[3].pos;
                q.v[3].pos = t;
                break;
            }
            }
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
    return 1;
}

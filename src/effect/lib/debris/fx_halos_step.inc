/*
 * Moves and draws a pool of turning diamonds (FxHalo, 0x20 bytes): a
 * camera-facing quad whose corners sit on a circle of radius `r` at the angles
 * a, a + 90, a + 180 and a + 270 degrees; `r` and `a` change by their rates
 * every frame. Flag 0x01 draws it with additive grey that ramps in and out over
 * 8 frames (scale 6); otherwise it is the plain texture, tinted by flags 0x02 /
 * 0x04, fading its alpha (and, for the tints, its green) in and out over 8
 * frames. Flag bits 4..5 rotate the corners.
 */
static s32 fx_halos_step(FxHalo* h, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 1.0f, 0.0f };
    static const GfxUV uv2 = { 1.0f, 1.0f };
    static const GfxUV uv3 = { 0.0f, 1.0f };
    static const GXColor c_add = { 0x30, 0x30, 0x30, 0x80 };
    static const GXColor c_plain = { 0xC0, 0x60, 0x10, 0x40 };
    static const GXColor c_tint1 = { 0x40, 0x00, 0xA0, 0x40 };
    static const GXColor c_tint2 = { 0x10, 0x20, 0xC0, 0x40 };
    FxQuad1C q;
    Mtx mm;
    Mtx view;
    Mtx cam;
    Vec c[4];
    Vec t;
    f32 depth[4];
    Vec u;
    s32 i;
    s32 age;
    GameTexBuf* tex;
    s32 tick;
    s32 v;

    tex = (GameTexBuf*)asset_get_image(4, 0, 0x3A);
    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            h++;
        }
        if (h->life == 0) {
            tick = 0;
        } else if (h->delay != 0) {
            h->delay--;
            tick = 0;
        } else {
            h->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        cam_get_billboard_mtx(cam);
        math_mtx_translate_apply(cam, &h->pos);
        PSMTXConcat(view, cam, mm);
        q.hdr.flags = 0x806;
        q.hdr.tag = 0x70;
        q.hdr.count_m1 = 3;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        prim_set_mtx(&q.hdr, 1);
        q.hdr.flags |= 0x40000;
        q.v[0].uv = uv0;
        q.v[1].uv = uv1;
        q.v[2].uv = uv2;
        q.v[3].uv = uv3;
        prim_set_tex(&q.hdr, tex, 0, 0, 0, 1, 1);
        age = h->life_max - h->life;
        if (h->flags & 1) {
            prim_set_blend_mode(&q.hdr, 2);
            q.color = c_add;
            if (age < 8) {
                v = age * 6;
                q.color.b = v;
                q.color.g = v;
                q.color.r = v;
            }
            if (h->life < 8) {
                v = h->life * 6;
                q.color.b = v;
                q.color.g = v;
                q.color.r = v;
            }
        } else {
            prim_set_blend_mode(&q.hdr, 1);
            q.color = c_plain;
            if (h->flags & 2) {
                q.color = c_tint1;
            }
            if (h->flags & 4) {
                q.color = c_tint2;
            }
            if (age < 8) {
                if (h->flags & 6) {
                    q.color.g = 0x80 - age * 8;
                }
                q.color.a = (age * 8) & 0xF8;
            }
            if (h->life < 8) {
                q.color.a = (h->life * 8) & 0xF8;
            }
        }
        h->r = h->r + h->dr;
        h->ang = h->ang + h->dang;
        c[0].x = h->r * (f32)cos(3.14159274f * h->ang / 180.0f);
        c[0].y = h->r * (f32)sin(3.14159274f * h->ang / 180.0f);
        c[1].x = h->r * (f32)cos(3.14159274f * (90.0f + h->ang) / 180.0f);
        c[1].y = h->r * (f32)sin(3.14159274f * (90.0f + h->ang) / 180.0f);
        c[2].x = h->r * (f32)cos(3.14159274f * (180.0f + h->ang) / 180.0f);
        c[2].y = h->r * (f32)sin(3.14159274f * (180.0f + h->ang) / 180.0f);
        c[3].x = h->r * (f32)cos(3.14159274f * (270.0f + h->ang) / 180.0f);
        c[3].y = h->r * (f32)sin(3.14159274f * (270.0f + h->ang) / 180.0f);
        c[3].z = 0.0f;
        c[2].z = 0.0f;
        c[1].z = 0.0f;
        c[0].z = 0.0f;
        if (math_prim_to_view(c, mm, &q.hdr, depth) != 0) {
            switch ((h->flags >> 4) & 3) {
            case 1:
                t = q.v[3].pos;
                q.v[3].pos = q.v[2].pos;
                q.v[2].pos = q.v[1].pos;
                q.v[1].pos = q.v[0].pos;
                q.v[0].pos = t;
                break;
            case 2: {
                Vec t1;
                Vec t0;

                t0 = q.v[0].pos;
                q.v[0].pos = q.v[2].pos;
                q.v[2].pos = t0;
                t1 = q.v[1].pos;
                q.v[1].pos = q.v[3].pos;
                q.v[3].pos = t1;
                break;
            }
            case 3:
                u = q.v[0].pos;
                q.v[0].pos = q.v[1].pos;
                q.v[1].pos = q.v[2].pos;
                q.v[2].pos = q.v[3].pos;
                q.v[3].pos = u;
                break;
            }
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}

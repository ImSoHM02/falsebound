/*
 * Moves and draws a pool of turning diamonds (FxHalo, 0x20 bytes): a
 * camera-facing quad whose corners sit on a circle of radius `r` at the angles
 * a, a + 90, a + 180 and a + 270 degrees; `r` and `a` change by their rates
 * every frame. Flag 0x01 draws it with additive grey that ramps in and out over
 * 8 frames (scale 6). Otherwise it is the plain texture, tinted by flags 0x02 /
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
    FxQuad1C quad;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec corners[4];
    Vec t;
    f32 depth[4];
    Vec u;
    s32 i;
    s32 age;
    GameTexBuf* tex;
    s32 tick;
    s32 grey;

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
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &h->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        quad.hdr.count_m1 = 3;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        prim_set_mtx(&quad.hdr, 1);
        quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        quad.v[0].uv = uv0;
        quad.v[1].uv = uv1;
        quad.v[2].uv = uv2;
        quad.v[3].uv = uv3;
        prim_set_tex(&quad.hdr, tex, 0, 0, 0, 1, 1);
        age = h->life_max - h->life;
        if (h->flags & 1) {
            prim_set_blend_mode(&quad.hdr, 2);
            quad.color = c_add;
            if (age < 8) {
                grey = age * 6;
                quad.color.b = grey;
                quad.color.g = grey;
                quad.color.r = grey;
            }
            if (h->life < 8) {
                grey = h->life * 6;
                quad.color.b = grey;
                quad.color.g = grey;
                quad.color.r = grey;
            }
        } else {
            prim_set_blend_mode(&quad.hdr, 1);
            quad.color = c_plain;
            if (h->flags & 2) {
                quad.color = c_tint1;
            }
            if (h->flags & 4) {
                quad.color = c_tint2;
            }
            if (age < 8) {
                if (h->flags & 6) {
                    quad.color.g = 0x80 - age * 8;
                }
                quad.color.a = (age * 8) & 0xF8;
            }
            if (h->life < 8) {
                quad.color.a = (h->life * 8) & 0xF8;
            }
        }
        h->r = h->r + h->dr;
        h->ang = h->ang + h->dang;
        corners[0].x = h->r * (f32)cos(3.14159274f * h->ang / 180.0f);
        corners[0].y = h->r * (f32)sin(3.14159274f * h->ang / 180.0f);
        corners[1].x = h->r * (f32)cos(3.14159274f * (90.0f + h->ang) / 180.0f);
        corners[1].y = h->r * (f32)sin(3.14159274f * (90.0f + h->ang) / 180.0f);
        corners[2].x = h->r * (f32)cos(3.14159274f * (180.0f + h->ang) / 180.0f);
        corners[2].y = h->r * (f32)sin(3.14159274f * (180.0f + h->ang) / 180.0f);
        corners[3].x = h->r * (f32)cos(3.14159274f * (270.0f + h->ang) / 180.0f);
        corners[3].y = h->r * (f32)sin(3.14159274f * (270.0f + h->ang) / 180.0f);
        corners[3].z = 0.0f;
        corners[2].z = 0.0f;
        corners[1].z = 0.0f;
        corners[0].z = 0.0f;
        if (math_prim_to_view(corners, model_view, &quad.hdr, depth) != 0) {
            switch ((h->flags >> 4) & 3) {
            case 1:
                t = quad.v[3].pos;
                quad.v[3].pos = quad.v[2].pos;
                quad.v[2].pos = quad.v[1].pos;
                quad.v[1].pos = quad.v[0].pos;
                quad.v[0].pos = t;
                break;
            case 2: {
                Vec t1;
                Vec t0;

                t0 = quad.v[0].pos;
                quad.v[0].pos = quad.v[2].pos;
                quad.v[2].pos = t0;
                t1 = quad.v[1].pos;
                quad.v[1].pos = quad.v[3].pos;
                quad.v[3].pos = t1;
                break;
            }
            case 3:
                u = quad.v[0].pos;
                quad.v[0].pos = quad.v[1].pos;
                quad.v[1].pos = quad.v[2].pos;
                quad.v[2].pos = quad.v[3].pos;
                quad.v[3].pos = u;
                break;
            }
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}

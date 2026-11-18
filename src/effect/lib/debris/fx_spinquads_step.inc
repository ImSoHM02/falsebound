/*
 * Moves and draws a pool of growing, turning squares (FxSpinQuad, 0x24 bytes): a camera-facing quad whose
 * corners sit on a circle of radius `r` at the angles angle, angle + 90, angle + 180 and angle + 270 degrees, where
 * angle is the age times `dang`; `r` grows by `dr` every frame. Flag 0x01 repeats the texture twice each way (wrap mode
 * 2). The colour is the entry's own, its alpha fading in and out over 8 frames unless flag 0x40 is set; flag bits 4..5
 * rotate the corners.
 */
static s32 fx_spinquads_step(FxSpinQuad* s, GfxOT* ot, s32 count)
{
    static const GfxUV uv0 = { 0.0f, 0.0f };
    static const GfxUV uv1 = { 2.0f, 0.0f };
    static const GfxUV uv2 = { 2.0f, 2.0f };
    static const GfxUV uv3 = { 0.0f, 2.0f };
    static const GfxUV uw0 = { 0.0f, 0.0f };
    static const GfxUV uw1 = { 1.0f, 0.0f };
    static const GfxUV uw2 = { 1.0f, 1.0f };
    static const GfxUV uw3 = { 0.0f, 1.0f };
    FxQuad1C quad;
    Mtx model_view;
    Mtx view;
    Mtx bill_mtx;
    Vec ta;
    Vec corners[4];
    f32 depth[4];
    Vec tc;
    f32 angle;
    s32 i;
    s32 tick;
    s32 age;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            s++;
        }
        if (s->life == 0) {
            tick = 0;
        } else if (s->delay != 0) {
            s->delay--;
            tick = 0;
        } else {
            s->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        s->r = s->r + s->dr;
        cam_get_billboard_mtx(bill_mtx);
        math_mtx_translate_apply(bill_mtx, &s->pos);
        PSMTXConcat(view, bill_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
        quad.hdr.count_m1 = 3;
        quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        if (s->flags & 1) {
            prim_set_tex(&quad.hdr, s->tex, 0, 2, 2, 1, 1);
            quad.v[0].uv = uv0;
            quad.v[1].uv = uv1;
            quad.v[2].uv = uv2;
            quad.v[3].uv = uv3;
        } else {
            prim_set_tex(&quad.hdr, s->tex, 0, 0, 0, 1, 1);
            quad.v[0].uv = uw0;
            quad.v[1].uv = uw1;
            quad.v[2].uv = uw2;
            quad.v[3].uv = uw3;
        }
        prim_set_blend_mode(&quad.hdr, 1);
        prim_set_mtx(&quad.hdr, 1);
        quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        quad.color = s->color;
        age = s->life_max - s->life;
        if (!(s->flags & 0x40)) {
            if (age < 8) {
                quad.color.a = (s->color.a >> 3) * age;
            }
            if (s->life < 8) {
                quad.color.a = (s->color.a >> 3) * s->life;
            }
        }
        angle = (f32)age * s->dang;
        corners[0].x = s->r * (f32)cos(3.14159274f * angle / 180.0f);
        corners[0].y = s->r * (f32)sin(3.14159274f * angle / 180.0f);
        corners[1].x = s->r * (f32)cos(3.14159274f * (90.0f + angle) / 180.0f);
        corners[1].y = s->r * (f32)sin(3.14159274f * (90.0f + angle) / 180.0f);
        corners[2].x = s->r * (f32)cos(3.14159274f * (180.0f + angle) / 180.0f);
        corners[2].y = s->r * (f32)sin(3.14159274f * (180.0f + angle) / 180.0f);
        corners[3].x = s->r * (f32)cos(3.14159274f * (270.0f + angle) / 180.0f);
        corners[3].y = s->r * (f32)sin(3.14159274f * (270.0f + angle) / 180.0f);
        corners[3].z = 0.0f;
        corners[2].z = 0.0f;
        corners[1].z = 0.0f;
        corners[0].z = 0.0f;
        if (math_prim_to_view(corners, model_view, &quad.hdr, depth) != 0) {
            switch ((s->flags >> 4) & 3) {
            case 1: {
                ta = quad.v[3].pos;
                quad.v[3].pos = quad.v[2].pos;
                quad.v[2].pos = quad.v[1].pos;
                quad.v[1].pos = quad.v[0].pos;
                quad.v[0].pos = ta;
                break;
            }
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
            case 3: {
                tc = quad.v[0].pos;
                quad.v[0].pos = quad.v[1].pos;
                quad.v[1].pos = quad.v[2].pos;
                quad.v[2].pos = quad.v[3].pos;
                quad.v[3].pos = tc;
                break;
            }
            }
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}

/*
 * Moves and draws a pool of growing, turning squares (FxSpinQuad, 0x24 bytes): a camera-facing quad whose
 * corners sit on a circle of radius `r` at the angles a, a + 90, a + 180 and a + 270 degrees, where a is
 * the age times `dang`; `r` grows by `dr` every frame. Flag 0x01 repeats the texture twice each way (wrap
 * mode 2). The colour is the entry's own, its alpha fading in and out over 8 frames unless flag 0x40 is
 * set; flag bits 4..5 rotate the corners.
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
    FxQuad1C q;
    Mtx mm;
    Mtx view;
    Mtx cam;
    Vec ta;
    Vec c[4];
    f32 depth[4];
    Vec tc;
    f32 a;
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
        cam_get_billboard_mtx(cam);
        math_mtx_translate_apply(cam, &s->pos);
        PSMTXConcat(view, cam, mm);
        q.hdr.flags = 0x806;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x70;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        if (s->flags & 1) {
            prim_set_tex(&q.hdr, s->tex, 0, 2, 2, 1, 1);
            q.v[0].uv = uv0;
            q.v[1].uv = uv1;
            q.v[2].uv = uv2;
            q.v[3].uv = uv3;
        } else {
            prim_set_tex(&q.hdr, s->tex, 0, 0, 0, 1, 1);
            q.v[0].uv = uw0;
            q.v[1].uv = uw1;
            q.v[2].uv = uw2;
            q.v[3].uv = uw3;
        }
        prim_set_blend_mode(&q.hdr, 1);
        prim_set_mtx(&q.hdr, 1);
        q.hdr.flags |= 0x40000;
        q.color = s->color;
        age = s->life_max - s->life;
        if (!(s->flags & 0x40)) {
            if (age < 8) {
                q.color.a = (s->color.a >> 3) * age;
            }
            if (s->life < 8) {
                q.color.a = (s->color.a >> 3) * s->life;
            }
        }
        a = (f32)age * s->dang;
        c[0].x = s->r * (f32)cos(3.14159274f * a / 180.0f);
        c[0].y = s->r * (f32)sin(3.14159274f * a / 180.0f);
        c[1].x = s->r * (f32)cos(3.14159274f * (90.0f + a) / 180.0f);
        c[1].y = s->r * (f32)sin(3.14159274f * (90.0f + a) / 180.0f);
        c[2].x = s->r * (f32)cos(3.14159274f * (180.0f + a) / 180.0f);
        c[2].y = s->r * (f32)sin(3.14159274f * (180.0f + a) / 180.0f);
        c[3].x = s->r * (f32)cos(3.14159274f * (270.0f + a) / 180.0f);
        c[3].y = s->r * (f32)sin(3.14159274f * (270.0f + a) / 180.0f);
        c[3].z = 0.0f;
        c[2].z = 0.0f;
        c[1].z = 0.0f;
        c[0].z = 0.0f;
        if (math_prim_to_view(c, mm, &q.hdr, depth) != 0) {
            switch ((s->flags >> 4) & 3) {
            case 1: {
                ta = q.v[3].pos;
                q.v[3].pos = q.v[2].pos;
                q.v[2].pos = q.v[1].pos;
                q.v[1].pos = q.v[0].pos;
                q.v[0].pos = ta;
                break;
            }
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
            case 3: {
                tc = q.v[0].pos;
                q.v[0].pos = q.v[1].pos;
                q.v[1].pos = q.v[2].pos;
                q.v[2].pos = q.v[3].pos;
                q.v[3].pos = tc;
                break;
            }
            }
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}

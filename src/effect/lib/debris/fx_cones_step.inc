/*
 * Moves and draws a pool of swelling ellipses (FxCone, 0x34 bytes): a camera-facing quad of half-width ry and
 * half-height rx round the entry's position, and, while the position's height is below rx, a flat quad on the
 * ground of half-size h = sqrt(ry^2 - ry^2 * y^2 / rx^2) (the ellipse's cut at that height) at the position's
 * ground point. The position drifts along `vel` by a half cosine easing over the first `dur` frames, the radius
 * grows by `dr` per frame; flags 0x01 and 0x02 make rx and ry pulse (amplitude `amp`, rate `freq`), 0x04 turns
 * the camera-facing quad's screen-copy flag on, 0x40 keeps the alpha constant (otherwise it ramps down over the
 * last 16 frames).
 */
static s32 fx_cones_step(FxCone* e, GfxOT* ot, s32 count)
{
    FxQuad1C q;
    Mtx mv;
    Mtx view;
    Mtx cam;
    Vec c[4];
    f32 depth;
    GameTexBuf* tex;
    s32 i;
    s32 tick;
    s32 age;
    f32 h;
    f32 ry;
    f32 rx;
    f32 f;
    f32 w;

    fn_80093340(view);
    tex = (GameTexBuf*)fn_8008FC84(4, 0, 0x13);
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
        if (age < e->dur) {
            f = 0.5f * (1.0f + (f32)cos(3.1415927f * ((180.0f / (f32)e->dur) * (f32)age) / 180.0f));
            e->pos.x = e->pos.x + e->vel.x * f;
            e->pos.y = e->pos.y + e->vel.y * f;
            e->pos.z = e->pos.z + e->vel.z * f;
            e->r = e->r + e->dr;
        }
        rx = e->r;
        ry = rx;
        w = e->r * e->amp * (f32)cos(3.1415927f * ((f32)age * e->freq) / 180.0f);
        if (e->flags & 2) {
            ry += w;
        }
        if (e->flags & 1) {
            rx += w;
        }
        if (e->pos.y < rx) {
            h = fx_sqrtf(ry * ry - (ry * ry * (e->pos.y * e->pos.y)) / (rx * rx));
            c[0].x = 0.0f;
            c[0].y = 0.0f;
            c[0].z = 0.0f;
            c[1] = e->pos;
            c[1].y = 0.01f;
            fn_800A28F4(mv, &c[0]);
            fn_800A2894(mv, &c[1]);
            PSMTXConcat(view, mv, mv);
            q.hdr.flags = 0x806;
            q.hdr.count_m1 = 3;
            q.hdr.tag = 0x70;
            q.hdr.tex_layers = 0;
            q.hdr.vtx_prog = 0x9D9D9D9DBull;
            q.hdr.next = NULL;
            fn_8009F7DC(&q.hdr, tex, 0, 0, 0, 1, 1);
            {
                static const GfxUV uv0 = { 0.0f, 0.0f };
                static const GfxUV uv1 = { 1.0f, 0.0f };
                static const GfxUV uv2 = { 1.0f, 1.0f };
                static const GfxUV uv3 = { 0.0f, 1.0f };

                q.v[0].uv = uv0;
                q.v[1].uv = uv1;
                q.v[2].uv = uv2;
                q.v[3].uv = uv3;
            }
            fn_8009FA6C(&q.hdr, 1);
            fn_8009FAD4(&q.hdr, 1);
            q.hdr.flags |= 0x40000;
            q.color = e->color;
            if (!(e->flags & 0x40) && e->life < 0x10) {
                q.color.a = (e->color.a >> 4) * e->life;
            }
            c[0].x = -h;
            c[0].y = 0.0f;
            c[0].z = h;
            c[1].x = h;
            c[1].y = 0.0f;
            c[1].z = h;
            c[2].x = h;
            c[2].y = 0.0f;
            c[2].z = -h;
            c[3].x = -h;
            c[3].y = 0.0f;
            c[3].z = -h;
            if (fn_800A2598(c, mv, &q.hdr, &depth) != 0) {
                fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
        fn_800930D8(cam);
        fn_800A2894(cam, &e->pos);
        PSMTXConcat(view, cam, mv);
        q.hdr.flags = 0x806;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x70;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9D9D9D9DBull;
        q.hdr.next = NULL;
        fn_8009F7DC(&q.hdr, tex, 0, 0, 0, 1, 1);
        {
            static const GfxUV uv0 = { 0.0f, 0.0f };
            static const GfxUV uv1 = { 1.0f, 0.0f };
            static const GfxUV uv2 = { 1.0f, 1.0f };
            static const GfxUV uv3 = { 0.0f, 1.0f };

            q.v[0].uv = uv0;
            q.v[1].uv = uv1;
            q.v[2].uv = uv2;
            q.v[3].uv = uv3;
        }
        fn_8009FA6C(&q.hdr, 1);
        fn_8009FAD4(&q.hdr, 1);
        if (e->flags & 4) {
            q.hdr.flags |= 0x40000;
        }
        q.color = e->color;
        if (!(e->flags & 0x40) && e->life < 0x10) {
            q.color.a = (e->color.a >> 4) * e->life;
        }
        c[0].x = -ry;
        c[0].y = rx;
        c[0].z = 0.0f;
        c[1].x = ry;
        c[1].y = rx;
        c[1].z = 0.0f;
        c[2].x = ry;
        c[2].y = -rx;
        c[2].z = 0.0f;
        c[3].x = -ry;
        c[3].y = -rx;
        c[3].z = 0.0f;
        if (fn_800A2598(c, mv, &q.hdr, &depth) != 0) {
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
    return 1;
}

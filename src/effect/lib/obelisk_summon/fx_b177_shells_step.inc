/*
 * Moves and draws a pool of shell pieces (FxB177Shell, 0x44 bytes; b177): `nband` bands of a quarter cylinder of
 * radius `radius` and half height `half` (the quarter split into min(nseg, 9) steps of 90 / steps degrees), turned by
 * `spin` degrees about y and placed by `rot` and `pos`. Each band is drawn as two textured quads (lower and upper
 * half). The texture's v (or u with flag 0x02) runs from `v` by v_span / (2 * steps) per band and `v` scrolls by `dv`
 * per frame. Flag 0x01 sets the screen-copy flag; 0x04 fades in over 32 frames. The last 8 frames fade out unless flag
 * 0x40 is set (the original swaps the two colours' alphas there); 0x08 grades the alpha down the bands.
 */
static s32 fx_b177_shells_step(FxB177Shell* e, GfxOT* ot, s32 count)
{
    FxQuadT q;
    Mtx model_view;
    Mtx view;
    Mtx m;
    Mtx spin_mtx;
    Vec p[4];
    f32 depth[4];
    s32 steps;
    s32 i;
    s32 j;
    s32 tick;
    s32 age;
    u8 alpha_b;
    u8 alpha_a;
    s32 band_da;
    s32 band_db;
    f32 rad;
    f32 arc_y0;
    f32 arc_x0;
    f32 arc_y1;
    f32 arc_x1;
    f32 ang;
    f32 step;
    f32 vstep;
    f32 v_pos;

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
        steps = 9;
        if (e->nseg <= 9) {
            steps = e->nseg;
        }
        age = e->life_max - e->life;
        step = 90.0f / (f32)steps;
        math_mtx_euler(m, &e->rot);
        math_mtx_translate_apply(m, &e->pos);
        PSMTXConcat(view, m, model_view);
        q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        q.q.hdr.next = NULL;
        prim_set_blend_mode(&q.q.hdr, 1);
        prim_set_mtx(&q.q.hdr, 1);
        if (e->flags & 1) {
            q.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        prim_set_tex(&q.q.hdr, e->tex, 0, 1, 1, 1, 1);
        p[0].z = 0.0f;
        p[0].x = 0.0f;
        p[0].y = 3.1415927f * e->spin / 180.0f;
        math_mtx_euler(spin_mtx, &p[0]);
        e->v = e->v + e->dv;
        vstep = e->v_span / (f32)(steps * 2);
        q.q.v[0].color = q.q.v[3].color = e->color_a;
        q.q.v[1].color = q.q.v[2].color = e->color_b;
        for (j = 0; j < e->nband; j++) {
            alpha_b = e->color_b.a;
            alpha_a = e->color_a.a;
            if (age < 0x20 && (e->flags & 4)) {
                alpha_b = (e->color_b.a >> 5) * age;
                alpha_a = (e->color_a.a >> 5) * age;
            }
            if (e->life < 8 && !(e->flags & 0x40)) {
                alpha_b = (e->color_a.a >> 3) * e->life;
                alpha_a = (e->color_b.a >> 3) * e->life;
            }
            if (e->flags & 8) {
                band_da = FX_DIV(alpha_b, e->nband);
                band_db = FX_DIV(alpha_a, e->nband);
                q.q.v[0].color.a = (u8)band_da * (e->nband - j);
                q.q.v[3].color.a = (u8)band_da * (e->nband - j - 1);
                q.q.v[1].color.a = (u8)band_db * (e->nband - j);
                q.q.v[2].color.a = (u8)band_db * (e->nband - j - 1);
            } else {
                q.q.v[0].color.a = q.q.v[3].color.a = alpha_b;
                q.q.v[1].color.a = q.q.v[2].color.a = alpha_a;
            }
            ang = step * (f32)j;
            rad = 3.1415927f * ang / 180.0f;
            arc_y0 = e->radius * (f32)cos(rad);
            arc_x0 = e->radius * (f32)sin(rad);
            rad = 3.1415927f * (ang + step) / 180.0f;
            arc_y1 = e->radius * (f32)cos(rad);
            arc_x1 = e->radius * (f32)sin(rad);
            v_pos = e->v + vstep * (f32)j;
            if (e->flags & 2) {
                {
                    GfxUV uv0 = { 0.0f, 1.0f };
                    uv0.u = v_pos;
                    q.q.v[0].uv = uv0;
                }
                {
                    GfxUV uv1 = { 0.0f, 0.5f };
                    uv1.u = v_pos;
                    q.q.v[1].uv = uv1;
                }
                {
                    GfxUV uv2 = { 0.0f, 0.5f };
                    uv2.u = v_pos + vstep;
                    q.q.v[2].uv = uv2;
                }
                {
                    GfxUV uv3 = { 0.0f, 1.0f };
                    uv3.u = v_pos + vstep;
                    q.q.v[3].uv = uv3;
                }
            } else {
                {
                    GfxUV uv0 = { 0.0f, 0.0f };
                    uv0.v = v_pos;
                    q.q.v[0].uv = uv0;
                }
                {
                    GfxUV uv1 = { 0.5f, 0.0f };
                    uv1.v = v_pos;
                    q.q.v[1].uv = uv1;
                }
                {
                    GfxUV uv2 = { 0.5f, 0.0f };
                    uv2.v = v_pos + vstep;
                    q.q.v[2].uv = uv2;
                }
                {
                    GfxUV uv3 = { 0.0f, 0.0f };
                    uv3.v = v_pos + vstep;
                    q.q.v[3].uv = uv3;
                }
            }
            p[0].x = p[1].x = arc_x0;
            p[2].x = p[3].x = arc_x1;
            p[0].y = p[1].y = arc_y0;
            p[2].y = p[3].y = arc_y1;
            p[0].z = p[3].z = -e->half;
            p[1].z = p[2].z = 0.0f;
            PSMTXMultVec(spin_mtx, &p[0], &p[0]);
            PSMTXMultVec(spin_mtx, &p[1], &p[1]);
            PSMTXMultVec(spin_mtx, &p[2], &p[2]);
            PSMTXMultVec(spin_mtx, &p[3], &p[3]);
            if (math_prim_to_view(p, model_view, &q.q.hdr, depth) != 0) {
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            }
            if (e->flags & 2) {
                {
                    GfxUV uv0 = { 0.0f, 0.0f };
                    uv0.u = v_pos;
                    q.q.v[0].uv = uv0;
                }
                {
                    GfxUV uv1 = { 0.0f, 0.5f };
                    uv1.u = v_pos;
                    q.q.v[1].uv = uv1;
                }
                {
                    GfxUV uv2 = { 0.0f, 0.5f };
                    uv2.u = v_pos + vstep;
                    q.q.v[2].uv = uv2;
                }
                {
                    GfxUV uv3 = { 0.0f, 0.0f };
                    uv3.u = v_pos + vstep;
                    q.q.v[3].uv = uv3;
                }
            } else {
                {
                    GfxUV uv0 = { 1.0f, 0.0f };
                    uv0.v = v_pos;
                    q.q.v[0].uv = uv0;
                }
                {
                    GfxUV uv1 = { 0.5f, 0.0f };
                    uv1.v = v_pos;
                    q.q.v[1].uv = uv1;
                }
                {
                    GfxUV uv2 = { 0.5f, 0.0f };
                    uv2.v = v_pos + vstep;
                    q.q.v[2].uv = uv2;
                }
                {
                    GfxUV uv3 = { 1.0f, 0.0f };
                    uv3.v = v_pos + vstep;
                    q.q.v[3].uv = uv3;
                }
            }
            p[0].x = p[1].x = arc_x0;
            p[2].x = p[3].x = arc_x1;
            p[0].y = p[1].y = arc_y0;
            p[2].y = p[3].y = arc_y1;
            p[0].z = p[3].z = e->half;
            p[1].z = p[2].z = 0.0f;
            PSMTXMultVec(spin_mtx, &p[0], &p[0]);
            PSMTXMultVec(spin_mtx, &p[1], &p[1]);
            PSMTXMultVec(spin_mtx, &p[2], &p[2]);
            PSMTXMultVec(spin_mtx, &p[3], &p[3]);
            if (math_prim_to_view(p, model_view, &q.q.hdr, depth) != 0) {
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

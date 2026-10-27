/*
 * Moves and draws a pool of shell pieces (FxB177Shell, 0x44 bytes; b177): `nband` bands of a quarter cylinder of
 * radius `radius` and half height `half` (the quarter split into min(nseg, 9) steps of 90 / steps degrees), turned by
 * `spin` degrees about y and placed by `rot` and `pos`; each band is drawn as two textured quads (lower and upper half).
 * The texture's v (or u with flag 0x02) runs from `v` by v_span / (2 * steps) per band and `v` scrolls by `dv` per
 * frame. Flag 0x01 sets the screen-copy flag; 0x04 fades in over 32 frames; the last 8 frames fade out unless flag 0x40
 * is set (the original swaps the two colours' alphas there); 0x08 grades the alpha down the bands.
 */
static s32 fx_b177_shells_step(FxB177Shell* e, GfxOT* ot, s32 count)
{
    FxQuadT q;
    Mtx mm;
    Mtx view;
    Mtx m;
    Mtx rm;
    Vec p[4];
    f32 depth[4];
    s32 steps;
    s32 i;
    s32 j;
    s32 tick;
    s32 age;
    u8 a0;
    u8 a1;
    s32 d0;
    s32 d1;
    f32 an;
    f32 y0;
    f32 x0;
    f32 y1;
    f32 x1;
    f32 ang;
    f32 step;
    f32 vstep;
    f32 v;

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
        PSMTXConcat(view, m, mm);
        q.q.hdr.flags = 0x886;
        q.q.hdr.tag = 0x78;
        q.q.hdr.count_m1 = 3;
        q.q.hdr.tex_layers = 0;
        q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.q.hdr.next = NULL;
        prim_set_blend_mode(&q.q.hdr, 1);
        prim_set_mtx(&q.q.hdr, 1);
        if (e->flags & 1) {
            q.q.hdr.flags |= 0x40000;
        }
        prim_set_tex(&q.q.hdr, e->tex, 0, 1, 1, 1, 1);
        p[0].z = 0.0f;
        p[0].x = 0.0f;
        p[0].y = 3.1415927f * e->spin / 180.0f;
        math_mtx_euler(rm, &p[0]);
        e->v = e->v + e->dv;
        vstep = e->v_span / (f32)(steps * 2);
        q.q.v[0].color = q.q.v[3].color = e->color_a;
        q.q.v[1].color = q.q.v[2].color = e->color_b;
        for (j = 0; j < e->nband; j++) {
            a0 = e->color_b.a;
            a1 = e->color_a.a;
            if (age < 0x20 && (e->flags & 4)) {
                a0 = (e->color_b.a >> 5) * age;
                a1 = (e->color_a.a >> 5) * age;
            }
            if (e->life < 8 && !(e->flags & 0x40)) {
                a0 = (e->color_a.a >> 3) * e->life;
                a1 = (e->color_b.a >> 3) * e->life;
            }
            if (e->flags & 8) {
                d0 = FX_DIV(a0, e->nband);
                d1 = FX_DIV(a1, e->nband);
                q.q.v[0].color.a = (u8)d0 * (e->nband - j);
                q.q.v[3].color.a = (u8)d0 * (e->nband - j - 1);
                q.q.v[1].color.a = (u8)d1 * (e->nband - j);
                q.q.v[2].color.a = (u8)d1 * (e->nband - j - 1);
            } else {
                q.q.v[0].color.a = q.q.v[3].color.a = a0;
                q.q.v[1].color.a = q.q.v[2].color.a = a1;
            }
            ang = step * (f32)j;
            an = 3.1415927f * ang / 180.0f;
            y0 = e->radius * (f32)cos(an);
            x0 = e->radius * (f32)sin(an);
            an = 3.1415927f * (ang + step) / 180.0f;
            y1 = e->radius * (f32)cos(an);
            x1 = e->radius * (f32)sin(an);
            v = e->v + vstep * (f32)j;
            if (e->flags & 2) {
                {
                    GfxUV t0 = { 0.0f, 1.0f };
                    t0.u = v;
                    q.q.v[0].uv = t0;
                }
                {
                    GfxUV t1 = { 0.0f, 0.5f };
                    t1.u = v;
                    q.q.v[1].uv = t1;
                }
                {
                    GfxUV t2 = { 0.0f, 0.5f };
                    t2.u = v + vstep;
                    q.q.v[2].uv = t2;
                }
                {
                    GfxUV t3 = { 0.0f, 1.0f };
                    t3.u = v + vstep;
                    q.q.v[3].uv = t3;
                }
            } else {
                {
                    GfxUV t0 = { 0.0f, 0.0f };
                    t0.v = v;
                    q.q.v[0].uv = t0;
                }
                {
                    GfxUV t1 = { 0.5f, 0.0f };
                    t1.v = v;
                    q.q.v[1].uv = t1;
                }
                {
                    GfxUV t2 = { 0.5f, 0.0f };
                    t2.v = v + vstep;
                    q.q.v[2].uv = t2;
                }
                {
                    GfxUV t3 = { 0.0f, 0.0f };
                    t3.v = v + vstep;
                    q.q.v[3].uv = t3;
                }
            }
            p[0].x = p[1].x = x0;
            p[2].x = p[3].x = x1;
            p[0].y = p[1].y = y0;
            p[2].y = p[3].y = y1;
            p[0].z = p[3].z = -e->half;
            p[1].z = p[2].z = 0.0f;
            PSMTXMultVec(rm, &p[0], &p[0]);
            PSMTXMultVec(rm, &p[1], &p[1]);
            PSMTXMultVec(rm, &p[2], &p[2]);
            PSMTXMultVec(rm, &p[3], &p[3]);
            if (math_prim_to_view(p, mm, &q.q.hdr, depth) != 0) {
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            }
            if (e->flags & 2) {
                {
                    GfxUV t0 = { 0.0f, 0.0f };
                    t0.u = v;
                    q.q.v[0].uv = t0;
                }
                {
                    GfxUV t1 = { 0.0f, 0.5f };
                    t1.u = v;
                    q.q.v[1].uv = t1;
                }
                {
                    GfxUV t2 = { 0.0f, 0.5f };
                    t2.u = v + vstep;
                    q.q.v[2].uv = t2;
                }
                {
                    GfxUV t3 = { 0.0f, 0.0f };
                    t3.u = v + vstep;
                    q.q.v[3].uv = t3;
                }
            } else {
                {
                    GfxUV t0 = { 1.0f, 0.0f };
                    t0.v = v;
                    q.q.v[0].uv = t0;
                }
                {
                    GfxUV t1 = { 0.5f, 0.0f };
                    t1.v = v;
                    q.q.v[1].uv = t1;
                }
                {
                    GfxUV t2 = { 0.5f, 0.0f };
                    t2.v = v + vstep;
                    q.q.v[2].uv = t2;
                }
                {
                    GfxUV t3 = { 1.0f, 0.0f };
                    t3.v = v + vstep;
                    q.q.v[3].uv = t3;
                }
            }
            p[0].x = p[1].x = x0;
            p[2].x = p[3].x = x1;
            p[0].y = p[1].y = y0;
            p[2].y = p[3].y = y1;
            p[0].z = p[3].z = e->half;
            p[1].z = p[2].z = 0.0f;
            PSMTXMultVec(rm, &p[0], &p[0]);
            PSMTXMultVec(rm, &p[1], &p[1]);
            PSMTXMultVec(rm, &p[2], &p[2]);
            PSMTXMultVec(rm, &p[3], &p[3]);
            if (math_prim_to_view(p, mm, &q.q.hdr, depth) != 0) {
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

/*
 * Moves and draws a pool of rising cylinders (FxCoil, 0x3C bytes each): a
 * vertical textured wall of 4 * nseg (clamped to 9) quads standing on a circle
 * of radius `radius` round `pos` (turned by `rot`), rising by `rise` per frame
 * until frame `flat`-th and then more slowly so it ends at the same height.
 * The texture u runs `len` over the circumference and scrolls with the age
 * (`vrate` per frame). The wall fades out over its last 8 frames unless flag
 * 0x40 is set; flag 0x01 turns the prim's screen-copy flag (0x40000) on.
 */
static s32 fx_coils_step(FxCoil* c, GfxOT* ot, s32 count)
{
    FxQuad78 q;
    Mtx view;
    Mtx mm;
    Mtx cam;
    Vec pt[4];
    f32 depth[4];
    s32 n;
    s32 segs;
    s32 i;
    s32 j;
    s32 n4;
    s32 tick;
    s32 age;
    f32 ang;
    f32 rate;
    f32 radius;
    f32 step;
    f32 base;
    f32 rise;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            c++;
        }
        if (c->life == 0) {
            tick = 0;
        } else if (c->delay != 0) {
            c->delay--;
            tick = 0;
        } else {
            c->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        age = c->life_max - c->life;
        if (age >= c->flat) {
            rise = (f32)c->life;
            rate = (f32)c->flat * c->rise / (f32)(c->life_max - c->flat);
            rise = rate * rise;
        } else {
            rise = c->rise * (f32)age;
        }
        radius = c->radius;
        pt[1] = c->pos;
        pt[0] = c->pos;
        pt[1].y = rise;
        n = 9;
        if (c->nseg <= 9) {
            n = c->nseg;
        }
        rate = 90.0f / n;
        math_mtx_euler(cam, &c->rot);
        math_mtx_translate_apply(cam, &pt[0]);
        PSMTXConcat(view, cam, mm);
        q.hdr.flags = 0x886;
        q.hdr.count_m1 = 3;
        q.hdr.tag = 0x78;
        q.hdr.tex_layers = 0;
        q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
        q.hdr.next = NULL;
        prim_set_mtx(&q.hdr, 1);
        prim_set_blend_mode(&q.hdr, 1);
        if (c->flags & 1) {
            q.hdr.flags |= 0x40000;
        }
        q.v[1].color = c->color_b;
        q.v[0].color = c->color_b;
        q.v[3].color = c->color_a;
        q.v[2].color = c->color_a;
        if (!(c->flags & 0x40)) {
            if (c->life < 8) {
                q.v[0].color.a = q.v[1].color.a = (c->color_b.a >> 3) * c->life;
                q.v[2].color.a = q.v[3].color.a = (c->color_a.a >> 3) * c->life;
            }
        }
        prim_set_tex(&q.hdr, c->tex, 0, 1, 1, 1, 1);
        base = c->vrate * (f32)(c->life_max - c->life);
        pt[1].x = pt[2].x = radius * (f32)cos(0.0);
        pt[1].y = 0.0f;
        pt[2].y = rise;
        pt[1].z = pt[2].z = radius * (f32)sin(0.0);
        n4 = n * 4;
        segs = n4 + 1;
        step = c->len / (f32)n4;
        for (j = 1; j < segs; j++) {
            {
                GfxUV t = { 0.0f, 0.0f };

                t.u = base + step * (f32)(j - 1);
                q.v[0].uv = t;
            }
            {
                GfxUV t = { 0.0f, 0.0f };

                t.u = base + step * (f32)j;
                q.v[1].uv = t;
            }
            {
                GfxUV t = { 0.0f, 1.0f };

                t.u = base + step * (f32)j;
                q.v[2].uv = t;
            }
            {
                GfxUV t = { 0.0f, 1.0f };

                t.u = base + step * (f32)(j - 1);
                q.v[3].uv = t;
            }
            ang = rate * (f32)j;
            ang = 3.14159274f * ang / 180.0f;
            pt[0] = pt[1];
            pt[3] = pt[2];
            pt[1].x = pt[2].x = radius * (f32)cos(ang);
            pt[1].y = 0.0f;
            pt[2].y = rise;
            pt[1].z = pt[2].z = radius * (f32)sin(ang);
            math_prim_to_view(pt, mm, &q.hdr, depth);
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}

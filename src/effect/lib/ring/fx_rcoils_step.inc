/*
 * Moves and draws a pool of flaring cylinders (FxRCoil, 0x3C bytes each): a
 * vertical textured wall of 4 * nseg (clamped to 9) quads standing on a circle
 * round `pos` (turned by `rot`). The upper rim rises by `vy` per frame. Until
 * age `flat` the radius is `radius`; after that it shrinks linearly to zero
 * with the remaining life. The texture u runs `len` over the circumference. The wall fades out over its last 8 frames unless
 * flag 0x40 is set. The sort depth is the mean of the four vertex depths.
 */
static s32 fx_rcoils_step(FxRCoil* c, GfxOT* ot, s32 count)
{
    FxQuad78 q;
    Mtx view;
    Mtx mm;
    Mtx cam;
    Vec pt[4];
    f32 depth[4];
    s32 n;
    s32 j;
    s32 i;
    s32 segs;
    s32 n4;
    s32 tick;
    s32 age;
    f32 rate;
    f32 rad;
    f32 step;
    f32 ang;
    f32 x;
    f32 z;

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
        c->y += c->vy;
        age = c->life_max - c->life;
        if (age >= c->flat) {
            rad = c->radius / (f32)(c->life_max - c->flat);
            rad = rad * (f32)c->life;
        } else {
            rad = c->radius;
        }
        pt[1] = c->pos;
        pt[0] = c->pos;
        pt[1].y = c->y;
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
        pt[1].x = pt[2].x = rad * (f32)cos(0.0);
        pt[1].y = 0.0f;
        pt[2].y = c->y;
        pt[1].z = pt[2].z = rad * (f32)sin(0.0);
        n4 = n * 4;
        step = c->len / (f32)n4;
        segs = n4 + 1;
        for (j = 1; j < segs; j++) {
            {
                GfxUV uv = { 0.0f, 0.5f };

                uv.u = step * (f32)(j - 1);
                q.v[0].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 0.5f };

                uv.u = step * (f32)j;
                q.v[1].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.u = step * (f32)j;
                q.v[2].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.u = step * (f32)(j - 1);
                q.v[3].uv = uv;
            }
            ang = 3.14159274f * (rate * (f32)j) / 180.0f;
            pt[0] = pt[1];
            pt[3] = pt[2];
            pt[1].x = pt[2].x = rad * (f32)cos(ang);
            pt[1].y = 0.0f;
            pt[2].y = c->y;
            pt[1].z = pt[2].z = rad * (f32)sin(ang);
            math_prim_to_view(pt, mm, &q.hdr, depth);
            gfx_submit(&q.hdr, ot, (u32)(4.0f * ((depth[3] + (depth[2] + (depth[0] + depth[1]))) / 4.0f)));
        }
    }
    return 1;
}

/*
 * Moves and draws a pool of flaring cylinders (FxRCoil, 0x3C bytes each): a
 * vertical textured wall of 4 * nseg (clamped to 9) quads standing on a circle
 * round `pos` (turned by `rot`). The upper rim rises by `vy` per frame. Until
 * age `flat` the radius is `radius`; after that it shrinks linearly to zero
 * with the remaining life. The texture u runs `len` over the circumference. The wall fades out over its last 8 frames
 * unless flag 0x40 is set. The sort depth is the mean of the four vertex depths.
 */
static s32 fx_rcoils_step(FxRCoil* c, GfxOT* ot, s32 count)
{
    FxQuad78 quad;
    Mtx view;
    Mtx model_view;
    Mtx model_mtx;
    Vec pt[4];
    f32 depth[4];
    s32 n;
    s32 segs;
    s32 i;
    s32 j;
    s32 seg_total;
    s32 tick;
    s32 age;
    f32 rate;
    f32 rad;
    f32 step;
    f32 angle;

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
            rad = (f32)c->life;
            rate = c->radius / (f32)(c->life_max - c->flat);
            rad = rate * rad;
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
        math_mtx_euler(model_mtx, &c->rot);
        math_mtx_translate_apply(model_mtx, &pt[0]);
        PSMTXConcat(view, model_mtx, model_view);
        quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        quad.hdr.count_m1 = 3;
        quad.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        quad.hdr.tex_layers = 0;
        quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        quad.hdr.next = NULL;
        prim_set_mtx(&quad.hdr, 1);
        prim_set_blend_mode(&quad.hdr, 1);
        quad.v[1].color = c->color_b;
        quad.v[0].color = c->color_b;
        quad.v[3].color = c->color_a;
        quad.v[2].color = c->color_a;
        if (!(c->flags & 0x40)) {
            if (c->life < 8) {
                quad.v[0].color.a = quad.v[1].color.a = (c->color_b.a >> 3) * c->life;
                quad.v[2].color.a = quad.v[3].color.a = (c->color_a.a >> 3) * c->life;
            }
        }
        prim_set_tex(&quad.hdr, c->tex, 0, 1, 1, 1, 1);
        pt[1].x = pt[2].x = rad * (f32)cos(0.0);
        pt[1].y = 0.0f;
        pt[2].y = c->y;
        pt[1].z = pt[2].z = rad * (f32)sin(0.0);
        seg_total = n * 4;
        segs = seg_total + 1;
        step = c->len / (f32)seg_total;
        for (j = 1; j < segs; j++) {
            {
                GfxUV tex_uv = { 0.0f, 0.5f };

                tex_uv.u = step * (f32)(j - 1);
                quad.v[0].uv = tex_uv;
            }
            {
                GfxUV tex_uv = { 0.0f, 0.5f };

                tex_uv.u = step * (f32)j;
                quad.v[1].uv = tex_uv;
            }
            {
                GfxUV tex_uv = { 0.0f, 0.0f };

                tex_uv.u = step * (f32)j;
                quad.v[2].uv = tex_uv;
            }
            {
                GfxUV tex_uv = { 0.0f, 0.0f };

                tex_uv.u = step * (f32)(j - 1);
                quad.v[3].uv = tex_uv;
            }
            angle = 3.14159274f * (rate * (f32)j) / 180.0f;
            pt[0] = pt[1];
            pt[3] = pt[2];
            pt[1].x = pt[2].x = rad * (f32)cos(angle);
            pt[1].y = 0.0f;
            pt[2].y = c->y;
            pt[1].z = pt[2].z = rad * (f32)sin(angle);
            math_prim_to_view(pt, model_view, &quad.hdr, depth);
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * ((depth[3] + (depth[2] + (depth[0] + depth[1]))) / 4.0f)));
        }
    }
    return 1;
}

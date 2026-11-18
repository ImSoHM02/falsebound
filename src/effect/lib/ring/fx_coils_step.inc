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
    f32 angle;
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
        if (c->flags & 1) {
            quad.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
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
        base = c->vrate * (f32)(c->life_max - c->life);
        pt[1].x = pt[2].x = radius * (f32)cos(0.0);
        pt[1].y = 0.0f;
        pt[2].y = rise;
        pt[1].z = pt[2].z = radius * (f32)sin(0.0);
        seg_total = n * 4;
        segs = seg_total + 1;
        step = c->len / (f32)seg_total;
        for (j = 1; j < segs; j++) {
            {
                GfxUV tex_uv = { 0.0f, 0.0f };

                tex_uv.u = base + step * (f32)(j - 1);
                quad.v[0].uv = tex_uv;
            }
            {
                GfxUV tex_uv = { 0.0f, 0.0f };

                tex_uv.u = base + step * (f32)j;
                quad.v[1].uv = tex_uv;
            }
            {
                GfxUV tex_uv = { 0.0f, 1.0f };

                tex_uv.u = base + step * (f32)j;
                quad.v[2].uv = tex_uv;
            }
            {
                GfxUV tex_uv = { 0.0f, 1.0f };

                tex_uv.u = base + step * (f32)(j - 1);
                quad.v[3].uv = tex_uv;
            }
            angle = rate * (f32)j;
            angle = 3.14159274f * angle / 180.0f;
            pt[0] = pt[1];
            pt[3] = pt[2];
            pt[1].x = pt[2].x = radius * (f32)cos(angle);
            pt[1].y = 0.0f;
            pt[2].y = rise;
            pt[1].z = pt[2].z = radius * (f32)sin(angle);
            math_prim_to_view(pt, model_view, &quad.hdr, depth);
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
    return 1;
}

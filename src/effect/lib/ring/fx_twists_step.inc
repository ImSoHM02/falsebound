/*
 * Moves and draws a pool of twisted bands (FxTwist, 0x48 bytes each). A band
 * is an elliptic ribbon in the XZ plane of its own frame (pos/rot) whose two
 * edges follow ellipses of radii (rx, ry) at an angle that advances with the
 * phase. Each of the 4 * n segments (2 * n with flag 0x02) is a textured quad
 * (texture picked by id from asset kind 4) whose far edge is turned about the
 * Y axis by `twist` degrees. The texture v runs from 1.0 over `len`. The band
 * fades out over its last 8 frames (4 with flag 0x04) unless flag 0x40 is set;
 * flag 0x01 turns the prim's screen-copy flag (0x40000) on.
 */
static s32 fx_twists_step(FxTwist* tw, GfxOT* ot, s32 count)
{
    FxQuadT quad;
    Mtx model_view;
    Mtx view;
    s32 i;
    s32 j;
    s32 n;
    s32 seg_total;
    s32 tick;
    GameTexBuf* tex;
    f32 ox;
    f32 oy;
    f32 ix;
    f32 iy;
    f32 pox;
    f32 pix;
    f32 poy;
    f32 piy;
    f32 rate;
    f32 step;
    f32 angle;

    cam_copy_view_mtx(view);
    for (i = 0; i < count; i++) {
        if (i != 0) {
            tw++;
        }
        if (tw->life == 0) {
            tick = 0;
        } else if (tw->delay != 0) {
            tw->delay--;
            tick = 0;
        } else {
            tw->life--;
            tick = 1;
        }
        if (tick == 0) {
            continue;
        }
        tw->rx = tw->rx + tw->drx;
        tw->ry = tw->ry + tw->dry;
        tw->phase = tw->phase + tw->dphase;
        n = tw->n;
        rate = 90.0f / n;
        {
            Mtx cam;

            math_mtx_euler(cam, &tw->rot);
            math_mtx_translate_apply(cam, &tw->pos);
            PSMTXConcat(view, cam, model_view);
        }
        tex = (GameTexBuf*)asset_get_image(4, 0, tw->tex);
        quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
        quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
        quad.q.hdr.count_m1 = 3;
        quad.q.hdr.tex_layers = 0;
        quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
        quad.q.hdr.next = NULL;
        prim_set_blend_mode(&quad.q.hdr, tw->blend);
        prim_set_mtx(&quad.q.hdr, 1);
        if (tw->flags & 1) {
            quad.q.hdr.flags |= GFX_PRIM_Z_ALWAYS;
        }
        quad.q.v[1].color = quad.q.v[2].color = tw->color_b;
        quad.q.v[0].color = quad.q.v[3].color = tw->color_a;
        if (!(tw->flags & 0x40)) {
            if (tw->flags & 4) {
                if (tw->life < 4) {
                    quad.q.v[1].color.a = quad.q.v[2].color.a = (tw->color_b.a >> 2) * tw->life;
                    quad.q.v[0].color.a = quad.q.v[3].color.a = (tw->color_a.a >> 2) * tw->life;
                }
            } else if (tw->life < 8) {
                quad.q.v[1].color.a = quad.q.v[2].color.a = (tw->color_b.a >> 3) * tw->life;
                quad.q.v[0].color.a = quad.q.v[3].color.a = (tw->color_a.a >> 3) * tw->life;
            }
        }
        prim_set_tex(&quad.q.hdr, tex, 0, 0, 2, 1, 1);
        ox = tw->rx * (f32)cos(3.14159274f * tw->phase / 180.0f);
        oy = tw->ry * (f32)cos(3.14159274f * tw->phase / 180.0f);
        ix = tw->rx * (f32)sin(3.14159274f * tw->phase / 180.0f);
        iy = tw->ry * (f32)sin(3.14159274f * tw->phase / 180.0f);
        seg_total = n * 4;
        if (tw->flags & 2) {
            seg_total = n * 2;
        }
        step = tw->len / (f32)seg_total;
        for (j = 1; j < seg_total + 1; j++) {
#ifdef TARGET_PC
            Vec c[4];
#else
            Vec c[3]; /* one short in the original: c[3] lands on the dead cam matrix (PC: a real fourth corner) */
#endif
            f32 depth[4];

            pox = ox;
            pix = ix;
            poy = oy;
            piy = iy;
            /* One block per corner, each with its own uv template (the u is fixed, the v runs along the band). */
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.v = 1.0f + step * (f32)(j - 1);
                quad.q.v[0].uv = uv;
            }
            {
                GfxUV uv = { 1.0f, 0.0f };

                uv.v = 1.0f + step * (f32)(j - 1);
                quad.q.v[1].uv = uv;
            }
            {
                GfxUV uv = { 1.0f, 0.0f };

                uv.v = 1.0f + step * (f32)j;
                quad.q.v[2].uv = uv;
            }
            {
                GfxUV uv = { 0.0f, 0.0f };

                uv.v = 1.0f + step * (f32)j;
                quad.q.v[3].uv = uv;
            }
            angle = rate * (f32)j;
            ox = tw->rx * (f32)cos(3.14159274f * (tw->phase + angle) / 180.0f);
            oy = tw->ry * (f32)cos(3.14159274f * (tw->phase + angle) / 180.0f);
            ix = tw->rx * (f32)sin(3.14159274f * (tw->phase + angle) / 180.0f);
            iy = tw->ry * (f32)sin(3.14159274f * (tw->phase + angle) / 180.0f);
            c[0].x = poy * (f32)cos(3.14159274f * tw->twist / 180.0f);
            c[0].z = poy * (f32)sin(3.14159274f * tw->twist / 180.0f);
            c[0].y = piy;
            c[1].x = pox * (f32)cos(3.14159274f * tw->twist / 180.0f);
            c[1].z = pox * (f32)sin(3.14159274f * tw->twist / 180.0f);
            c[1].y = pix;
            c[2].x = ox * (f32)cos(3.14159274f * tw->twist / 180.0f);
            c[2].z = ox * (f32)sin(3.14159274f * tw->twist / 180.0f);
            c[2].y = ix;
            c[3].x = oy * (f32)cos(3.14159274f * tw->twist / 180.0f);
            c[3].z = oy * (f32)sin(3.14159274f * tw->twist / 180.0f);
            c[3].y = iy;
            if (math_prim_to_view(c, model_view, &quad.q.hdr, depth) != 0) {
                gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
    return 1;
}

/*
 * Draws the bursts of the surge effects (placed by fx_surge_bursts_place) while their elements fly: each of the 16
 * ring sprites is a glow square (texture 1) in the ring colour, turned by an angle from its number (0x1850 per sprite,
 * 0x850 per number modulo 3) and rspin * frame, sorted by its depth minus its size. Sprites whose number is not a
 * multiple of 3 get a second square (blend mode 2) in the second ring colour scaled by the second alpha. Of each
 * burst's 96 strips only the first 16 are drawn: a strip (a cell of texture 2) between the two points of the strip,
 * size times 1 and 0.7 at the ends, fading towards the second point.
 */
static void fx_surge_bursts_draw(FxWaveHost230* host, FxSurgeWork* w, FxSurgeScratch* s)
{
    s32 k;
    GfxOT* ot;
    FxQuad1C quad;
    FxQuad1C glow_quad;
    FxQuadT strip;
    Vec out[4];
    FxPrim1 dead;
    Vec ends[2];
    Vec center;
    Vec center2;
    f32 z[2];
    s32 i;
    s32 j;
    s32 angle;
    s32 phase;
    u8 alpha2;
    f32 size;
    f32 sin_a;
    f32 cos_a;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    phase = w->rspin * w->frame;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    glow_quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    glow_quad.hdr.count_m1 = 3;
    glow_quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    glow_quad.hdr.tex_layers = 0;
    glow_quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    glow_quad.hdr.next = NULL;
    prim_set_mtx(&glow_quad.hdr, 1);
    strip.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    strip.q.hdr.count_m1 = 3;
    strip.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    strip.q.hdr.tex_layers = 0;
    strip.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    strip.q.hdr.next = NULL;
    prim_set_mtx(&strip.q.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[1], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_tex_keep_mode(&strip.q.hdr, w->tex[2], 0);
    strip.q.v[0].uv.u = 0.1328125f;
    strip.q.v[0].uv.v = 0.015625f;
    strip.q.v[1].uv.u = 0.2421875f;
    strip.q.v[1].uv.v = 0.015625f;
    strip.q.v[2].uv.u = 0.2421875f;
    strip.q.v[2].uv.v = 0.234375f;
    strip.q.v[3].uv.u = 0.1328125f;
    strip.q.v[3].uv.v = 0.234375f;
    prim_set_blend_mode(&strip.q.hdr, 1);
    prim_set_tex_keep_mode(&glow_quad.hdr, w->tex[1], 0);
    glow_quad.v[0].uv.u = 0.0f;
    glow_quad.v[0].uv.v = 0.0f;
    glow_quad.v[1].uv.u = 1.0f;
    glow_quad.v[1].uv.v = 0.0f;
    glow_quad.v[2].uv.u = 1.0f;
    glow_quad.v[2].uv.v = 1.0f;
    glow_quad.v[3].uv.u = 0.0f;
    glow_quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&glow_quad.hdr, 2);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&strip.q.hdr, 0x40000);
    prim_set_flag_bits(&glow_quad.hdr, 0x40000);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            if (w->rprog[i][j] > 0 && w->rprog[i][j] < 0x4000) {
                angle = (j * 0x1850 + (j % 3) * 0x850) + phase;
                k = j % 3;
                cr = w->rcol[0];
                cg = w->rcol[1];
                cb = w->rcol[2];
                ca = s->ralpha[i][j];
                quad.color.r = cr;
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = ca;
                math_world_to_view(&s->rpts[i][j], host->view, &dead.pos, &z[0]);
                center = dead.pos;
                size = s->rsize[i][j];
                sin_a = size * math_sin(angle - 0x2000);
                cos_a = size * math_sin(angle + 0x2000);
                quad.v[0].pos = center;
                quad.v[1].pos = center;
                quad.v[2].pos = center;
                quad.v[3].pos = center;
                quad.v[0].pos.x += sin_a;
                quad.v[0].pos.y += cos_a;
                quad.v[1].pos.x -= cos_a;
                quad.v[1].pos.y += sin_a;
                quad.v[2].pos.x -= sin_a;
                quad.v[2].pos.y -= cos_a;
                quad.v[3].pos.x += cos_a;
                quad.v[3].pos.y -= sin_a;
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * (z[0] - s->rsize[i][j])));
                if (s->ralpha2[i][j] != 0 && k != 0) {
                    alpha2 = s->ralpha2[i][j];
                    cr = FX_DIV(w->rcol2[0] * alpha2, w->ramax2);
                    cg = FX_DIV(w->rcol2[1] * alpha2, w->ramax2);
                    cb = FX_DIV(w->rcol2[2] * alpha2, w->ramax2);
                    glow_quad.color.r = cr;
                    glow_quad.color.g = cg;
                    glow_quad.color.b = cb;
                    glow_quad.color.a = alpha2;
                    center2 = dead.pos;
                    size = s->rsize[i][j];
                    sin_a = size * math_sin(angle - 0x2000);
                    cos_a = size * math_sin(angle + 0x2000);
                    glow_quad.v[0].pos = center2;
                    glow_quad.v[1].pos = center2;
                    glow_quad.v[2].pos = center2;
                    glow_quad.v[3].pos = center2;
                    glow_quad.v[0].pos.x += sin_a;
                    glow_quad.v[0].pos.y += cos_a;
                    glow_quad.v[1].pos.x -= cos_a;
                    glow_quad.v[1].pos.y += sin_a;
                    glow_quad.v[2].pos.x -= sin_a;
                    glow_quad.v[2].pos.y -= cos_a;
                    glow_quad.v[3].pos.x += cos_a;
                    glow_quad.v[3].pos.y -= sin_a;
                    gfx_submit(&glow_quad.hdr, ot, (u32)(4.0f * (z[0] - s->rsize[i][j])));
                }
            }
        }
    }
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            if (w->gprog[i][j] > 0 && w->gprog[i][j] < 0x4000) {
                cr = w->gcol[0];
                cg = w->gcol[1];
                cb = w->gcol[2];
                ca = s->galpha[i][j];
                strip.q.v[0].color.r = cr;
                strip.q.v[0].color.g = cg;
                strip.q.v[0].color.b = cb;
                strip.q.v[0].color.a = ca;
                strip.q.v[1].color.r = cr;
                strip.q.v[1].color.g = cg;
                strip.q.v[1].color.b = cb;
                strip.q.v[1].color.a = ca;
                strip.q.v[2].color.r = cr;
                strip.q.v[2].color.g = cg;
                strip.q.v[2].color.b = cb;
                strip.q.v[2].color.a = 0;
                strip.q.v[3].color.r = cr;
                strip.q.v[3].color.g = cg;
                strip.q.v[3].color.b = cb;
                strip.q.v[3].color.a = 0;
                math_world_to_view(&s->gpts[i][j][0], host->view, &dead.pos, &z[0]);
                ends[0] = dead.pos;
                math_world_to_view(&s->gpts[i][j][1], host->view, &dead.pos, &z[1]);
                ends[1] = dead.pos;
                fx_strip_quad(out, ends[0], ends[1], z, s->gsize[i][j], 0.7f * s->gsize[i][j]);
                strip.q.v[0].pos = out[0];
                strip.q.v[1].pos = out[1];
                strip.q.v[2].pos = out[2];
                strip.q.v[3].pos = out[3];
                gfx_submit(&strip.q.hdr, ot, (u32)(4.0f * z[0]));
            }
        }
    }
}

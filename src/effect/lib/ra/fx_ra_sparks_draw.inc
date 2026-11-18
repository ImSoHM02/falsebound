/*
 * Draws the Ra sparks whose progress is strictly between 0 and 0x4000 as rotated textured squares (fx_orbs_draw_a):
 * colour col, the spark's alpha, the square turned by spin * frame plus a per-spark offset.
 */
static void fx_ra_sparks_draw(FxOrbView* view3d, FxRaSparkWork* w, FxRaSparkScratch* sc)
{
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim dead;
    Vec pt_view;
    f32 depth;
    s32 progress;
    GfxOT* ot;
    s32 i;
    s32 base;
    s32 spin_angle;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 off_a;
    f32 pt_size;
    f32 off_b;

    ot = gfx_get_ot();
    base = w->spin * w->frame;
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    for (i = 0; i < 256; i++) {
        progress = w->prog[i];
        if (progress > 0 && progress < 0x4000) {
            spin_angle = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = sc->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&sc->pts[i], view3d->view, &vpx.pos, &depth);
            pt_view = vpx.pos;
            pt_size = sc->size[i];
            off_a = pt_size * math_sin(spin_angle - 0x2000);
            off_b = pt_size * math_sin(spin_angle + 0x2000);
            q.v[0].pos = pt_view;
            q.v[1].pos = pt_view;
            q.v[2].pos = pt_view;
            q.v[3].pos = pt_view;
            q.v[0].pos.x = q.v[0].pos.x + off_a;
            q.v[0].pos.y = q.v[0].pos.y + off_b;
            q.v[1].pos.x = q.v[1].pos.x - off_b;
            q.v[1].pos.y = q.v[1].pos.y + off_a;
            q.v[2].pos.x = q.v[2].pos.x - off_a;
            q.v[2].pos.y = q.v[2].pos.y - off_b;
            q.v[3].pos.x = q.v[3].pos.x + off_b;
            q.v[3].pos.y = q.v[3].pos.y - off_a;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}

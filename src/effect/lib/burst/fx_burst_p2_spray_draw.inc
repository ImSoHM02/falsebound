/*
 * Draws the 64 spray motes of part P of b110 (placed by fx_burst_p2_motes_place) on both lines while their progress
 * is inside (0, 0x4000): a glow square (texture 2) in the colour of the mote's kind (the first kind blends with mode 0,
 * the second with mode 1), turned by an angle that depends on the mote number (0x9580 per mote, 0x1383 per number
 * modulo 5), and on every odd mote a second square 1.5 times the size in the third colour (texture 1).
 */
static void fx_burst_p2_spray_draw(FxWaveHost230* host, FxBurstP2* w, FxBurstP2Scratch* s)
{
    FxQuad1C q;
    FxQuad1C q2;
    FxProjSlot proj;
    GfxPrim dead;
    s32 l;
    s32 i;
    Vec pt_view;
    f32 pt_depth;
    f32 pt_size;
    f32 off_a;
    f32 off_b;
    s32 spin;
    GfxOT* ot;
    s32 seed;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[1], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (l = 0; l < 2; l++) {
        for (i = 0; i < 64; i++) {
            if (w->prog64[i] > 0 && w->prog64[i] < 0x4000) {
                if (w->kind[i] == 0) {
                    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
                    q.v[0].uv.u = 0.0f;
                    q.v[0].uv.v = 0.0f;
                    q.v[1].uv.u = 1.0f;
                    q.v[1].uv.v = 0.0f;
                    q.v[2].uv.u = 1.0f;
                    q.v[2].uv.v = 1.0f;
                    q.v[3].uv.u = 0.0f;
                    q.v[3].uv.v = 1.0f;
                    prim_set_blend_mode(&q.hdr, 0);
                    cr = w->col64a[0];
                    cg = w->col64a[1];
                    cb = w->col64a[2];
                    ca = s->alpha64[i];
                    q.color.r = cr;
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = ca;
                } else {
                    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
                    q.v[0].uv.u = 0.0f;
                    q.v[0].uv.v = 0.0f;
                    q.v[1].uv.u = 1.0f;
                    q.v[1].uv.v = 0.0f;
                    q.v[2].uv.u = 1.0f;
                    q.v[2].uv.v = 1.0f;
                    q.v[3].uv.u = 0.0f;
                    q.v[3].uv.v = 1.0f;
                    prim_set_blend_mode(&q.hdr, 1);
                    cr = w->col64b[0];
                    cg = w->col64b[1];
                    cb = w->col64b[2];
                    ca = s->alpha64[i];
                    q.color.r = cr;
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = ca;
                }
                seed = i * 0x9580;
                spin = seed + (i % 5) * 0x1383;
                math_world_to_view(&s->pts64[l][i], host->view, &proj.pos, &pt_depth);
                pt_view = proj.pos;
                pt_size = s->size64[i];
                off_a = pt_size * math_sin(spin - 0x2000);
                off_b = pt_size * math_sin(spin + 0x2000);
                q.v[0].pos = pt_view;
                q.v[1].pos = pt_view;
                q.v[2].pos = pt_view;
                q.v[3].pos = pt_view;
                q.v[0].pos.x += off_a;
                q.v[0].pos.y += off_b;
                q.v[1].pos.x -= off_b;
                q.v[1].pos.y += off_a;
                q.v[2].pos.x -= off_a;
                q.v[2].pos.y -= off_b;
                q.v[3].pos.x += off_b;
                q.v[3].pos.y -= off_a;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * pt_depth));
                if (i % 2 != 0) {
                    cr = w->col64c[0];
                    cg = w->col64c[1];
                    cb = w->col64c[2];
                    ca = s->alpha64[i];
                    q2.color.r = cr;
                    q2.color.g = cg;
                    q2.color.b = cb;
                    q2.color.a = ca;
                    pt_view = proj.pos;
                    pt_size = 1.5f * s->size64[i];
                    off_a = pt_size * math_sin(spin - 0x2000);
                    off_b = pt_size * math_sin(spin + 0x2000);
                    q2.v[0].pos = pt_view;
                    q2.v[1].pos = pt_view;
                    q2.v[2].pos = pt_view;
                    q2.v[3].pos = pt_view;
                    q2.v[0].pos.x += off_a;
                    q2.v[0].pos.y += off_b;
                    q2.v[1].pos.x -= off_b;
                    q2.v[1].pos.y += off_a;
                    q2.v[2].pos.x -= off_a;
                    q2.v[2].pos.y -= off_b;
                    q2.v[3].pos.x += off_b;
                    q2.v[3].pos.y -= off_a;
                    gfx_submit(&q2.hdr, ot, (u32)(4.0f * pt_depth));
                }
            }
        }
    }
}

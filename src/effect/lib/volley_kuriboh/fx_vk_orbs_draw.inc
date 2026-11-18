/*
 * Draws z094's two-layer motes: fx_kuri_orbs_draw for the 64 motes of FxVkWork with the current
 * target's matrix (w->mtx[w->cur]). The second layer (odd motes) is drawn at its own point (mote2, projected again)
 * at 1.5 times the size, and every square of both layers is sorted by the depth of the last projected point.
 */
static void fx_vk_orbs_draw(FxSlfCtl* ctl, FxVkWork* w, FxVkScratch* s)
{
    s32 cur;
    GfxOT* ot;
    FxQuad1C q;
    FxQuad1C q2;
    FxQuad1C q3;
    FxPrim1 proj;
    Vec view_a;
    Vec view_b;
    Vec view_c;
    f32 depth;
    s32 i;
    s32 base;
    s32 spin_angle;
    f32 size;
    f32 off_a;
    f32 off_b;
    u8 cr;
    u8 cg;
    u8 cb;

    ot = gfx_get_ot();
    cur = w->cur;
    base = w->spin3 * w->frame;
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    q3.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q3.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    proj.hdr.flags = GFX_PRIM_POINTS;
    proj.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    proj.hdr.count_m1 = 0;
    proj.hdr.tex_layers = 0;
    proj.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    proj.hdr.next = NULL;
    prim_set_mtx(&proj.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[2], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q3.hdr, w->tex[2], 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (i = 0; i < 64; i++) {
        if (w->prog3[i] > 0 && w->prog3[i] < 0x4000) {
            spin_angle = i * 0x1850 + (i % 3) * 0x850 + base;
            math_world_to_view(&s->mote[i], w->mtx[cur], &proj.pos, &depth);
            if (s->mote_a1[i] != 0) {
                cr = w->col3[0];
                cg = w->col3[1];
                cb = w->col3[2];
                if (i % 2 != 0) {
                    q.color.r = cr;
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = s->mote_a1[i];
                    view_a = proj.pos;
                    size = s->mote_size[i];
                    off_a = size * math_sin(spin_angle - 0x2000);
                    off_b = size * math_sin(spin_angle + 0x2000);
                    q.v[0].pos = view_a;
                    q.v[1].pos = view_a;
                    q.v[2].pos = view_a;
                    q.v[3].pos = view_a;
                    q.v[0].pos.x = q.v[0].pos.x + off_a;
                    q.v[0].pos.y = q.v[0].pos.y + off_b;
                    q.v[1].pos.x = q.v[1].pos.x - off_b;
                    q.v[1].pos.y = q.v[1].pos.y + off_a;
                    q.v[2].pos.x = q.v[2].pos.x - off_a;
                    q.v[2].pos.y = q.v[2].pos.y - off_b;
                    q.v[3].pos.x = q.v[3].pos.x + off_b;
                    q.v[3].pos.y = q.v[3].pos.y - off_a;
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                } else {
                    q2.color.r = cr;
                    q2.color.g = cg;
                    q2.color.b = cb;
                    q2.color.a = s->mote_a1[i];
                    view_b = proj.pos;
                    size = s->mote_size[i];
                    off_a = size * math_sin(spin_angle - 0x2000);
                    off_b = size * math_sin(spin_angle + 0x2000);
                    q2.v[0].pos = view_b;
                    q2.v[1].pos = view_b;
                    q2.v[2].pos = view_b;
                    q2.v[3].pos = view_b;
                    q2.v[0].pos.x = q2.v[0].pos.x + off_a;
                    q2.v[0].pos.y = q2.v[0].pos.y + off_b;
                    q2.v[1].pos.x = q2.v[1].pos.x - off_b;
                    q2.v[1].pos.y = q2.v[1].pos.y + off_a;
                    q2.v[2].pos.x = q2.v[2].pos.x - off_a;
                    q2.v[2].pos.y = q2.v[2].pos.y - off_b;
                    q2.v[3].pos.x = q2.v[3].pos.x + off_b;
                    q2.v[3].pos.y = q2.v[3].pos.y - off_a;
                    gfx_submit(&q2.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                }
            }
            if (s->mote_a2[i] != 0) {
                if (i % 2 != 0) {
                    math_world_to_view(&s->mote2[i], w->mtx[cur], &proj.pos, &depth);
                    cr = FX_DIV(w->col3[4] * s->mote_a2[i], w->col3[7]);
                    cg = FX_DIV(w->col3[5] * s->mote_a2[i], w->col3[7]);
                    cb = FX_DIV(w->col3[6] * s->mote_a2[i], w->col3[7]);
                    q3.color.a = s->mote_a2[i];
                    q3.color.r = cr;
                    q3.color.g = cg;
                    q3.color.b = cb;
                    view_c = proj.pos;
                    size = 1.5f * s->mote_size[i];
                    off_a = size * math_sin(spin_angle - 0x2000);
                    off_b = size * math_sin(spin_angle + 0x2000);
                    q3.v[0].pos = view_c;
                    q3.v[1].pos = view_c;
                    q3.v[2].pos = view_c;
                    q3.v[3].pos = view_c;
                    q3.v[0].pos.x = q3.v[0].pos.x + off_a;
                    q3.v[0].pos.y = q3.v[0].pos.y + off_b;
                    q3.v[1].pos.x = q3.v[1].pos.x - off_b;
                    q3.v[1].pos.y = q3.v[1].pos.y + off_a;
                    q3.v[2].pos.x = q3.v[2].pos.x - off_a;
                    q3.v[2].pos.y = q3.v[2].pos.y - off_b;
                    q3.v[3].pos.x = q3.v[3].pos.x + off_b;
                    q3.v[3].pos.y = q3.v[3].pos.y - off_a;
                    gfx_submit(&q3.hdr, ot, (u32)(4.0f * (depth - s->mote_size[i])));
                }
            }
        }
    }
}

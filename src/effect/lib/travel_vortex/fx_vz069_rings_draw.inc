/*
 * Draws z069's first ring set (fx_vz069_rings_place; fx_orbs100_draw for 16 rings of 12 orbs): ring i is drawn while
 * its progress is inside (0, 0x4000), with the ring's alpha and col16. Every orb is moved to view space and drawn as
 * a square of its stored size turned by 0x1850 per orb number (rows continue by 3, 0x850 per number modulo 3),
 * sorted by depth. The blend mode is the work's +0x70 unless it is -1. The original adds an angle base that nothing
 * sets (as in fx_orbs100_draw); this C uses 0.
 */
static void fx_vz069_rings_draw(FxOrbView* view3d, FxVz069Work* w, FxVz069Scratch* s)
{
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    GfxOT* ot;
    FxQuad1C q;
    FxPrim1 dead;
    Vec pt_view2;
    f32 depth;
    s32 i;
    s32 j;
    s32 spin;
    f32 pt_size;
    f32 off_a;
    f32 off_b;
    s32 blend;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    blend = w->blend;
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.hdr, blend);
    }
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        if (w->rings16[i] > 0 && w->rings16[i] < 0x4000) {
            cr = w->col16[0];
            cg = w->col16[1];
            cb = w->col16[2];
            ca = s->r16alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            for (j = 0; j < 12; j++) {
                s32 base; /* never set (see above) */
#ifdef TARGET_PC
                base = 0;
#endif
                spin = (j % 3) * 0x850 + (i * 3 + j) * 0x1850 + base;
                math_world_to_view(&s->r16pos[i][j], view3d->view, &dead.pos, &depth);
                pt_view2 = dead.pos;
                pt_size = s->r16size[i][j];
                off_a = pt_size * math_sin(spin - 0x2000);
                off_b = pt_size * math_sin(spin + 0x2000);
                q.v[0].pos = pt_view2;
                q.v[1].pos = pt_view2;
                q.v[2].pos = pt_view2;
                q.v[3].pos = pt_view2;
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
}

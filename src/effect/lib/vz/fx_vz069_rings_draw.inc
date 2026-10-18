/*
 * Draws z069's first ring set (fx_vz069_rings_place; fx_orbs100_draw for 16 rings of 12 orbs): ring i is drawn while
 * its progress is inside (0, 0x4000), with the ring's alpha and col16; every orb is moved to view space and drawn as
 * a square of its stored size turned by 0x1850 per orb number (rows continue by 3, 0x850 per number modulo 3),
 * sorted by depth. The blend mode is the work's +0x70 unless it is -1. The original adds an angle base that nothing
 * sets (as in fx_orbs100_draw): 0 on the PC.
 */
static void fx_vz069_rings_draw(FxOrbView* view3d, FxVz069Work* w, FxVz069Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    struct {
        GfxPrim hdr;
        u8 pad[0x18];
    } p2;
    FxProjSlot vpx;
    Vec vp2;
    f32 depth;
    s32 i;
    s32 j;
    s32 idx;
    s32 row;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;
    s32 blend;

    ot = fn_800A1998();
    p2.hdr.flags = 0;
    p2.hdr.count_m1 = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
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
    row = 0;
    for (i = 0; i < 16; i++) {
        if (w->rings16[i] > 0 && w->rings16[i] < 0x4000) {
            idx = row;
            q.color.r = w->col16[0];
            q.color.g = w->col16[1];
            q.color.b = w->col16[2];
            q.color.a = s->r16alpha[i];
            for (j = 0; j < 12; j++) {
                s32 base; /* never set (see above) */
#ifdef TARGET_PC
                base = 0;
#endif
                a = (j % 3) * 0x850 + (idx++ * 0x1850 + base);
                math_world_to_view(&s->r16pos[i][j], view3d->view, &vpx.pos, &depth);
                vp2 = vpx.pos;
                sz = s->r16size[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp2;
                q.v[0].pos.x = q.v[0].pos.x + su;
                q.v[0].pos.y = q.v[0].pos.y + sv;
                q.v[1].pos = vp2;
                q.v[1].pos.x = q.v[1].pos.x - sv;
                q.v[1].pos.y = q.v[1].pos.y + su;
                q.v[2].pos = vp2;
                q.v[2].pos.x = q.v[2].pos.x - su;
                q.v[2].pos.y = q.v[2].pos.y - sv;
                q.v[3].pos = vp2;
                q.v[3].pos.x = q.v[3].pos.x + sv;
                q.v[3].pos.y = q.v[3].pos.y - su;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
        row += 3;
    }
}

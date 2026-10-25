/*
 * Draws one trail of the vgrid family (template; the wrapper defines VG_TD, VG_WORK, VG_SCRATCH and the trail's members
 * VG_TD_PROG, VG_TD_N, VG_TD_POS, VG_TD_SIZE, VG_TD_ALPHA, VG_TD_COL, VG_TD_SPIN) as turned squares of tex[3], each
 * projected with its shot's aim matrix; the shots that have not started are skipped. A shot's sprites share a base angle
 * (i * 0x1850 + (i % 3) * 0x850) that turns by the trail's spin per frame. A sprite is drawn only while its progress is
 * strictly between 0 and 0x4000, sorted by depth minus its size. The projection goes through the vertex of a one-vertex
 * prim that is set up and never drawn (fx_volley_trail_draw with the dead prim set up first).
 */
static void VG_TD(FxWaveCtl* ctl, VG_WORK* w, VG_SCRATCH* sc)
{
    FxQuad1C q;
    FxPrim1 p2;
    Vec vp;
    f32 depth;
    GfxOT* ot;
    s32 n;
    s32 i;
    s32 j;
    s32 a;
    s32 spin;
    f32 sz;
    f32 zb;
    f32 su;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    n = w->count;
    spin = w->VG_TD_SPIN * w->frame;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[3], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < n; i++) {
        if (w->hit[i] > 0) {
            for (j = 0; j < VG_TD_N; j++) {
                if (w->VG_TD_PROG[i][j] > 0 && w->VG_TD_PROG[i][j] < 0x4000) {
                    zb = sc->VG_TD_SIZE[i][j];
                    cr = w->VG_TD_COL[0];
                    cg = w->VG_TD_COL[1];
                    cb = w->VG_TD_COL[2];
                    ca = sc->VG_TD_ALPHA[i][j];
                    q.color.r = cr;
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = ca;
                    a = i * 0x1850 + (i % 3) * 0x850 + spin;
                    math_world_to_view(&sc->VG_TD_POS[i][j], w->mtx[i], &p2.pos, &depth);
                    vp = p2.pos;
                    sz = sc->VG_TD_SIZE[i][j];
                    su = sz * fn_800A99F4(a - 0x2000);
                    sv = sz * fn_800A99F4(a + 0x2000);
                    q.v[0].pos = vp;
                    q.v[1].pos = vp;
                    q.v[2].pos = vp;
                    q.v[3].pos = vp;
                    q.v[0].pos.x = q.v[0].pos.x + su;
                    q.v[0].pos.y = q.v[0].pos.y + sv;
                    q.v[1].pos.x = q.v[1].pos.x - sv;
                    q.v[1].pos.y = q.v[1].pos.y + su;
                    q.v[2].pos.x = q.v[2].pos.x - su;
                    q.v[2].pos.y = q.v[2].pos.y - sv;
                    q.v[3].pos.x = q.v[3].pos.x + sv;
                    q.v[3].pos.y = q.v[3].pos.y - su;
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - zb)));
                }
            }
        }
    }
}

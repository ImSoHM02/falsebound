/*
 * Draws the trails: each of the 128 trails is a ribbon through its 5 points
 * (FxTrailScratch), drawn as 4 textured quads, one per segment, facing the
 * camera's eye. A segment is drawn when its end point is live. The texture
 * v runs down the whole trail (0.25 per segment), the colour fades from
 * colour A to colour B with the per-point alpha. The near edge of a segment
 * reuses the far edge of the one before it when that one was drawn, so the
 * ribbon has no gaps. The sort depth is the larger of the two end points'.
 */
static void fx_trails_draw(FxTrailHost* host, FxTrailWork* w, FxTrailScratch* sc)
{
    GfxOT* ot;
    struct {
        GfxPrim hdr;
        FxVtx v[4];
        u8 pad[8];
    } q;
    FxVec4 c;
    FxVec4 prev;
    Vec vp;
    GfxPrim p0;
    Vec bcopy;
    Vec acopy;
    Vec pa;
    Vec pb;
    Vec ab;
    Vec v2;
    Vec v1;
    Vec s2;
    Vec s1;
    Vec db;
    Vec da;
    Vec eye;
    f32 zd[2];
    s32 e;
    s32 k;
    s32* lv0;
    u8* al0;
    Vec* ps0;
    s32* lvp;
    u8* alp;
    Vec* psp;
    f32 ta;
    f32 tb;
    f32 width;
    u8 r0, g0, b0, a0, r1, g1, b1, a1;

    ot = fn_800A1998();
    p0.flags = 0;
    p0.tag = 0x28;
    p0.count_m1 = 0;
    p0.tex_layers = 0;
    p0.vtx_prog = 0x9B;
    p0.next = NULL;
    prim_set_mtx(&p0, 1);
    q.hdr.flags = 0x886;
    q.hdr.tag = 0x78;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.hdr.next = NULL;
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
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
    lv0 = &sc->live[0][0];
    al0 = &sc->alpha[0][0];
    ps0 = &sc->pos[0][0];
    for (e = 0; e < 128; e++, lv0 += 5, al0 += 5, ps0 += 5) {
        lvp = lv0;
        alp = al0;
        psp = ps0;
        for (k = 0; k < 4; k++, lvp++, alp++, psp++) {
            if (lvp[1] == 0) {
                continue;
            }
            ta = 0.25f * (f32)k;
            tb = ta + 0.25f;
            q.v[0].uv.u = 0.0f;
            q.v[0].uv.v = ta;
            q.v[1].uv.u = 1.0f;
            q.v[1].uv.v = ta;
            q.v[2].uv.u = 1.0f;
            q.v[2].uv.v = tb;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = tb;
            r0 = w->col_a[0];
            g0 = w->col_a[1];
            b0 = w->col_a[2];
            a0 = alp[0];
            r1 = w->col_b[0];
            g1 = w->col_b[1];
            b1 = w->col_b[2];
            a1 = alp[1];
            q.v[0].color.r = r0;
            q.v[0].color.g = g0;
            q.v[0].color.b = b0;
            q.v[0].color.a = a0;
            q.v[1].color.r = r0;
            q.v[1].color.g = g0;
            q.v[1].color.b = b0;
            q.v[1].color.a = a0;
            q.v[2].color.r = r1;
            q.v[2].color.g = g1;
            q.v[2].color.b = b1;
            q.v[2].color.a = a1;
            q.v[3].color.r = r1;
            q.v[3].color.g = g1;
            q.v[3].color.b = b1;
            q.v[3].color.a = a1;
            math_world_to_view(psp, host->view, &vp, &zd[0]);
            acopy = psp[0];
            math_world_to_view(&psp[1], host->view, &vp, &zd[1]);
            bcopy = psp[1];
            width = w->width;
            prev = c;
            pb = bcopy;
            pa = acopy;
            cam_get_eye(-1, &eye);
            PSVECSubtract(&pa, &eye, &da);
            PSVECSubtract(&pb, &eye, &db);
            PSVECSubtract(&pa, &pb, &ab);
            PSVECCrossProduct(&da, &ab, &s1);
            PSVECNormalize(&s1, &s1);
            PSVECCrossProduct(&db, &ab, &s2);
            PSVECNormalize(&s2, &s2);
            PSVECScale(&s1, &v1, width);
            PSVECScale(&s2, &v2, width);
            PSVECAdd(&pa, &v1, &c.v[0]);
            PSVECSubtract(&pa, &v1, &c.v[1]);
            PSVECSubtract(&pb, &v2, &c.v[2]);
            PSVECAdd(&pb, &v2, &c.v[3]);
            if (zd[1] > zd[0]) {
                zd[0] = zd[1];
            }
            if (k == 0) {
                q.v[0].pos = c.v[0];
                q.v[1].pos = c.v[1];
                q.v[2].pos = c.v[2];
                q.v[3].pos = c.v[3];
            } else if (lvp[-1] == 0) {
                q.v[0].pos = c.v[0];
                q.v[1].pos = c.v[1];
                q.v[2].pos = c.v[2];
                q.v[3].pos = c.v[3];
            } else {
                q.v[0].pos = prev.v[3];
                q.v[1].pos = prev.v[2];
                q.v[2].pos = c.v[2];
                q.v[3].pos = c.v[3];
            }
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zd[0]));
        }
    }
}

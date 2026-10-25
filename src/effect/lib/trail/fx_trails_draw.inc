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
    FxPrim1 p0;
    Vec cp[2];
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
    f32 ta;
    f32 tb;
    f32 width;
    u8 r0, g0, b0, a0, r1, g1, b1, a1;

    ot = fn_800A1998();
    p0.hdr.flags = 0;
    p0.hdr.tag = 0x28;
    p0.hdr.count_m1 = 0;
    p0.hdr.tex_layers = 0;
    p0.hdr.vtx_prog = 0x9B;
    p0.hdr.next = NULL;
    prim_set_mtx(&p0.hdr, 1);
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
    for (e = 0; e < 128; e++) {
        for (k = 0; k < 4; k++) {
            if (sc->live[e][k + 1] == 0) {
                continue;
            }
            ta = 0.25f * (f32)k;
            tb = ta;
            tb += 0.25f;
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
            a0 = sc->alpha[e][k];
            r1 = w->col_b[0];
            g1 = w->col_b[1];
            b1 = w->col_b[2];
            a1 = sc->alpha[e][k + 1];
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
            math_world_to_view(&sc->pos[e][k], host->view, &p0.pos, &zd[0]);
            cp[0] = sc->pos[e][k];
            math_world_to_view(&sc->pos[e][k + 1], host->view, &p0.pos, &zd[1]);
            cp[1] = sc->pos[e][k + 1];
            width = w->width;
            prev = c;
            pb = cp[1];
            pa = cp[0];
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
            } else if (sc->live[e][k - 1] == 0) {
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

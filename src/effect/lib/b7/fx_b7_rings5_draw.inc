/*
 * Draws the rings of part B of the b007 family (fx_burst_q_rings_draw for five groups of five rings of 13 points)
 * while their progress is inside (0, 0x4000): the matrix is built at the centre with the ring's two stored tilts, then
 * the two bands between the three circles are drawn as twelve textured quads each (inner band from colour 2 at alpha 0
 * to colour 1 with the ring's alpha, outer band back), one step nearer.
 */
static void fx_b7_rings5_draw(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    FxQuadT q;
    Vec pts[4];
    FxPrim1 dead;
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    Vec rot;
    f32 depth[2];
    s32 i;
    s32 m;
    s32 j;
    s32 k;
    GfxOT* ot;
    u8 ra;
    u8 rb;
    u8 rc;
    u8 rd;
    u8 re;
    u8 rf;
    u8 al;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[1], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 5; i++) {
        for (m = 0; m < 5; m++) {
            if (w->prog_b[i][m] > 0 && w->prog_b[i][m] < 0x4000) {
                ra = w->col_r1[0];
                al = s->ralpha[i][m];
                rb = w->col_r1[1];
                rc = w->col_r1[2];
                rd = w->col_r2[0];
                re = w->col_r2[1];
                rf = w->col_r2[2];
                ctl->pos = w->center;
                ctl->rx = s->rx[i][m];
                ctl->ry = s->ry[i][m];
                ctl->rz = 0;
                if (ctl->flags & 1) {
                    PSMTXCopy(ctl->base, m1);
                    if (ctl->flags & 2) {
                        math_mtx_scale_apply(m1, &ctl->scale);
                    }
                    math_mtx_translate_apply(m1, &ctl->pos);
                    PSMTXConcat(ctl->view, m1, ctl->full);
                    if (ctl->flags & 4) {
                        MTXRotRad(m2, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
                        PSMTXConcat(ctl->full, m2, ctl->full);
                    }
                } else {
                    PSMTXCopy(ctl->view, m3);
                    rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
                    rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
                    rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
                    math_build_srt(m4, &ctl->scale, &rot, &ctl->pos);
                    PSMTXConcat(m3, m4, ctl->full);
                }
                ctl->flags = 0;
                for (j = 0; j < 2; j++) {
                    if (j == 0) {
                        q.q.v[0].color.r = rd;
                        q.q.v[0].color.g = re;
                        q.q.v[0].color.b = rf;
                        q.q.v[0].color.a = 0;
                        q.q.v[1].color.r = rd;
                        q.q.v[1].color.g = re;
                        q.q.v[1].color.b = rf;
                        q.q.v[1].color.a = 0;
                        q.q.v[2].color.r = ra;
                        q.q.v[2].color.g = rb;
                        q.q.v[2].color.b = rc;
                        q.q.v[2].color.a = al;
                        q.q.v[3].color.r = ra;
                        q.q.v[3].color.g = rb;
                        q.q.v[3].color.b = rc;
                        q.q.v[3].color.a = al;
                        q.q.v[0].uv.u = 0.0f;
                        q.q.v[0].uv.v = 0.0f;
                        q.q.v[1].uv.u = 1.0f;
                        q.q.v[1].uv.v = 0.0f;
                        q.q.v[2].uv.u = 1.0f;
                        q.q.v[2].uv.v = 0.5f;
                        q.q.v[3].uv.u = 0.0f;
                        q.q.v[3].uv.v = 0.5f;
                    } else {
                        q.q.v[0].color.r = ra;
                        q.q.v[0].color.g = rb;
                        q.q.v[0].color.b = rc;
                        q.q.v[0].color.a = al;
                        q.q.v[1].color.r = ra;
                        q.q.v[1].color.g = rb;
                        q.q.v[1].color.b = rc;
                        q.q.v[1].color.a = al;
                        q.q.v[2].color.r = rd;
                        q.q.v[2].color.g = re;
                        q.q.v[2].color.b = rf;
                        q.q.v[2].color.a = 0;
                        q.q.v[3].color.r = rd;
                        q.q.v[3].color.g = re;
                        q.q.v[3].color.b = rf;
                        q.q.v[3].color.a = 0;
                        q.q.v[0].uv.u = 0.0f;
                        q.q.v[0].uv.v = 0.5f;
                        q.q.v[1].uv.u = 1.0f;
                        q.q.v[1].uv.v = 0.5f;
                        q.q.v[2].uv.u = 1.0f;
                        q.q.v[2].uv.v = 1.0f;
                        q.q.v[3].uv.u = 0.0f;
                        q.q.v[3].uv.v = 1.0f;
                    }
                    for (k = 0; k < 12; k++) {
                        pts[0] = s->ring[i][m][j][k];
                        pts[1] = s->ring[i][m][j][k + 1];
                        pts[2] = s->ring[i][m][j + 1][k + 1];
                        pts[3] = s->ring[i][m][j + 1][k];
                        math_prim_to_view(pts, ctl->full, &q.q.hdr, depth);
                        gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]) - 1);
                    }
                }
            }
        }
    }
}

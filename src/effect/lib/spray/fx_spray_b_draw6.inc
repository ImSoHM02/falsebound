/*
 * Draws the six expanding rings of part B of the spray effects (placed by fx_rings6_place: three circles of 13
 * points each) while their progress is inside (0, 0x4000): the controller's transform is set to the ring's centre
 * and its two angle seeds, the model matrix is built the way the controller builds its own, and the two bands
 * between the circles are drawn as twelve quads each (math_prim_to_view projects four points through the matrix). The
 * inner band fades from colour B (alpha 0) to colour A with the ring's alpha, the outer one back again.
 */
static void fx_spray_b_draw6(FxWaveCtl* ctl, FxSprayB* w, FxSprayScratchB* s)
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
    s32 r;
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

    ot = fn_800A1998();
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
    for (r = 0; r < 6; r++) {
        if (w->prog6[r] > 0 && w->prog6[r] < 0x4000) {
            ctl->pos = w->center;
            ctl->rx = s->seed1[r];
            ctl->ry = s->seed2[r];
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
                ra = w->col6a[0];
                rb = w->col6a[1];
                rc = w->col6a[2];
                rd = w->col6b[0];
                re = w->col6b[1];
                rf = w->col6b[2];
                al = s->ralpha[r];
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
                    pts[0] = s->ring[r][j][k];
                    pts[1] = s->ring[r][j][k + 1];
                    pts[2] = s->ring[r][j + 1][k + 1];
                    pts[3] = s->ring[r][j + 1][k];
                    math_prim_to_view(pts, ctl->full, &q.q.hdr, &depth[0]);
                    if (20.0f < depth[0]) {
                        gfx_submit(&q.q.hdr, ot, (u32)(4.0f * (depth[0] - 1.0f)));
                    }
                }
            }
        }
    }
}

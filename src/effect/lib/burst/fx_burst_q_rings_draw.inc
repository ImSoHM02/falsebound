/*
 * Draws the twelve expanding rings of part Q of the burst effects (placed by fx_rings12_place: three circles of 17
 * points each) while their progress is inside (0, 0x4000): fx_spray_b_draw6 at the other size (sixteen quads per band,
 * the depth is not tested and the quad is drawn one step nearer).
 */
static void fx_burst_q_rings_draw(FxWaveCtl* ctl, FxBurstQ* w, FxBurstQScratch* s)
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
    for (r = 0; r < 12; r++) {
        if (w->prog12[r] > 0 && w->prog12[r] < 0x4000) {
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
                ra = w->col12a[0];
                rb = w->col12a[1];
                rc = w->col12a[2];
                rd = w->col12b[0];
                re = w->col12b[1];
                rf = w->col12b[2];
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
                for (k = 0; k < 16; k++) {
                    pts[0] = s->ring[r][j][k];
                    pts[1] = s->ring[r][j][k + 1];
                    pts[2] = s->ring[r][j + 1][k + 1];
                    pts[3] = s->ring[r][j + 1][k];
                    math_prim_to_view(pts, ctl->full, &q.q.hdr, &depth[0]);
                    gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]) - 1);
                }
            }
        }
    }
}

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
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx local_mtx;
    Mtx rot_mtx;
    Vec rot;
    f32 depth[2];
    s32 r;
    s32 j;
    s32 k;
    GfxOT* ot;
    u8 col1_r;
    u8 col1_g;
    u8 col1_b;
    u8 col2_r;
    u8 col2_g;
    u8 col2_b;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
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
                PSMTXCopy(ctl->base, local_mtx);
                if (ctl->flags & 2) {
                    math_mtx_scale_apply(local_mtx, &ctl->scale);
                }
                math_mtx_translate_apply(local_mtx, &ctl->pos);
                PSMTXConcat(ctl->view, local_mtx, ctl->full);
                if (ctl->flags & 4) {
                    MTXRotRad(rot_mtx, 'z', 3.1415927f * (f32)ctl->rz / 32768.0f);
                    PSMTXConcat(ctl->full, rot_mtx, ctl->full);
                }
            } else {
                PSMTXCopy(ctl->view, view_mtx);
                rot.x = 3.1415927f * (f32)ctl->rx / 32768.0f;
                rot.y = 3.1415927f * (f32)ctl->ry / 32768.0f;
                rot.z = 3.1415927f * (f32)ctl->rz / 32768.0f;
                math_build_srt(srt_mtx, &ctl->scale, &rot, &ctl->pos);
                PSMTXConcat(view_mtx, srt_mtx, ctl->full);
            }
            ctl->flags = 0;
            for (j = 0; j < 2; j++) {
                col1_r = w->col12a[0];
                col1_g = w->col12a[1];
                col1_b = w->col12a[2];
                col2_r = w->col12b[0];
                col2_g = w->col12b[1];
                col2_b = w->col12b[2];
                ca = s->ralpha[r];
                if (j == 0) {
                    q.q.v[0].color.r = col2_r;
                    q.q.v[0].color.g = col2_g;
                    q.q.v[0].color.b = col2_b;
                    q.q.v[0].color.a = 0;
                    q.q.v[1].color.r = col2_r;
                    q.q.v[1].color.g = col2_g;
                    q.q.v[1].color.b = col2_b;
                    q.q.v[1].color.a = 0;
                    q.q.v[2].color.r = col1_r;
                    q.q.v[2].color.g = col1_g;
                    q.q.v[2].color.b = col1_b;
                    q.q.v[2].color.a = ca;
                    q.q.v[3].color.r = col1_r;
                    q.q.v[3].color.g = col1_g;
                    q.q.v[3].color.b = col1_b;
                    q.q.v[3].color.a = ca;
                    q.q.v[0].uv.u = 0.0f;
                    q.q.v[0].uv.v = 0.0f;
                    q.q.v[1].uv.u = 1.0f;
                    q.q.v[1].uv.v = 0.0f;
                    q.q.v[2].uv.u = 1.0f;
                    q.q.v[2].uv.v = 0.5f;
                    q.q.v[3].uv.u = 0.0f;
                    q.q.v[3].uv.v = 0.5f;
                } else {
                    q.q.v[0].color.r = col1_r;
                    q.q.v[0].color.g = col1_g;
                    q.q.v[0].color.b = col1_b;
                    q.q.v[0].color.a = ca;
                    q.q.v[1].color.r = col1_r;
                    q.q.v[1].color.g = col1_g;
                    q.q.v[1].color.b = col1_b;
                    q.q.v[1].color.a = ca;
                    q.q.v[2].color.r = col2_r;
                    q.q.v[2].color.g = col2_g;
                    q.q.v[2].color.b = col2_b;
                    q.q.v[2].color.a = 0;
                    q.q.v[3].color.r = col2_r;
                    q.q.v[3].color.g = col2_g;
                    q.q.v[3].color.b = col2_b;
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

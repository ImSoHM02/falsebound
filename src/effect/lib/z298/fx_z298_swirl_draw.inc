/*
 * Draws z298's screen swirl. First the controller's transform (the usual block: base matrix scaled and moved, or the
 * view times scale/rotation/position) is rebuilt and its flags cleared. Then every cell of the swirl grid is drawn as a
 * quad of tex[0] in mode 2 (grey 0x80) whose corners are the twisted grid points and whose texture coordinates come
 * from the plain grid points (fx_quad_screen_uv). A second quad is set up in mode 0 and never drawn.
 */
static void fx_z298_swirl_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuadT q1;
    FxQuadT q2;
    Vec pts[4];
    Mtx m4;
    Mtx m3;
    Mtx m1;
    Mtx m2;
    Vec rot;
    int i;
    int j;
    GfxOT* ot;

    ot = fn_800A1998();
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
    q1.q.hdr.flags = 0x886;
    q1.q.hdr.tag = 0x78;
    q1.q.hdr.count_m1 = 3;
    q1.q.hdr.tex_layers = 0;
    q1.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q1.q.hdr.next = NULL;
    prim_set_mtx(&q1.q.hdr, 1);
    q2.q.hdr.flags = 0x886;
    q2.q.hdr.tag = 0x78;
    q2.q.hdr.count_m1 = 3;
    q2.q.hdr.tex_layers = 0;
    q2.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q2.q.hdr.next = NULL;
    prim_set_mtx(&q2.q.hdr, 1);
    prim_set_flag_bits(&q2.q.hdr, 0x40000);
    fx_quad_texture(&q1.q, w->tex[0], 0, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&q2.q, w->tex[0], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    q2.q.v[0].color.r = 0x80;
    q2.q.v[0].color.g = 0x80;
    q2.q.v[0].color.b = 0x80;
    q2.q.v[0].color.a = 0x80;
    q2.q.v[1].color.r = 0x80;
    q2.q.v[1].color.g = 0x80;
    q2.q.v[1].color.b = 0x80;
    q2.q.v[1].color.a = 0x80;
    q2.q.v[2].color.r = 0x80;
    q2.q.v[2].color.g = 0x80;
    q2.q.v[2].color.b = 0x80;
    q2.q.v[2].color.a = 0x80;
    q2.q.v[3].color.r = 0x80;
    q2.q.v[3].color.g = 0x80;
    q2.q.v[3].color.b = 0x80;
    q2.q.v[3].color.a = 0x80;
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 32; j++) {
            pts[0] = s->plain[i][j];
            pts[1] = s->plain[i][j + 1];
            pts[2] = s->plain[i + 1][j + 1];
            pts[3] = s->plain[i + 1][j];
            fx_quad_screen_uv(&q2.q, pts, 1.0f);
            q2.q.v[0].pos = s->twisted[i][j];
            q2.q.v[1].pos = s->twisted[i][j + 1];
            q2.q.v[2].pos = s->twisted[i + 1][j + 1];
            q2.q.v[3].pos = s->twisted[i + 1][j];
            gfx_submit(&q2.q.hdr, ot, 0);
        }
    }
}

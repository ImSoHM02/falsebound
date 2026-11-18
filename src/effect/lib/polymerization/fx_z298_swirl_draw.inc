/*
 * Draws z298's screen swirl. First the controller's transform (the usual block: base matrix scaled and moved, or the
 * view times scale/rotation/position) is rebuilt and its flags cleared. Then every cell of the swirl grid is drawn as a
 * quad of tex[0] in mode 2 (grey 0x80) whose corners are the twisted grid points and whose texture coordinates come
 * from the plain grid points (fx_quad_screen_uv). A second quad is set up in mode 0 and never drawn.
 */
static void fx_z298_swirl_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuadT unused_quad;
    FxQuadT quad;
    Vec pts[4];
    Mtx srt_mtx;
    Mtx view_mtx;
    Mtx base_mtx;
    Mtx rot_mtx;
    Vec rot;
    int i;
    int j;
    GfxOT* ot;

    ot = gfx_get_ot();
    if (ctl->flags & 1) {
        PSMTXCopy(ctl->base, base_mtx);
        if (ctl->flags & 2) {
            math_mtx_scale_apply(base_mtx, &ctl->scale);
        }
        math_mtx_translate_apply(base_mtx, &ctl->pos);
        PSMTXConcat(ctl->view, base_mtx, ctl->full);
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
    unused_quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    unused_quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    unused_quad.q.hdr.count_m1 = 3;
    unused_quad.q.hdr.tex_layers = 0;
    unused_quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    unused_quad.q.hdr.next = NULL;
    prim_set_mtx(&unused_quad.q.hdr, 1);
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    fx_quad_texture(&unused_quad.q, w->tex[0], 0, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&quad.q, w->tex[0], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    quad.q.v[0].color.r = 0x80;
    quad.q.v[0].color.g = 0x80;
    quad.q.v[0].color.b = 0x80;
    quad.q.v[0].color.a = 0x80;
    quad.q.v[1].color.r = 0x80;
    quad.q.v[1].color.g = 0x80;
    quad.q.v[1].color.b = 0x80;
    quad.q.v[1].color.a = 0x80;
    quad.q.v[2].color.r = 0x80;
    quad.q.v[2].color.g = 0x80;
    quad.q.v[2].color.b = 0x80;
    quad.q.v[2].color.a = 0x80;
    quad.q.v[3].color.r = 0x80;
    quad.q.v[3].color.g = 0x80;
    quad.q.v[3].color.b = 0x80;
    quad.q.v[3].color.a = 0x80;
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 32; j++) {
            pts[0] = s->plain[i][j];
            pts[1] = s->plain[i][j + 1];
            pts[2] = s->plain[i + 1][j + 1];
            pts[3] = s->plain[i + 1][j];
            fx_quad_screen_uv(&quad.q, pts, 1.0f);
            quad.q.v[0].pos = s->twisted[i][j];
            quad.q.v[1].pos = s->twisted[i][j + 1];
            quad.q.v[2].pos = s->twisted[i + 1][j + 1];
            quad.q.v[3].pos = s->twisted[i + 1][j];
            gfx_submit(&quad.q.hdr, ot, 0);
        }
    }
}

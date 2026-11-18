/*
 * Draws b178's field: every sprite of the 30 x 30 grid as a turned square of tex[5] round target + its position, in
 * the field colour with the field alpha, at the last priority (-1). The sprite angle is
 * (i % 5) x 0x6983 + (i + j) x 0x4580 + (j % 7) x 0x2569.
 */
static void fx_b178_field_draw(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    FxQuad1C quad;
    FxPrim1 dead;
    Vec pt;
    Vec center;
    f32 depth;
    u8 cr;
    u8 cb;
    u8 cg;
    u8 ca;
    int i;
    int j;
    s32 angle;
    GfxOT* ot;
    f32 sin_a;
    f32 sprite_r;
    f32 cos_a;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[5], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 0);
    cr = w->fcol[0];
    cg = w->fcol[1];
    cb = w->fcol[2];
    ca = s->falpha;
    quad.color.r = cr;
    quad.color.g = cg;
    quad.color.b = cb;
    quad.color.a = ca;
    for (i = 0; i < 30; i++) {
        for (j = 0; j < 30; j++) {
            PSVECAdd(&ctl->dst, &w->field[i][j], &pt);
            angle = (i % 5) * 0x6983 + (i + j) * 0x4580 + (j % 7) * 0x2569;
            math_world_to_view(&pt, ctl->view, &dead.pos, &depth);
            center = dead.pos;
            sprite_r = w->fsize[i][j];
            sin_a = sprite_r * math_sin(angle - 0x2000);
            cos_a = sprite_r * math_sin(angle + 0x2000);
            quad.v[0].pos = center;
            quad.v[1].pos = center;
            quad.v[2].pos = center;
            quad.v[3].pos = center;
            quad.v[0].pos.x = quad.v[0].pos.x + sin_a;
            quad.v[0].pos.y = quad.v[0].pos.y + cos_a;
            quad.v[1].pos.x = quad.v[1].pos.x - cos_a;
            quad.v[1].pos.y = quad.v[1].pos.y + sin_a;
            quad.v[2].pos.x = quad.v[2].pos.x - sin_a;
            quad.v[2].pos.y = quad.v[2].pos.y - cos_a;
            quad.v[3].pos.x = quad.v[3].pos.x + cos_a;
            quad.v[3].pos.y = quad.v[3].pos.y - sin_a;
            gfx_submit(&quad.hdr, ot, -1);
        }
    }
}

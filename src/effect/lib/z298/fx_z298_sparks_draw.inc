/*
 * Draws z298's sparks as turned squares of tex[3] round their screen-space positions (no projection): each takes the
 * texture cell i % ncells of the cell table (texel position and size over the texture size), the spark colour with its
 * own alpha, and the angle i x 0x1850 + (i % 3) x 0x850 + frame x sspin. A one-vertex prim is set up and never drawn.
 */
static void fx_z298_sparks_draw(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    FxQuad1C quad;
    FxPrim1 dead;
    Vec center;
    GfxOT* ot;
    int i;
    s32 angle;
    s32 spin;
    f32 sin_a;
    f32 cos_a;
    f32 sprite_r;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    spin = w->sspin * w->frame;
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
    prim_set_tex_keep_mode(&quad.hdr, w->tex[3], 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (w->sprog[i] > 0 && w->sprog[i] < 0x4000) {
            angle = i * 0x1850 + (i % 3) * 0x850 + spin;
            quad.v[0].uv.u = (f32)w->cu[FX_MOD(i, w->ncells)] / w->texw;
            quad.v[0].uv.v = (f32)w->cv[FX_MOD(i, w->ncells)] / w->texh;
            quad.v[1].uv.u = (f32)(w->cu[FX_MOD(i, w->ncells)] + w->cw[FX_MOD(i, w->ncells)]) / w->texw;
            quad.v[1].uv.v = (f32)w->cv[FX_MOD(i, w->ncells)] / w->texh;
            quad.v[2].uv.u = (f32)(w->cu[FX_MOD(i, w->ncells)] + w->cw[FX_MOD(i, w->ncells)]) / w->texw;
            quad.v[2].uv.v = (f32)(w->cv[FX_MOD(i, w->ncells)] + w->ch[FX_MOD(i, w->ncells)]) / w->texh;
            quad.v[3].uv.u = (f32)w->cu[FX_MOD(i, w->ncells)] / w->texw;
            quad.v[3].uv.v = (f32)(w->cv[FX_MOD(i, w->ncells)] + w->ch[FX_MOD(i, w->ncells)]) / w->texh;
            cr = w->scol[0];
            cg = w->scol[1];
            cb = w->scol[2];
            ca = s->salpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            sprite_r = s->ssize[i];
            center = s->spos[i];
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
            gfx_submit(&quad.hdr, ot, 0);
        }
    }
}

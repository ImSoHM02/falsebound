/*
 * Draws b178's sparks as turned squares of tex[2] (the fx_volley_trail_draw shape): a spark is drawn while its
 * progress is strictly between 0 and 0x4000, its colour scaled by its alpha over the colour's own alpha, its angle
 * i x 0x1850 + (i % 3) x 0x850 + frame x sspin. All at priority 0.
 */
static void fx_b178_sparks_draw(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    FxQuad1C quad;
    FxPrim1 dead;
    Vec center;
    f32 depth;
    GfxOT* ot;
    int i;
    s32 spin;
    s32 angle;
    u8 cr;
    u8 cg;
    u8 cb;
    f32 sin_a;
    f32 sprite_r;
    f32 cos_a;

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
    prim_set_tex_keep_mode(&quad.hdr, w->tex[2], 0);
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
    for (i = 0; i < 192; i++) {
        if (w->sprog[i] > 0 && w->sprog[i] < 0x4000) {
            angle = i * 0x1850 + (i % 3) * 0x850 + spin;
            cg = FX_DIV(w->scol[1] * s->salpha[i], w->scol[3]);
            cb = FX_DIV(w->scol[2] * s->salpha[i], w->scol[3]);
            cr = FX_DIV(w->scol[0] * s->salpha[i], w->scol[3]);
            quad.color.a = s->salpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            math_world_to_view(&s->spos[i], ctl->view, &dead.pos, &depth);
            center = dead.pos;
            sprite_r = s->ssize[i];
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

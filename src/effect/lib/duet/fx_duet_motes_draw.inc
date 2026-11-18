/*
 * Draws the 64 motes of every shot of the duet family while their progress is inside (0, 0x4000): a square of the
 * stored size turned by an angle that runs with the frame (spin_m) and the mote, in the kind-0 colour with the mote's
 * alpha (texture 1), sorted by depth minus the size.
 */
static void fx_duet_motes_draw(FxWaveCtl* ctl, FxDuetWork* w, FxDuetScratch* sc)
{
    FxQuad1C quad;
    FxPrim1 dead;
    Vec cen_view;
    f32 depth;
    GfxOT* ot;
    s32 n;
    s32 i;
    s32 j;
    s32 angle;
    s32 spin;
    f32 sin_a;
    f32 sprite_r;
    f32 cos_a;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    n = w->count;
    spin = w->spin_m * w->frame;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex[1], 0);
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
    for (i = 0; i < n; i++) {
        for (j = 0; j < 64; j++) {
            if (w->prog_m[i][j] > 0 && w->prog_m[i][j] < 0x4000) {
                angle = j * 0x1850 + (j % 3) * 0x850 + spin;
                cr = w->col_m[0];
                cg = w->col_m[1];
                cb = w->col_m[2];
                ca = sc->alpha_m[i][j];
                quad.color.r = cr;
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = ca;
                math_world_to_view(&sc->pos_m[i][j], ctl->view, &dead.pos, &depth);
                cen_view = dead.pos;
                sprite_r = sc->size_m[i][j];
                sin_a = sprite_r * math_sin(angle - 0x2000);
                cos_a = sprite_r * math_sin(angle + 0x2000);
                quad.v[0].pos = cen_view;
                quad.v[1].pos = cen_view;
                quad.v[2].pos = cen_view;
                quad.v[3].pos = cen_view;
                quad.v[0].pos.x += sin_a;
                quad.v[0].pos.y += cos_a;
                quad.v[1].pos.x -= cos_a;
                quad.v[1].pos.y += sin_a;
                quad.v[2].pos.x -= sin_a;
                quad.v[2].pos.y -= cos_a;
                quad.v[3].pos.x += cos_a;
                quad.v[3].pos.y -= sin_a;
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * (depth - sc->size_m[i][j])));
            }
        }
    }
}

/* Same code as fx_grid24_draw, with other field offsets and constants. */
/*
 * Draws the 24 x 16 grid effect (placed by fx_grid24_place) as rotated
 * textured squares: first the 24 ring points of the rows that are running, then
 * the grid points whose second progress counter is inside (0, 0x4000). Every
 * point is transformed into view space and drawn at its scale, turned by an
 * angle that depends on its row, sorted by depth. `view3d` supplies the view
 * matrix (+0x230) of the effect's work area.
 */
typedef struct FxGrid24DrawR1Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x1584];
    /* 0x158C */ s32 row_prog[24];
    /* 0x15EC */ u8 pad15EC[0x14];
    /* 0x1600 */ u8 row_color[3];
    /* 0x1603 */ u8 pad1603[0x601];
    /* 0x1C04 */ s32 prog_b[24][16];
    /* 0x2204 */ u8 pad2204[0xC];
    /* 0x2210 */ u8 g_color[3];
} FxGrid24DrawR1Work;

typedef struct FxGrid24DrawR1Scratch {
    /* 0x000 */ u8 pad0[0xD80];
    /* 0xD80 */ Vec row_pos[24];
    /* 0xEA0 */ f32 row_y[24];
    /* 0xF00 */ u8 row_alpha[24];
    /* 0xF18 */ Vec pos[24][16];
    /* 0x2118 */ f32 y[24][16];
    /* 0x2718 */ u8 alpha[24][16];
} FxGrid24DrawR1Scratch;

static void fx_grid24_draw_r1(FxOrbView* view3d, FxGrid24DrawR1Work* w, FxGrid24DrawR1Scratch* s)
{
    s32 row_angle;
    GfxOT* ot;
    FxQuad1C quad;
    FxProjSlot proj;
    GfxPrim dead;
    Vec cen_view;
    f32 depth;
    s32 i;
    s32 j;
    s32 angle;
    f32 sprite_r;
    f32 sin_a;
    f32 cos_a;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.count_m1 = 3;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex, 0);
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
    for (i = 0; i < 24; i++) {
        if (w->row_prog[i] > 0) {
            row_angle = i * 0x6580;
            angle = row_angle + (i % 5) * 0x6983;
            cr = w->row_color[0];
            cg = w->row_color[1];
            cb = w->row_color[2];
            ca = s->row_alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&s->row_pos[i], view3d->view, &proj.pos, &depth);
            cen_view = proj.pos;
            sprite_r = s->row_y[i];
            sin_a = sprite_r * math_sin(angle - 0x2000);
            cos_a = sprite_r * math_sin(angle + 0x2000);
            quad.v[0].pos = cen_view;
            quad.v[1].pos = cen_view;
            quad.v[2].pos = cen_view;
            quad.v[3].pos = cen_view;
            quad.v[0].pos.x = quad.v[0].pos.x + sin_a;
            quad.v[0].pos.y = quad.v[0].pos.y + cos_a;
            quad.v[1].pos.x = quad.v[1].pos.x - cos_a;
            quad.v[1].pos.y = quad.v[1].pos.y + sin_a;
            quad.v[2].pos.x = quad.v[2].pos.x - sin_a;
            quad.v[2].pos.y = quad.v[2].pos.y - cos_a;
            quad.v[3].pos.x = quad.v[3].pos.x + cos_a;
            quad.v[3].pos.y = quad.v[3].pos.y - sin_a;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
        }
    }
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 16; j++) {
            if (w->prog_b[i][j] > 0 && w->prog_b[i][j] < 0x4000) {
                angle = i * 0x6580 + (i % 5) * 0x6983;
                cr = w->g_color[0];
                cg = w->g_color[1];
                cb = w->g_color[2];
                ca = s->alpha[i][j];
                quad.color.r = cr;
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = ca;
                math_world_to_view(&s->pos[i][j], view3d->view, &proj.pos, &depth);
                cen_view = proj.pos;
                sprite_r = s->y[i][j];
                sin_a = sprite_r * math_sin(angle - 0x2000);
                cos_a = sprite_r * math_sin(angle + 0x2000);
                quad.v[0].pos = cen_view;
                quad.v[1].pos = cen_view;
                quad.v[2].pos = cen_view;
                quad.v[3].pos = cen_view;
                quad.v[0].pos.x = quad.v[0].pos.x + sin_a;
                quad.v[0].pos.y = quad.v[0].pos.y + cos_a;
                quad.v[1].pos.x = quad.v[1].pos.x - cos_a;
                quad.v[1].pos.y = quad.v[1].pos.y + sin_a;
                quad.v[2].pos.x = quad.v[2].pos.x - sin_a;
                quad.v[2].pos.y = quad.v[2].pos.y - cos_a;
                quad.v[3].pos.x = quad.v[3].pos.x + cos_a;
                quad.v[3].pos.y = quad.v[3].pos.y - sin_a;
                gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}

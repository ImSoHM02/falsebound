/* Same code as fx_vz069_water_draw, with other field offsets and constants. */
/*
 * Draws z069's water surface (fx_vz069_water_place): 16 x 16 quads, each first as a textured quad (tex[3], blend
 * mode 1, colour wcol with the corner alphas, the texture tiled twice and scrolled by 0.01 per frame), then as a
 * screen-copy quad (fx_quad_texture mode 2, colour wcol2 with the second alphas) whose texture coordinates come from
 * the second layer's points (fx_quad_screen_uv2) and whose positions are the surface quad's. Both sorted by the
 * surface quad's depth.
 */
typedef struct FxVz069WaterDrawZ042Work {
    /* 0x000 */ GameTexBuf* tex[6];
    /* 0x018 */ u8 pad18[0x88];
    /* 0x0A0 */ s32 frame;
    /* 0x0A4 */ u8 padA4[0x20];
    /* 0x0C4 */ u8 wcol[4];
    /* 0x0C8 */ u8 padC8;
    /* 0x0C9 */ u8 wcol2[3];
} FxVz069WaterDrawZ042Work;

typedef struct FxVz069WaterDrawZ042Scratch {
    /* 0x000 */ Vec grid[17][17];
    /* 0xD8C */ Vec grid2[17][17];
    /* 0x1B18 */ u8 galpha[17][17];
    /* 0x1C39 */ u8 galpha2[17][17];
} FxVz069WaterDrawZ042Scratch;

static void fx_vz069_water_draw_z042(FxOrbView* view3d, FxVz069WaterDrawZ042Work* w, FxVz069WaterDrawZ042Scratch* s)
{
    FxQuadT q;
    FxQuadT qs;
    Vec pts[4];
    f32 depth_a;
    f32 depth_b;
    s32 i;
    s32 j;
    GfxOT* ot;
    f32 u_start;
    f32 scroll;
    f32 u_end;
    f32 zero = 0.0f;

    scroll = 0.01f * (f32)w->frame;
    ot = gfx_get_ot();
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    qs.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    qs.q.hdr.count_m1 = 3;
    qs.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    qs.q.hdr.tex_layers = 0;
    qs.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    qs.q.hdr.next = NULL;
    prim_set_mtx(&qs.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex[3], 0, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    fx_quad_texture(&qs.q, w->tex[3], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    u_start = zero + scroll;
    u_end = 2.0f + scroll;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            q.q.v[0].color.r = w->wcol[0];
            q.q.v[0].color.g = w->wcol[1];
            q.q.v[0].color.b = w->wcol[2];
            q.q.v[0].color.a = s->galpha[i][j];
            q.q.v[1].color.r = w->wcol[0];
            q.q.v[1].color.g = w->wcol[1];
            q.q.v[1].color.b = w->wcol[2];
            q.q.v[1].color.a = s->galpha[i + 1][j];
            q.q.v[2].color.r = w->wcol[0];
            q.q.v[2].color.g = w->wcol[1];
            q.q.v[2].color.b = w->wcol[2];
            q.q.v[2].color.a = s->galpha[i + 1][j + 1];
            q.q.v[3].color.r = w->wcol[0];
            q.q.v[3].color.g = w->wcol[1];
            q.q.v[3].color.b = w->wcol[2];
            q.q.v[3].color.a = s->galpha[i][j + 1];
            pts[0] = s->grid[i][j];
            pts[1] = s->grid[i + 1][j];
            pts[2] = s->grid[i + 1][j + 1];
            pts[3] = s->grid[i][j + 1];
            math_prim_to_view(pts, view3d->view, &q.q.hdr, &depth_a);
            q.q.v[0].uv.u = u_start;
            q.q.v[0].uv.v = u_end;
            q.q.v[1].uv.u = u_end;
            q.q.v[1].uv.v = u_end;
            q.q.v[2].uv.u = u_end;
            q.q.v[2].uv.v = u_start;
            q.q.v[3].uv.u = u_start;
            q.q.v[3].uv.v = u_start;
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth_a));
            qs.q.v[0].color.r = w->wcol2[0];
            qs.q.v[0].color.g = w->wcol2[1];
            qs.q.v[0].color.b = w->wcol2[2];
            qs.q.v[0].color.a = s->galpha2[i][j];
            qs.q.v[1].color.r = w->wcol2[0];
            qs.q.v[1].color.g = w->wcol2[1];
            qs.q.v[1].color.b = w->wcol2[2];
            qs.q.v[1].color.a = s->galpha2[i + 1][j];
            qs.q.v[2].color.r = w->wcol2[0];
            qs.q.v[2].color.g = w->wcol2[1];
            qs.q.v[2].color.b = w->wcol2[2];
            qs.q.v[2].color.a = s->galpha2[i + 1][j + 1];
            qs.q.v[3].color.r = w->wcol2[0];
            qs.q.v[3].color.g = w->wcol2[1];
            qs.q.v[3].color.b = w->wcol2[2];
            qs.q.v[3].color.a = s->galpha2[i][j + 1];
            pts[0] = s->grid2[i][j];
            pts[1] = s->grid2[i + 1][j];
            pts[2] = s->grid2[i + 1][j + 1];
            pts[3] = s->grid2[i][j + 1];
            math_prim_to_view(pts, view3d->view, &qs.q.hdr, &depth_b);
            fx_quad_screen_uv2(&qs.q, 0, 0.0f);
            qs.q.v[0].pos = q.q.v[0].pos;
            qs.q.v[1].pos = q.q.v[1].pos;
            qs.q.v[2].pos = q.q.v[2].pos;
            qs.q.v[3].pos = q.q.v[3].pos;
            gfx_submit(&qs.q.hdr, ot, (u32)(4.0f * depth_a));
        }
    }
}

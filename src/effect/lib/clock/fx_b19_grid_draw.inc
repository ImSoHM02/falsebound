/*
 * Draws the grid of the b019 family (b019, z010) placed by fx_b19_grid_place: 12 x 12 textured cells round the centre
 * (moved to view space), each a quad of the grid colour with the grid alpha and a 1/6-wide window of the texture
 * (u from 1 + 2 * row / 12, v from 2 * column / 12). While the wave runs the corners are the placed points; otherwise
 * each cell is a flat cell-size square at its point. Once the clock breaks up (mode 2) each corner also wobbles on an
 * ellipse of half the cell size by its own running seed. Two two-vertex prims are set up and never drawn.
 */
static void fx_b19_grid_draw(FxWaveHost230* host, FxB19Work* w, FxB19Scratch* s)
{
    s32 ang0;
    FxRect1C rect;
    FxRect1C rect2;
    FxQuad1C quad;
    Vec corners[4];
    Vec shake[4];
    FxPrim1 dead;
    f32 depth[2];
    GfxOT* ot;
    GameTexBuf* tex;
    s32 j;
    s32 spin;
    f32 hx;
    f32 hy;
    f32 du;
    f32 u;
    f32 v;
    s32 i;
    u8 alpha;
    s32 spin0;
    s32 ang1;
    s32 ang2;
    s32 ang3;
    u8 cr;
    u8 cg;
    u8 cb;
    s32 seed;

    ot = gfx_get_ot();
    spin = w->spin2;
    hx = 0.5f * w->cell.x;
    hy = 0.5f * w->cell.y;
    seed = 0x8532;
    du = 0.16666667f;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    rect.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    rect.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    rect.hdr.count_m1 = 1;
    rect.hdr.tex_layers = 0;
    rect.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    rect.hdr.next = NULL;
    prim_set_mtx(&rect.hdr, 1);
    rect2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_RECT;
    rect2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X2;
    rect2.hdr.count_m1 = 1;
    rect2.hdr.tex_layers = 0;
    rect2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X2;
    rect2.hdr.next = NULL;
    prim_set_mtx(&rect2.hdr, 1);
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    tex = w->tex[3];
    prim_set_tex_keep_mode(&quad.hdr, tex, 0);
    prim_set_tex(&quad.hdr, tex, 0, 2, 2, 1, 1);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    tex = w->tex[3];
    prim_set_tex_keep_mode(&rect.hdr, tex, 0);
    prim_set_tex(&rect.hdr, tex, 0, 2, 2, 1, 1);
    rect.v[0].uv.u = 1.0f;
    rect.v[0].uv.v = 0.0f;
    rect.v[1].uv.u = 3.0f;
    rect.v[1].uv.v = 2.0f;
    prim_set_blend_mode(&rect.hdr, 0);
    tex = w->tex[3];
    prim_set_tex_keep_mode(&rect2.hdr, tex, 0);
    prim_set_tex(&rect2.hdr, tex, 0, 2, 2, 1, 1);
    rect2.v[0].uv.u = 1.0f;
    rect2.v[0].uv.v = 0.0f;
    rect2.v[1].uv.u = 3.0f;
    rect2.v[1].uv.v = 2.0f;
    prim_set_blend_mode(&rect2.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    prim_set_flag_bits(&rect.hdr, 0x40000);
    prim_set_flag_bits(&rect2.hdr, 0x40000);
    math_world_to_view(&w->org, host->view, &dead.pos, depth);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            spin0 = spin * (seed % 6);
            ang1 = spin * (seed % 5) + 0x4358;
            ang2 = spin * (seed % 7) + 0x3314;
            ang3 = spin * (seed % 4) + 0x7872;
            alpha = s->galpha;
            if (alpha != 0) {
                u = 1.0f + 2.0f * (f32)i / 12.0f;
                v = 2.0f * (f32)j / 12.0f;
                cr = w->gcol[0];
                cg = w->gcol[1];
                cb = w->gcol[2];
                quad.color.r = cr;
                quad.color.g = cg;
                quad.color.b = cb;
                quad.color.a = alpha;
                quad.v[0].uv.u = u;
                quad.v[0].uv.v = v;
                quad.v[1].uv.u = u + du;
                quad.v[1].uv.v = v;
                quad.v[2].uv.u = u + du;
                quad.v[2].uv.v = v + du;
                quad.v[3].uv.u = u;
                quad.v[3].uv.v = v + du;
                if (w->wave != 0) {
                    corners[0] = s->pts[i][j];
                    corners[1] = s->pts[i + 1][j];
                    corners[2] = s->pts[i + 1][j + 1];
                    corners[3] = s->pts[i][j + 1];
                } else {
                    corners[0] = s->pts[i][j];
                    corners[1] = s->pts[i][j];
                    corners[2] = s->pts[i][j];
                    corners[3] = s->pts[i][j];
                    corners[1].x += w->cell.x;
                    corners[2].x += w->cell.x;
                    corners[2].y += w->cell.y;
                    corners[3].y += w->cell.y;
                }
                if (w->mode > 1) {
                    ang0 = spin0 + seed;
                    shake[0].x = hx * math_sin(ang0);
                    shake[0].y = hy * math_sin(ang0);
                    shake[0].z = hx * math_sin(ang0 + 0x4000);
                    ang1 += seed;
                    shake[1].x = hx * math_sin(ang1);
                    shake[1].y = hy * math_sin(ang1);
                    shake[1].z = hx * math_sin(ang1 + 0x4000);
                    ang2 += seed;
                    shake[2].x = hx * math_sin(ang2);
                    shake[2].y = hy * math_sin(ang2);
                    shake[2].z = hx * math_sin(ang2 + 0x4000);
                    ang3 += seed;
                    shake[3].x = hx * math_sin(ang3);
                    shake[3].y = hy * math_sin(ang3);
                    shake[3].z = hx * math_sin(ang3 + 0x4000);
                    PSVECAdd(&shake[0], &corners[0], &corners[0]);
                    PSVECAdd(&shake[1], &corners[1], &corners[1]);
                    PSVECAdd(&shake[2], &corners[2], &corners[2]);
                    PSVECAdd(&shake[3], &corners[3], &corners[3]);
                }
                PSVECAdd(&dead.pos, &corners[0], &quad.v[0].pos);
                PSVECAdd(&dead.pos, &corners[1], &quad.v[1].pos);
                PSVECAdd(&dead.pos, &corners[2], &quad.v[2].pos);
                PSVECAdd(&dead.pos, &corners[3], &quad.v[3].pos);
                gfx_submit(&quad.hdr, ot, 0);
                seed += 0x9863;
            }
        }
    }
}

/* Same code as fx_scrgrid_draw, with other field offsets and constants. */
/* z171: matrix at +0x4C0 and tables at +0x508 (the object's g[4][16][33]), texture mode 8. */
/*
 * Screen-space grid of the b032 family (fn_82_23C8, 5 modules): a 16 x 32 mesh of textured quads round the
 * projected anchor point (s->pt). The offsets are four tables of 16 rows x 33 columns (g[0]/g[1]: x and y of
 * the vertices, g[2]/g[3]: x and y of the screen-copy lookup points). Row 0 is a fan of 16 quads over column
 * pairs round the anchor; row i > 0 draws one quad per cell between rows i - 1 and i. Each quad takes its
 * lookup coordinates from fx_quad_screen_uv; the colour is w->rgb with the alpha of w->alpha[i] (inner edge)
 * and w->alpha[i + 1] (outer edge).
 */
typedef struct FxScrgridDrawR3Work {
    /* 0x0000 */ u8 pad0[0x40];
    /* 0x0040 */ GameTexBuf* tex;
    /* 0x0044 */ u8 pad44[0x5C - 0x44];
    /* 0x005C */ f32 prio;
    /* 0x0060 */ u8 pad60[0x4C0 - 0x60];
    /* 0x04C0 */ Mtx mtx;
    /* 0x04F0 */ u8 pad4F0[0x508 - 0x4F0];
    /* 0x0508 */ f32 g[4][16][33];
    /* 0x2608 */ u8 pad2608[0x2624 - 0x2608];
    /* 0x2624 */ u8 rgb[3];
    /* 0x2627 */ u8 pad2627;
    /* 0x2628 */ u8 alpha[17];
    /* 0x2639 */ u8 pad2639[0x2850 - 0x2639];
    /* 0x2850 */ s32 flag;
} FxScrgridDrawR3Work;

typedef struct FxScrgridDrawR3Scratch {
    /* 0x000 */ u8 pad0[0x1B44];
    /* 0x1B44 */ Vec pt;
} FxScrgridDrawR3Scratch;

static void fx_scrgrid_draw_r3(void* unused, FxScrgridDrawR3Work* w, FxScrgridDrawR3Scratch* s)
{
    FxQuadT quad;
    GfxPrim dead;
    FxProjSlot24 proj;
    Vec corners[4];
    f32 depth;
    u8 cr;
    u8 cg;
    u8 cb;
    s32 j;
    s32 i;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    if (w->flag == 0) {
        fx_quad_texture(&quad.q, w->tex, 8, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        fx_quad_texture(&quad.q, w->tex, 8, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    }
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    math_world_to_view(&s->pt, w->mtx, &proj.pos, &depth);
    for (i = 0; i < 16; i++) {
        cr = w->rgb[0];
        cg = w->rgb[1];
        cb = w->rgb[2];
        if (i == 0) {
            cr = w->rgb[0];
            cg = w->rgb[1];
            cb = w->rgb[2];
            quad.q.v[0].color.r = cr;
            quad.q.v[0].color.g = cg;
            quad.q.v[0].color.b = cb;
            quad.q.v[0].color.a = w->alpha[i];
            quad.q.v[1].color.r = cr;
            quad.q.v[1].color.g = cg;
            quad.q.v[1].color.b = cb;
            quad.q.v[1].color.a = w->alpha[i + 1];
            quad.q.v[2].color.r = cr;
            quad.q.v[2].color.g = cg;
            quad.q.v[2].color.b = cb;
            quad.q.v[2].color.a = w->alpha[i + 1];
            quad.q.v[3].color.r = cr;
            quad.q.v[3].color.g = cg;
            quad.q.v[3].color.b = cb;
            quad.q.v[3].color.a = w->alpha[i + 1];
            for (j = 0; j < 32; j += 2) {
                corners[0] = proj.pos;
                corners[1] = proj.pos;
                corners[2] = proj.pos;
                corners[3] = proj.pos;
                corners[1].x += w->g[2][i][j];
                corners[1].y += w->g[3][i][j];
                corners[2].x += w->g[2][i][j + 1];
                corners[2].y += w->g[3][i][j + 1];
                corners[3].x += w->g[2][i][j + 2];
                corners[3].y += w->g[3][i][j + 2];
                fx_quad_screen_uv(&quad.q, corners, 1.0f);
                quad.q.v[0].pos = proj.pos;
                quad.q.v[1].pos = proj.pos;
                quad.q.v[2].pos = proj.pos;
                quad.q.v[3].pos = proj.pos;
                quad.q.v[1].pos.x += w->g[0][i][j];
                quad.q.v[1].pos.y += w->g[1][i][j];
                quad.q.v[2].pos.x += w->g[0][i][j + 1];
                quad.q.v[2].pos.y += w->g[1][i][j + 1];
                quad.q.v[3].pos.x += w->g[0][i][j + 2];
                quad.q.v[3].pos.y += w->g[1][i][j + 2];
                gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * w->prio));
            }
        } else {
            quad.q.v[0].color.r = cr;
            quad.q.v[0].color.g = cg;
            quad.q.v[0].color.b = cb;
            quad.q.v[0].color.a = w->alpha[i];
            quad.q.v[1].color.r = cr;
            quad.q.v[1].color.g = cg;
            quad.q.v[1].color.b = cb;
            quad.q.v[1].color.a = w->alpha[i];
            quad.q.v[2].color.r = cr;
            quad.q.v[2].color.g = cg;
            quad.q.v[2].color.b = cb;
            quad.q.v[2].color.a = w->alpha[i + 1];
            quad.q.v[3].color.r = cr;
            quad.q.v[3].color.g = cg;
            quad.q.v[3].color.b = cb;
            quad.q.v[3].color.a = w->alpha[i + 1];
            for (j = 0; j < 32; j++) {
                corners[0] = proj.pos;
                corners[1] = proj.pos;
                corners[2] = proj.pos;
                corners[3] = proj.pos;
                corners[0].x += w->g[2][i - 1][j];
                corners[0].y += w->g[3][i - 1][j];
                corners[1].x += w->g[2][i - 1][j + 1];
                corners[1].y += w->g[3][i - 1][j + 1];
                corners[2].x += w->g[2][i][j + 1];
                corners[2].y += w->g[3][i][j + 1];
                corners[3].x += w->g[2][i][j];
                corners[3].y += w->g[3][i][j];
                fx_quad_screen_uv(&quad.q, corners, 1.0f);
                quad.q.v[0].pos = proj.pos;
                quad.q.v[1].pos = proj.pos;
                quad.q.v[2].pos = proj.pos;
                quad.q.v[3].pos = proj.pos;
                quad.q.v[0].pos.x += w->g[0][i - 1][j];
                quad.q.v[0].pos.y += w->g[1][i - 1][j];
                quad.q.v[1].pos.x += w->g[0][i - 1][j + 1];
                quad.q.v[1].pos.y += w->g[1][i - 1][j + 1];
                quad.q.v[2].pos.x += w->g[0][i][j + 1];
                quad.q.v[2].pos.y += w->g[1][i][j + 1];
                quad.q.v[3].pos.x += w->g[0][i][j];
                quad.q.v[3].pos.y += w->g[1][i][j];
                gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * w->prio));
            }
        }
    }
}

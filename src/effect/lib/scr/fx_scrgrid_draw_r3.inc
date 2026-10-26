/* Retargeted from fx_scrgrid_draw (same code at other offsets and constants). */
/* z171: matrix at +0x4C0 and tables at +0x508 (the object's g[4][16][33]), texture mode 8. */
/*
 * Screen-space grid of the b032 family (fn_82_23C8, 5 modules): a 16 x 32 mesh of textured quads round the
 * projected anchor point (s->pt). The offsets are four tables of 16 rows x 33 columns (g[0]/g[1]: x and y of
 * the vertices, g[2]/g[3]: x and y of the screen-copy lookup points). Row 0 is a fan of 16 quads over column
 * pairs round the anchor; row i > 0 draws one quad per cell between rows i - 1 and i. Each quad takes its
 * lookup coordinates from fx_quad_screen_uv; the colour is w->rgb with the alpha of w->alpha[i] (inner edge)
 * and w->alpha[i + 1] (outer edge).
 */
typedef struct FxScrGridWork_fxscrgriddrawr3 {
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
} FxScrGridWork_fxscrgriddrawr3;

typedef struct FxScrGridScratch_fxscrgriddrawr3 {
    /* 0x000 */ u8 pad0[0x1B44];
    /* 0x1B44 */ Vec pt;
} FxScrGridScratch_fxscrgriddrawr3;

static void fx_scrgrid_draw_r3(void* unused, FxScrGridWork_fxscrgriddrawr3* w, FxScrGridScratch_fxscrgriddrawr3* s)
{
    FxQuadT q;
    GfxPrim dead;
    FxProjSlot24 vpx;
    Vec p[4];
    f32 depth;
    u8 cr;
    u8 cg;
    u8 cb;
    s32 j;
    s32 i;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    if (w->flag == 0) {
        fx_quad_texture(&q.q, w->tex, 8, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        fx_quad_texture(&q.q, w->tex, 8, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    }
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    math_world_to_view(&s->pt, w->mtx, &vpx.pos, &depth);
    for (i = 0; i < 16; i++) {
        cr = w->rgb[0];
        cg = w->rgb[1];
        cb = w->rgb[2];
        if (i == 0) {
            /* The fan row reloads the colour (the frontend then shares all three loads with the loop top). */
            cr = w->rgb[0];
            cg = w->rgb[1];
            cb = w->rgb[2];
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->alpha[i];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->alpha[i + 1];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->alpha[i + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->alpha[i + 1];
            for (j = 0; j < 32; j += 2) {
                p[0] = vpx.pos;
                p[1] = vpx.pos;
                p[2] = vpx.pos;
                p[3] = vpx.pos;
                p[1].x += w->g[2][i][j];
                p[1].y += w->g[3][i][j];
                p[2].x += w->g[2][i][j + 1];
                p[2].y += w->g[3][i][j + 1];
                p[3].x += w->g[2][i][j + 2];
                p[3].y += w->g[3][i][j + 2];
                fx_quad_screen_uv(&q.q, p, 1.0f);
                q.q.v[0].pos = vpx.pos;
                q.q.v[1].pos = vpx.pos;
                q.q.v[2].pos = vpx.pos;
                q.q.v[3].pos = vpx.pos;
                q.q.v[1].pos.x += w->g[0][i][j];
                q.q.v[1].pos.y += w->g[1][i][j];
                q.q.v[2].pos.x += w->g[0][i][j + 1];
                q.q.v[2].pos.y += w->g[1][i][j + 1];
                q.q.v[3].pos.x += w->g[0][i][j + 2];
                q.q.v[3].pos.y += w->g[1][i][j + 2];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->prio));
            }
        } else {
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->alpha[i];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->alpha[i];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->alpha[i + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->alpha[i + 1];
            for (j = 0; j < 32; j++) {
                p[0] = vpx.pos;
                p[1] = vpx.pos;
                p[2] = vpx.pos;
                p[3] = vpx.pos;
                p[0].x += w->g[2][i - 1][j];
                p[0].y += w->g[3][i - 1][j];
                p[1].x += w->g[2][i - 1][j + 1];
                p[1].y += w->g[3][i - 1][j + 1];
                p[2].x += w->g[2][i][j + 1];
                p[2].y += w->g[3][i][j + 1];
                p[3].x += w->g[2][i][j];
                p[3].y += w->g[3][i][j];
                fx_quad_screen_uv(&q.q, p, 1.0f);
                q.q.v[0].pos = vpx.pos;
                q.q.v[1].pos = vpx.pos;
                q.q.v[2].pos = vpx.pos;
                q.q.v[3].pos = vpx.pos;
                q.q.v[0].pos.x += w->g[0][i - 1][j];
                q.q.v[0].pos.y += w->g[1][i - 1][j];
                q.q.v[1].pos.x += w->g[0][i - 1][j + 1];
                q.q.v[1].pos.y += w->g[1][i - 1][j + 1];
                q.q.v[2].pos.x += w->g[0][i][j + 1];
                q.q.v[2].pos.y += w->g[1][i][j + 1];
                q.q.v[3].pos.x += w->g[0][i][j];
                q.q.v[3].pos.y += w->g[1][i][j];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->prio));
            }
        }
    }
}

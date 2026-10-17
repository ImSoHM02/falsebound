/* Retargeted from fx_scrgrid_draw (same code at other offsets and constants). */
/* z171: tables and matrix 0x3FC bytes later (g at +0x484, matrix g[15] at +0x4C0), texture mode 8. */
/*
 * Screen-space grid of the b032 family (fn_82_23C8, 5 modules): a 16 x 32 mesh of textured quads round the
 * projected anchor point (s->pt). The offsets are four tables of 16 rows x 33 columns that follow each other
 * (x and y of the vertices at +0x88 and +0x8C8, then x and y of the screen-copy lookup points at +0x1108 and
 * +0x1948); the code walks them with a pointer per column, and the last row reads one row past the end of
 * each table, into the next one, as the original does. Row 0 of the first table overlaps the object's matrix
 * (+0xCC) and is never read (the matrix is addressed inside `g`). The first row is a fan of 16 quads
 * over column pairs, the other rows draw one quad per cell. Each quad takes its lookup coordinates from
 * fx_quad_screen_uv; the colour is w->rgb with the alpha of w->alpha[row] (top edge) and w->alpha[row + 1]
 * (bottom edge). `gb` is the start of the object seen as floats (the tables sit at fixed offsets from it).
 */
typedef struct FxScrGridWork_fxscrgriddrawr3 {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ GameTexBuf* tex;
    /* 0x044 */ u8 pad44[0x18];
    /* 0x05C */ f32 prio;
    /* 0x060 */ u8 pad60[0x424];
    /* 0x484 */ f32 g[2146];
    /* 0x260C */ u8 pad260C[0x18];
    /* 0x2624 */ u8 rgb[3];
    /* 0x2627 */ u8 pad2627;
    /* 0x2628 */ u8 alpha[17];
    /* 0x2639 */ u8 pad2639[0x217];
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
    GfxOT* ot;
    FxProjSlot vpx;
    Vec p[4];
    f32 depth;
    f32* gb;
    f32* rp;
    f32* cp;
    u8 cr;
    u8 cg;
    u8 cb;
    s32 i;
    s32 j;

    gb = &w->g[0] - 34;
    ot = fn_800A1998();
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
    math_world_to_view(&s->pt, (f32(*)[4])&w->g[15], &vpx.pos, &depth);
    rp = gb;
    for (i = 0; i < 16; i++) {
        cr = w->rgb[0];
        cg = w->rgb[1];
        cb = w->rgb[2];
        if (i == 0) {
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
            cp = rp;
            for (j = 0; j < 32; j += 2) {
                p[1] = vpx.pos;
                p[2] = vpx.pos;
                p[3] = vpx.pos;
                p[0] = vpx.pos;
                p[1].x += cp[1123];
                p[1].y += cp[1651];
                p[2].x += cp[1124];
                p[2].y += cp[1652];
                p[3].x += cp[1125];
                p[3].y += cp[1653];
                fx_quad_screen_uv(&q.q, p, 1.0f);
                q.q.v[1].pos = vpx.pos;
                q.q.v[2].pos = vpx.pos;
                q.q.v[3].pos = vpx.pos;
                q.q.v[0].pos = vpx.pos;
                q.q.v[1].pos.x += cp[67];
                q.q.v[1].pos.y += cp[595];
                q.q.v[2].pos.x += cp[68];
                q.q.v[2].pos.y += cp[596];
                q.q.v[3].pos.x += cp[69];
                q.q.v[3].pos.y += cp[597];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->prio));
                cp += 2;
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
            cp = rp;
            for (j = 0; j < 32; j++) {
                p[0] = vpx.pos;
                p[1] = vpx.pos;
                p[2] = vpx.pos;
                p[3] = vpx.pos;
                p[0].x += cp[1090];
                p[0].y += cp[1618];
                p[1].x += cp[1091];
                p[1].y += cp[1619];
                p[2].x += cp[1124];
                p[2].y += cp[1652];
                p[3].x += cp[1123];
                p[3].y += cp[1651];
                fx_quad_screen_uv(&q.q, p, 1.0f);
                q.q.v[0].pos = vpx.pos;
                q.q.v[1].pos = vpx.pos;
                q.q.v[2].pos = vpx.pos;
                q.q.v[3].pos = vpx.pos;
                q.q.v[0].pos.x += cp[34];
                q.q.v[0].pos.y += cp[562];
                q.q.v[1].pos.x += cp[35];
                q.q.v[1].pos.y += cp[563];
                q.q.v[2].pos.x += cp[68];
                q.q.v[2].pos.y += cp[596];
                q.q.v[3].pos.x += cp[67];
                q.q.v[3].pos.y += cp[595];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * w->prio));
                cp += 1;
            }
        }
        rp += 33;
    }
}

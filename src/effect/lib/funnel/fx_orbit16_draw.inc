/*
 * Draws the 16 streams of fx_orbit16_place (z299 and z257; fn_50_2654) as continuous ribbons: every stream with a live
 * progress is walked point by point (10 segments); each segment projects both ends, builds the strip quad of its width
 * twice (the widened one gives the screen-copy lookup of the vertex colours, the plain one is drawn) and draws the
 * two halves of the strip (outer edge to centre line and back). From the second segment on the strip starts at the
 * previous segment end corners, so the ribbon has no gaps. Colour 0x80 on the centre line, the work colour (scaled
 * by the alpha of the point in blend mode 2) on the edges.
 */
typedef struct FxOrbit16DrawWork {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x68 - 0x8];
    /* 0x068 */ s32 prog[16];
    /* 0x0A8 */ u8 padA8[0xF8 - 0xA8];
    /* 0x0F8 */ f32 kw;
    /* 0x0FC */ u8 cr;
    /* 0x0FD */ u8 cg;
    /* 0x0FE */ u8 cb;
    /* 0x0FF */ u8 amax;
    /* 0x100 */ s32 blend;
} FxOrbit16DrawWork;

typedef struct FxOrbit16DrawScratch {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec pts[16][11];
    /* 0x850 */ f32 size[16][11];
    /* 0xB10 */ u8 alpha[16][11];
} FxOrbit16DrawScratch;

static void fx_orbit16_draw(FxWaveHost230* host, FxOrbit16DrawWork* w, FxOrbit16DrawScratch* s)
{
    FxQuadT q;
    Vec sc[4];
    Vec cur[4];
    Vec prev[4];
    Vec b;
    Vec a;
    Vec pb;
    f32 zr[2];
    FxPrim1 dead;
    f32 wd;
    GfxOT* ot;
    s32 i;
    s32 k;
    u8 r;
    u8 g;
    u8 bl;
    u8 a0;
    u8 a1;

    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.tag = 0x78;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex, 2, 0, w->blend, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        if (w->prog[i] > 0) {
            for (k = 0; k < 10; k++) {
                if (w->blend == 2) {
                    r = FX_DIV(w->cr * s->alpha[i][k], w->amax);
                    g = FX_DIV(w->cg * s->alpha[i][k], w->amax);
                    bl = FX_DIV(w->cb * s->alpha[i][k], w->amax);
                    a0 = s->alpha[i][k];
                    a1 = s->alpha[i][k + 1];
                } else {
                    r = w->cr;
                    g = w->cg;
                    bl = w->cb;
                    a0 = s->alpha[i][k];
                    a1 = s->alpha[i][k + 1];
                }
                math_world_to_view(&s->pts[i][k], host->view, &dead.pos, &zr[0]);
                a = dead.pos;
                math_world_to_view(&s->pts[i][k + 1], host->view, &dead.pos, &zr[1]);
                b = dead.pos;
                if (k == 0) {
                    wd = s->size[i][k] * w->kw;
                    fx_strip_quad(cur, a, b, zr, wd, wd);
                    sc[0] = cur[0];
                    sc[1] = cur[1];
                    sc[2] = cur[2];
                    sc[3] = cur[3];
                    fx_quad_screen_uv(&q.q, sc, 1.0f);
                    wd = s->size[i][k];
                    fx_strip_quad(cur, a, b, zr, wd, wd);
                    q.q.v[0].color.r = 0x80;
                    q.q.v[0].color.g = 0x80;
                    q.q.v[0].color.b = 0x80;
                    q.q.v[0].color.a = a0;
                    q.q.v[1].color.r = r;
                    q.q.v[1].color.g = g;
                    q.q.v[1].color.b = bl;
                    q.q.v[1].color.a = a0;
                    q.q.v[2].color.r = r;
                    q.q.v[2].color.g = g;
                    q.q.v[2].color.b = bl;
                    q.q.v[2].color.a = a1;
                    q.q.v[3].color.r = 0x80;
                    q.q.v[3].color.g = 0x80;
                    q.q.v[3].color.b = 0x80;
                    q.q.v[3].color.a = a1;
                    q.q.v[0].pos = cur[0];
                    q.q.v[1].pos = a;
                    q.q.v[2].pos = b;
                    q.q.v[3].pos = cur[3];
                    gfx_submit(&q.q.hdr, ot, 0);
                    q.q.v[0].color.r = r;
                    q.q.v[0].color.g = g;
                    q.q.v[0].color.b = bl;
                    q.q.v[0].color.a = a0;
                    q.q.v[1].color.r = 0x80;
                    q.q.v[1].color.g = 0x80;
                    q.q.v[1].color.b = 0x80;
                    q.q.v[1].color.a = a0;
                    q.q.v[2].color.r = 0x80;
                    q.q.v[2].color.g = 0x80;
                    q.q.v[2].color.b = 0x80;
                    q.q.v[2].color.a = a1;
                    q.q.v[3].color.r = r;
                    q.q.v[3].color.g = g;
                    q.q.v[3].color.b = bl;
                    q.q.v[3].color.a = a1;
                    q.q.v[0].pos = a;
                    q.q.v[1].pos = cur[1];
                    q.q.v[2].pos = cur[2];
                    q.q.v[3].pos = b;
                    gfx_submit(&q.q.hdr, ot, 0);
                } else {
                    wd = s->size[i][k] * w->kw;
                    fx_strip_quad(cur, pb, b, zr, wd, wd);
                    sc[0] = cur[0];
                    sc[1] = cur[1];
                    sc[2] = cur[2];
                    sc[3] = cur[3];
                    fx_quad_screen_uv(&q.q, sc, 1.0f);
                    wd = s->size[i][k];
                    fx_strip_quad(cur, pb, b, zr, wd, wd);
                    q.q.v[0].color.r = 0x80;
                    q.q.v[0].color.g = 0x80;
                    q.q.v[0].color.b = 0x80;
                    q.q.v[0].color.a = a0;
                    q.q.v[1].color.r = r;
                    q.q.v[1].color.g = g;
                    q.q.v[1].color.b = bl;
                    q.q.v[1].color.a = a0;
                    q.q.v[2].color.r = r;
                    q.q.v[2].color.g = g;
                    q.q.v[2].color.b = bl;
                    q.q.v[2].color.a = a1;
                    q.q.v[3].color.r = 0x80;
                    q.q.v[3].color.g = 0x80;
                    q.q.v[3].color.b = 0x80;
                    q.q.v[3].color.a = a1;
                    q.q.v[0].pos = prev[3];
                    q.q.v[1].pos = pb;
                    q.q.v[2].pos = b;
                    q.q.v[3].pos = cur[3];
                    gfx_submit(&q.q.hdr, ot, 0);
                    q.q.v[0].color.r = r;
                    q.q.v[0].color.g = g;
                    q.q.v[0].color.b = bl;
                    q.q.v[0].color.a = a0;
                    q.q.v[1].color.r = 0x80;
                    q.q.v[1].color.g = 0x80;
                    q.q.v[1].color.b = 0x80;
                    q.q.v[1].color.a = a0;
                    q.q.v[2].color.r = 0x80;
                    q.q.v[2].color.g = 0x80;
                    q.q.v[2].color.b = 0x80;
                    q.q.v[2].color.a = a1;
                    q.q.v[3].color.r = r;
                    q.q.v[3].color.g = g;
                    q.q.v[3].color.b = bl;
                    q.q.v[3].color.a = a1;
                    q.q.v[0].pos = pb;
                    q.q.v[1].pos = prev[2];
                    q.q.v[2].pos = cur[2];
                    q.q.v[3].pos = b;
                    gfx_submit(&q.q.hdr, ot, 0);
                }
                pb = b;
                prev[0] = cur[0];
                prev[1] = cur[1];
                prev[2] = cur[2];
                prev[3] = cur[3];
            }
        }
    }
}

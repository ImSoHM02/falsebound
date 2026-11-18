/*
 * Draws the 16 streams of fx_orbit16_place (z299 and z257; fn_50_2654) as continuous ribbons: every stream with a live
 * progress is walked point by point (10 segments). Each segment projects both ends, builds the strip quad of its width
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
    Vec glow_quad[4];
    Vec cur[4];
    Vec prev[4];
    Vec end_b;
    Vec end_a;
    Vec prev_end;
    f32 seg_depth[2];
    FxPrim1 dead;
    f32 width;
    GfxOT* ot;
    s32 i;
    s32 k;
    u8 col_r;
    u8 col_g;
    u8 col_b;
    u8 alpha0;
    u8 alpha1;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    fx_quad_texture(&q.q, w->tex, 2, 0, w->blend, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        if (w->prog[i] > 0) {
            for (k = 0; k < 10; k++) {
                if (w->blend == 2) {
                    col_r = FX_DIV(w->cr * s->alpha[i][k], w->amax);
                    col_g = FX_DIV(w->cg * s->alpha[i][k], w->amax);
                    col_b = FX_DIV(w->cb * s->alpha[i][k], w->amax);
                    alpha0 = s->alpha[i][k];
                    alpha1 = s->alpha[i][k + 1];
                } else {
                    col_r = w->cr;
                    col_g = w->cg;
                    col_b = w->cb;
                    alpha0 = s->alpha[i][k];
                    alpha1 = s->alpha[i][k + 1];
                }
                math_world_to_view(&s->pts[i][k], host->view, &dead.pos, &seg_depth[0]);
                end_a = dead.pos;
                math_world_to_view(&s->pts[i][k + 1], host->view, &dead.pos, &seg_depth[1]);
                end_b = dead.pos;
                if (k == 0) {
                    width = s->size[i][k] * w->kw;
                    fx_strip_quad(cur, end_a, end_b, seg_depth, width, width);
                    glow_quad[0] = cur[0];
                    glow_quad[1] = cur[1];
                    glow_quad[2] = cur[2];
                    glow_quad[3] = cur[3];
                    fx_quad_screen_uv(&q.q, glow_quad, 1.0f);
                    width = s->size[i][k];
                    fx_strip_quad(cur, end_a, end_b, seg_depth, width, width);
                    q.q.v[0].color.r = 0x80;
                    q.q.v[0].color.g = 0x80;
                    q.q.v[0].color.b = 0x80;
                    q.q.v[0].color.a = alpha0;
                    q.q.v[1].color.r = col_r;
                    q.q.v[1].color.g = col_g;
                    q.q.v[1].color.b = col_b;
                    q.q.v[1].color.a = alpha0;
                    q.q.v[2].color.r = col_r;
                    q.q.v[2].color.g = col_g;
                    q.q.v[2].color.b = col_b;
                    q.q.v[2].color.a = alpha1;
                    q.q.v[3].color.r = 0x80;
                    q.q.v[3].color.g = 0x80;
                    q.q.v[3].color.b = 0x80;
                    q.q.v[3].color.a = alpha1;
                    q.q.v[0].pos = cur[0];
                    q.q.v[1].pos = end_a;
                    q.q.v[2].pos = end_b;
                    q.q.v[3].pos = cur[3];
                    gfx_submit(&q.q.hdr, ot, 0);
                    q.q.v[0].color.r = col_r;
                    q.q.v[0].color.g = col_g;
                    q.q.v[0].color.b = col_b;
                    q.q.v[0].color.a = alpha0;
                    q.q.v[1].color.r = 0x80;
                    q.q.v[1].color.g = 0x80;
                    q.q.v[1].color.b = 0x80;
                    q.q.v[1].color.a = alpha0;
                    q.q.v[2].color.r = 0x80;
                    q.q.v[2].color.g = 0x80;
                    q.q.v[2].color.b = 0x80;
                    q.q.v[2].color.a = alpha1;
                    q.q.v[3].color.r = col_r;
                    q.q.v[3].color.g = col_g;
                    q.q.v[3].color.b = col_b;
                    q.q.v[3].color.a = alpha1;
                    q.q.v[0].pos = end_a;
                    q.q.v[1].pos = cur[1];
                    q.q.v[2].pos = cur[2];
                    q.q.v[3].pos = end_b;
                    gfx_submit(&q.q.hdr, ot, 0);
                } else {
                    width = s->size[i][k] * w->kw;
                    fx_strip_quad(cur, prev_end, end_b, seg_depth, width, width);
                    glow_quad[0] = cur[0];
                    glow_quad[1] = cur[1];
                    glow_quad[2] = cur[2];
                    glow_quad[3] = cur[3];
                    fx_quad_screen_uv(&q.q, glow_quad, 1.0f);
                    width = s->size[i][k];
                    fx_strip_quad(cur, prev_end, end_b, seg_depth, width, width);
                    q.q.v[0].color.r = 0x80;
                    q.q.v[0].color.g = 0x80;
                    q.q.v[0].color.b = 0x80;
                    q.q.v[0].color.a = alpha0;
                    q.q.v[1].color.r = col_r;
                    q.q.v[1].color.g = col_g;
                    q.q.v[1].color.b = col_b;
                    q.q.v[1].color.a = alpha0;
                    q.q.v[2].color.r = col_r;
                    q.q.v[2].color.g = col_g;
                    q.q.v[2].color.b = col_b;
                    q.q.v[2].color.a = alpha1;
                    q.q.v[3].color.r = 0x80;
                    q.q.v[3].color.g = 0x80;
                    q.q.v[3].color.b = 0x80;
                    q.q.v[3].color.a = alpha1;
                    q.q.v[0].pos = prev[3];
                    q.q.v[1].pos = prev_end;
                    q.q.v[2].pos = end_b;
                    q.q.v[3].pos = cur[3];
                    gfx_submit(&q.q.hdr, ot, 0);
                    q.q.v[0].color.r = col_r;
                    q.q.v[0].color.g = col_g;
                    q.q.v[0].color.b = col_b;
                    q.q.v[0].color.a = alpha0;
                    q.q.v[1].color.r = 0x80;
                    q.q.v[1].color.g = 0x80;
                    q.q.v[1].color.b = 0x80;
                    q.q.v[1].color.a = alpha0;
                    q.q.v[2].color.r = 0x80;
                    q.q.v[2].color.g = 0x80;
                    q.q.v[2].color.b = 0x80;
                    q.q.v[2].color.a = alpha1;
                    q.q.v[3].color.r = col_r;
                    q.q.v[3].color.g = col_g;
                    q.q.v[3].color.b = col_b;
                    q.q.v[3].color.a = alpha1;
                    q.q.v[0].pos = prev_end;
                    q.q.v[1].pos = prev[2];
                    q.q.v[2].pos = cur[2];
                    q.q.v[3].pos = end_b;
                    gfx_submit(&q.q.hdr, ot, 0);
                }
                prev_end = end_b;
                prev[0] = cur[0];
                prev[1] = cur[1];
                prev[2] = cur[2];
                prev[3] = cur[3];
            }
        }
    }
}

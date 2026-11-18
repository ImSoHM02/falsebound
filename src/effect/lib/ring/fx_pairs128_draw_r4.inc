/* Same code as fx_pairs128_draw, with other field offsets and constants. */
/*
 * Draws the 128 spark pairs of fx_pairs128_place while their progress is inside (0, 0x4000): both points are moved
 * to view space and the pair becomes one textured strip between them (fx_strip_quad, widths size and 0.7 * size);
 * the texture cell (x, y, w, h in texels of a tw x th atlas) is set once, the colour is the work colour with the
 * spark alpha on the first end and alpha 0 on the second.
 */
typedef struct FxPairs128DrawR4Work {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x1B3C];
    /* 0x1B50 */ s32 prog[128];
    /* 0x1D50 */ u8 pad1D50[0x124];
    /* 0x1E74 */ u8 col[3];
    /* 0x1E77 */ u8 pad1E77;
    /* 0x1E78 */ f32 tw;
    /* 0x1E7C */ f32 th;
    /* 0x1E80 */ s16 cx;
    /* 0x1E82 */ s16 cy;
    /* 0x1E84 */ s16 cw;
    /* 0x1E86 */ s16 ch;
} FxPairs128DrawR4Work;

typedef struct FxPairs128DrawR4Scratch {
    /* 0x000 */ u8 pad0[0x125C];
    /* 0x125C */ Vec pts[128][2];
    /* 0x1E5C */ f32 size[128];
    /* 0x205C */ u8 alpha[128];
} FxPairs128DrawR4Scratch;

static void fx_pairs128_draw_r4(FxWaveHost230* host, FxPairs128DrawR4Work* w, FxPairs128DrawR4Scratch* s)
{
    FxQuadT quad;
    Vec corners[4];
    FxPrim1 dead;
    GfxOT* ot;
    f32 depth[2];
    Vec ends[2];
    f32 v1;
    f32 u1;
    f32 v0;
    f32 u0;
    s32 i;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    v1 = (f32)(w->cy + w->ch) / w->th;
    u0 = (f32)w->cx / w->tw;
    u1 = (f32)(w->cx + w->cw) / w->tw;
    v0 = (f32)w->cy / w->th;
    prim_set_tex_keep_mode(&quad.q.hdr, w->tex, 0);
    quad.q.v[0].uv.u = u0;
    quad.q.v[0].uv.v = v0;
    quad.q.v[1].uv.u = u1;
    quad.q.v[1].uv.v = v0;
    quad.q.v[2].uv.u = u1;
    quad.q.v[2].uv.v = v1;
    quad.q.v[3].uv.u = u0;
    quad.q.v[3].uv.v = v1;
    prim_set_blend_mode(&quad.q.hdr, 1);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            quad.q.v[0].color.r = cr;
            quad.q.v[0].color.g = cg;
            quad.q.v[0].color.b = cb;
            quad.q.v[0].color.a = ca;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            quad.q.v[1].color.r = cr;
            quad.q.v[1].color.g = cg;
            quad.q.v[1].color.b = cb;
            quad.q.v[1].color.a = ca;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = 0;
            quad.q.v[2].color.r = cr;
            quad.q.v[2].color.g = cg;
            quad.q.v[2].color.b = cb;
            quad.q.v[2].color.a = ca;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = 0;
            quad.q.v[3].color.r = cr;
            quad.q.v[3].color.g = cg;
            quad.q.v[3].color.b = cb;
            quad.q.v[3].color.a = ca;
            math_world_to_view(&s->pts[i][0], host->view, &dead.pos, &depth[0]);
            ends[0] = dead.pos;
            math_world_to_view(&s->pts[i][1], host->view, &dead.pos, &depth[1]);
            ends[1] = dead.pos;
            fx_strip_quad(corners, ends[0], ends[1], depth, s->size[i], 0.7f * s->size[i]);
            quad.q.v[0].pos = corners[0];
            quad.q.v[1].pos = corners[1];
            quad.q.v[2].pos = corners[2];
            quad.q.v[3].pos = corners[3];
            gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}

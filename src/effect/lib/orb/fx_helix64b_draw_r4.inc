/* Same code as fx_helix64b_draw, with other field offsets and constants. */
/*
 * Draws the helix of fx_helix64b_place while it is live: the helix origin is moved to view space and every
 * one of the 64 points becomes a textured strip from the origin to the point (fx_strip_quad, widths ka / kb of
 * the scratch), the colour running from colour A (with the helix alpha) at the origin to colour B (alpha 0) at
 * the point.
 */
typedef struct FxHelix64bDrawR4Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x780];
    /* 0x788 */ u8 col_a[3];
    /* 0x78B */ u8 col_b[3];
} FxHelix64bDrawR4Work;

typedef struct FxHelix64bDrawR4Scratch {
    /* 0x000 */ u8 pad0[0x4478];
    /* 0x4478 */ Vec org;
    /* 0x4484 */ Vec pts[48];
    /* 0x46C4 */ s32 live;
    /* 0x46C8 */ u8 alpha;
    /* 0x46C9 */ u8 pad46C9[0x3];
    /* 0x46CC */ f32 width_a;
    /* 0x46D0 */ f32 width_b;
} FxHelix64bDrawR4Scratch;

static void fx_helix64b_draw_r4(FxWaveHost230* host, FxHelix64bDrawR4Work* w, FxHelix64bDrawR4Scratch* s)
{
    FxQuadT quad;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 depth[2];
    Vec pe[2]; /* view-space ends: origin, point */
    Vec end_a;
    Vec end_b;
    f32 width_a;
    f32 width_b;
    Vec* vp; /* out-parameter of the origin's projection */
    f32* zp; /* depth out of the points' projections */
    GfxOT* ot;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 cr2;
    u8 cg2;
    u8 cb2;
    u8 ca2;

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
    prim_set_tex_keep_mode(&quad.q.hdr, w->tex, 0);
    quad.q.v[0].uv.u = 0.0f;
    quad.q.v[0].uv.v = 0.0f;
    quad.q.v[1].uv.u = 1.0f;
    quad.q.v[1].uv.v = 0.0f;
    quad.q.v[2].uv.u = 1.0f;
    quad.q.v[2].uv.v = 1.0f;
    quad.q.v[3].uv.u = 0.0f;
    quad.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.q.hdr, 1);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    vp = &dead.pos;
    zp = &depth[1];
    if (s->live != 0) {
        width_a = s->width_a;
        width_b = s->width_b;
        math_world_to_view(&s->org, host->view, vp, &depth[0]);
        pe[0] = dead.pos;
        for (k = 0; k < 48; k++) {
            cr = w->col_a[0];
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = s->alpha;
            cr2 = w->col_b[0];
            cg2 = w->col_b[1];
            cb2 = w->col_b[2];
            ca2 = 0;
            quad.q.v[0].color.r = cr;
            quad.q.v[0].color.g = cg;
            quad.q.v[0].color.b = cb;
            quad.q.v[0].color.a = ca;
            quad.q.v[1].color.r = cr;
            quad.q.v[1].color.g = cg;
            quad.q.v[1].color.b = cb;
            quad.q.v[1].color.a = ca;
            quad.q.v[2].color.r = cr2;
            quad.q.v[2].color.g = cg2;
            quad.q.v[2].color.b = cb2;
            quad.q.v[2].color.a = ca2;
            quad.q.v[3].color.r = cr2;
            quad.q.v[3].color.g = cg2;
            quad.q.v[3].color.b = cb2;
            quad.q.v[3].color.a = ca2;
            math_world_to_view(&s->pts[k], host->view, &dead.pos, zp);
            pe[1] = dead.pos;
            end_b = pe[1];
            end_a = pe[0];
            fx_strip_quad(out, end_a, end_b, depth, width_a, width_b);
            quad.q.v[0].pos = out[0];
            quad.q.v[1].pos = out[1];
            quad.q.v[2].pos = out[2];
            quad.q.v[3].pos = out[3];
            gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}

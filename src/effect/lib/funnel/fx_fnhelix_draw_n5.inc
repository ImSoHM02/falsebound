/* Retargeted from fx_fnhelix_draw_n4 (same code at other offsets and constants). */
/* Retargeted from fx_fnhelix_draw_n3 (same code at other offsets and constants). */
/* Retargeted from fx_fnhelix_draw (same code at other offsets and constants). */
/*
 * Draws the two helices of a funnel (fx_funnel_helix2 placed the 64 points each) while the first one is live:
 * the helix origin is moved to view space and every point becomes a textured strip from the origin to the point
 * (fx_strip_quad; widths k12c[j] / k134[j] times the helix progress), the colour running from colour A (with the
 * helix alpha) at the origin to colour B (alpha 0) at the point.
 */
typedef struct FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn4_fxfnhelixdrawn5 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x58];
    /* 0x060 */ s32 live;
    /* 0x064 */ s32 total;
    /* 0x068 */ u8 pad68[0xC0];
    /* 0x128 */ s32 n[2];
    /* 0x130 */ u8 pad130[0x4];
    /* 0x134 */ s32 fade[2];
    /* 0x13C */ u8 pad13C[0x1C];
    /* 0x158 */ f32 k12c[2];
    /* 0x160 */ f32 k134[2];
    /* 0x168 */ u8 cw[6][2];
} FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn4_fxfnhelixdrawn5;

typedef struct FxFnHelixScratch_fxfnhelixdrawn4_fxfnhelixdrawn5 {
    /* 0x000 */ u8 pad0[0x690];
    /* 0x690 */ Vec org[2];
    /* 0x6A8 */ Vec pts[2][64];
    /* 0xCA8 */ u8 alpha[2];
} FxFnHelixScratch_fxfnhelixdrawn4_fxfnhelixdrawn5;

static void fx_fnhelix_draw_n5(FxWaveHost230* host, FxFnHelixDrawWork_fxfnhelixdrawn3_fxfnhelixdrawn4_fxfnhelixdrawn5* w, FxFnHelixScratch_fxfnhelixdrawn4_fxfnhelixdrawn5* s)
{
    FxQuadT q;
    f32 zr[2];
    Vec pv[2];
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 wa;
    f32 wb;
    u8 c0;
    u8 c1;
    u8 c2;
    u8 al;
    u8 c3;
    u8 c4;
    u8 c5;
    GfxOT* ot;
    s32 k;
    s32 j;
    s32 cnt;

    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    cnt = 2;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    if (w->live + 1 < w->total) {
        cnt = 1;
    }
    for (j = 0; j < cnt; j++) {
        if (w->n[0] > 0 && w->fade[0] > 0) {
            wa = (w->k12c[j] * (f32)w->n[j]) / 16384.0f;
            wb = (w->k134[j] * (f32)w->n[j]) / 16384.0f;
            math_world_to_view(&s->org[j], host->view, &dead.pos, &zr[0]);
            pv[0] = dead.pos;
            for (k = 0; k < 64; k++) {
                c0 = w->cw[0][j];
                c1 = w->cw[1][j];
                c2 = w->cw[2][j];
                al = s->alpha[j];
                c3 = w->cw[3][j];
                c4 = w->cw[4][j];
                c5 = w->cw[5][j];
                q.q.v[0].color.r = c0;
                q.q.v[0].color.g = c1;
                q.q.v[0].color.b = c2;
                q.q.v[0].color.a = al;
                q.q.v[1].color.r = c0;
                q.q.v[1].color.g = c1;
                q.q.v[1].color.b = c2;
                q.q.v[1].color.a = al;
                q.q.v[2].color.r = c3;
                q.q.v[2].color.g = c4;
                q.q.v[2].color.b = c5;
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = c3;
                q.q.v[3].color.g = c4;
                q.q.v[3].color.b = c5;
                q.q.v[3].color.a = 0;
                math_world_to_view(&s->pts[j][k], host->view, &dead.pos, &zr[1]);
                pv[1] = dead.pos;
                fx_strip_quad(out, pv[0], pv[1], zr, wa, wb);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
            }
        }
    }
}

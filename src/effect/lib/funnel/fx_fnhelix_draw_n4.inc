/* Same code as fx_fnhelix_draw_n3, with other field offsets and constants. */
/* Same code as fx_fnhelix_draw, with other field offsets and constants. */
/*
 * Draws the two helices of a funnel (fx_funnel_helix2 placed the 64 points each) while the first one is live:
 * the helix origin is moved to view space and every point becomes a textured strip from the origin to the point
 * (fx_strip_quad; widths width_a[j] / width_b[j] times the helix progress), the colour running from colour A (with the
 * helix alpha) at the origin to colour B (alpha 0) at the point.
 */
typedef struct FxFnhelixDrawN3N4Work {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x60 - 0x8];
    /* 0x060 */ s32 live;     /* the first helix is drawn alone while live + 1 < total */
    /* 0x064 */ s32 total;
    /* 0x068 */ u8 pad68[0x11C - 0x68];
    /* 0x11C */ s32 n[2];
    /* 0x124 */ u8 pad124[0x4];
    /* 0x128 */ s32 fade[2];
    /* 0x130 */ u8 pad130[0x1C];
    /* 0x14C */ f32 width_a[2];
    /* 0x154 */ f32 width_b[2];
    /* 0x15C */ u8 cw[6][2];
} FxFnhelixDrawN3N4Work;

typedef struct FxFnhelixDrawN4Scratch {
    /* 0x000 */ u8 pad0[0x13A4];
    /* 0x13A4 */ Vec org[2];
    /* 0x13BC */ Vec pts[2][64];
    /* 0x19BC */ u8 alpha[2];
} FxFnhelixDrawN4Scratch;

static void fx_fnhelix_draw_n4(FxWaveHost230* host, FxFnhelixDrawN3N4Work* w, FxFnhelixDrawN4Scratch* s)
{
    FxQuadT q;
    f32 seg_depth[2];
    Vec seg_view[2];
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 width_a;
    f32 width_b;
    u8 head_r;
    u8 head_g;
    u8 head_b;
    u8 head_a;
    u8 tail_r;
    u8 tail_g;
    u8 tail_b;
    GfxOT* ot;
    s32 k;
    s32 j;
    s32 cnt;

    ot = gfx_get_ot();
    cnt = 2;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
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
            width_a = (w->width_a[j] * (f32)w->n[j]) / 16384.0f;
            width_b = (w->width_b[j] * (f32)w->n[j]) / 16384.0f;
            math_world_to_view(&s->org[j], host->view, &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            for (k = 0; k < 64; k++) {
                head_r = w->cw[0][j];
                head_g = w->cw[1][j];
                head_b = w->cw[2][j];
                head_a = s->alpha[j];
                tail_r = w->cw[3][j];
                tail_g = w->cw[4][j];
                tail_b = w->cw[5][j];
                q.q.v[0].color.r = head_r;
                q.q.v[0].color.g = head_g;
                q.q.v[0].color.b = head_b;
                q.q.v[0].color.a = head_a;
                q.q.v[1].color.r = head_r;
                q.q.v[1].color.g = head_g;
                q.q.v[1].color.b = head_b;
                q.q.v[1].color.a = head_a;
                q.q.v[2].color.r = tail_r;
                q.q.v[2].color.g = tail_g;
                q.q.v[2].color.b = tail_b;
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = tail_r;
                q.q.v[3].color.g = tail_g;
                q.q.v[3].color.b = tail_b;
                q.q.v[3].color.a = 0;
                math_world_to_view(&s->pts[j][k], host->view, &dead.pos, &seg_depth[1]);
                seg_view[1] = dead.pos;
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width_a, width_b);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}

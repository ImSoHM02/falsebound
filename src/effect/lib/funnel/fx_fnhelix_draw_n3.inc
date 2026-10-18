/* Retargeted from fx_fnhelix_draw (same code at other offsets and constants). */
/*
 * z088 variant: the second helix is left out while ke4 + 1 < ke8 (the original's loop count).
 * Draws the two helices of a funnel (fx_funnel_helix2 placed the 64 points each) while the first one is live:
 * the helix origin is moved to view space and every point becomes a textured strip from the origin to the point
 * (fx_strip_quad; widths k12c[j] / k134[j] times the helix progress), the colour running from colour A (with the
 * helix alpha) at the origin to colour B (alpha 0) at the point.
 */
typedef struct FxFnHelixDrawWork_fxfnhelixdrawn3 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0xDC];
    /* 0x0E4 */ s32 ke4;        /* the second helix is drawn only while ke4 + 1 >= ke8 */
    /* 0x0E8 */ s32 ke8;
    /* 0x0EC */ u8 padEC[0xA8];
    /* 0x194 */ s32 n[2];
    /* 0x19C */ u8 pad19C[0x4];
    /* 0x1A0 */ s32 fade[2];
    /* 0x1A8 */ u8 pad1A8[0x1C];
    /* 0x1C4 */ f32 k12c[2];
    /* 0x1CC */ f32 k134[2];
    /* 0x1D4 */ u8 cw[6][2];
} FxFnHelixDrawWork_fxfnhelixdrawn3;

static void fx_fnhelix_draw_n3(FxWaveHost230* host, FxFnHelixDrawWork_fxfnhelixdrawn3* w, FxFnHelixScratch* s)
{
    FxQuadT q;
    GfxPrim dead;
    f32 zr[2];
    Vec vp;
    Vec pc;
    FxProjSlot tmpx;
    Vec cur;
    Vec a;
    Vec b;
    Vec out[4];
    f32 wa;
    f32 wb;
    s32 j;
    s32 k;
    s32 cnt;
    GfxOT* ot;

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
    cnt = 2;
    if (w->ke4 + 1 < w->ke8) {
        cnt = 1;
    }
    for (j = 0; j < cnt; j++) {
        if (w->n[0] > 0 && w->fade[0] > 0) {
            wa = (w->k12c[j] * (f32)w->n[j]) / 16384.0f;
            wb = (w->k134[j] * (f32)w->n[j]) / 16384.0f;
            math_world_to_view(&s->org[j], host->view, &tmpx.pos, &zr[0]);
            vp = tmpx.pos;
            pc = vp;
            for (k = 0; k < 64; k++) {
                q.q.v[0].color.r = w->cw[0][j];
                q.q.v[0].color.g = w->cw[1][j];
                q.q.v[0].color.b = w->cw[2][j];
                q.q.v[0].color.a = s->alpha[j];
                q.q.v[1].color.r = w->cw[0][j];
                q.q.v[1].color.g = w->cw[1][j];
                q.q.v[1].color.b = w->cw[2][j];
                q.q.v[1].color.a = s->alpha[j];
                q.q.v[2].color.r = w->cw[3][j];
                q.q.v[2].color.g = w->cw[4][j];
                q.q.v[2].color.b = w->cw[5][j];
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = w->cw[3][j];
                q.q.v[3].color.g = w->cw[4][j];
                q.q.v[3].color.b = w->cw[5][j];
                q.q.v[3].color.a = 0;
                math_world_to_view(&s->pts[j][k], host->view, &tmpx.pos, &zr[1]);
                cur = tmpx.pos;
                b = tmpx.pos;
                a = vp;
                fx_strip_quad(out, a, b, zr, wa, wb);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
            }
        }
    }
}

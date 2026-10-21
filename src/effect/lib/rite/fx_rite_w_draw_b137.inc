/* b137's copy of fx_rite_w_draw: 12 helices of 32 points at b137's offsets, through the view at +0x290. */
/*
 * Draws the two spiral helices of the rite (fx_rite_w_place) that are live: the helix origin is moved to
 * view space and every one of its 64 points becomes a textured strip from the origin to the point
 * (fx_strip_quad, widths wa_w / wb_w), coloured from the first colour (with the helix alpha) to the second.
 */
typedef struct FxRiteWork_fxritewdrawb137 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x484];
    /* 0x48C */ Vec org_w[12]; /* helix origins (b137 keeps them in the work area: FxWaveWork_b137.pos5d0) */
    /* 0x51C */ u8 pad51C[0x8C];
    /* 0x5A8 */ f32 wa_w[12];
    /* 0x5D8 */ f32 wb_w[12];
    /* 0x608 */ u8 pad608[0xC];
    /* 0x614 */ u8 cw[6][12];
} FxRiteWork_fxritewdrawb137;

typedef struct FxRiteScratch_fxritewdrawb137 {
    /* 0x000 */ u8 pad0[0x2F50];
    /* 0x2F50 */ Vec helix_w[12][32];
    /* 0x4150 */ s32 live_w[12];
    /* 0x4180 */ u8 alpha_w[12];
} FxRiteScratch_fxritewdrawb137;

static void fx_rite_w_draw_b137(FxWaveHost* host, FxRiteWork_fxritewdrawb137* w, FxRiteScratch_fxritewdrawb137* s)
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
    s32 i;
    s32 k;
    GfxOT* ot;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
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
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (i = 0; i < 12; i++) {
        if (s->live_w[i] != 0) {
            wa = w->wa_w[i];
            wb = w->wb_w[i];
            math_world_to_view(&w->org_w[i], host->view, &tmpx.pos, &zr[0]);
            vp = tmpx.pos;
            pc = vp;
            for (k = 0; k < 32; k++) {
                cr = w->cw[0][i];
                cg = w->cw[1][i];
                cb = w->cw[2][i];
                ca = s->alpha_w[i];
                q.q.v[0].color.r = cr;
                q.q.v[0].color.g = cg;
                q.q.v[0].color.b = cb;
                q.q.v[0].color.a = ca;
                cr = w->cw[0][i];
                cg = w->cw[1][i];
                cb = w->cw[2][i];
                ca = s->alpha_w[i];
                q.q.v[1].color.r = cr;
                q.q.v[1].color.g = cg;
                q.q.v[1].color.b = cb;
                q.q.v[1].color.a = ca;
                cr = w->cw[3][i];
                cg = w->cw[4][i];
                cb = w->cw[5][i];
                ca = 0;
                q.q.v[2].color.r = cr;
                q.q.v[2].color.g = cg;
                q.q.v[2].color.b = cb;
                q.q.v[2].color.a = ca;
                cr = w->cw[3][i];
                cg = w->cw[4][i];
                cb = w->cw[5][i];
                ca = 0;
                q.q.v[3].color.r = cr;
                q.q.v[3].color.g = cg;
                q.q.v[3].color.b = cb;
                q.q.v[3].color.a = ca;
                math_world_to_view(&s->helix_w[i][k], host->view, &tmpx.pos, &zr[1]);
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

/* b137's copy of fx_rite_w_draw: 12 helices of 32 points at b137's offsets, through the view at +0x290. */
/*
 * Draws the two spiral helices of the rite (fx_rite_w_place) that are live: the helix origin is moved to
 * view space and every one of its 64 points becomes a textured strip from the origin to the point
 * (fx_strip_quad, widths wa_w / wb_w), coloured from the first colour (with the helix alpha) to the second.
 */
typedef struct FxRiteWDrawB137Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x484];
    /* 0x48C */ Vec org_w[12]; /* helix origins (b137 keeps them in the work area: FxWaveB137Work.helix_pos) */
    /* 0x51C */ u8 pad51C[0x8C];
    /* 0x5A8 */ f32 wa_w[12];
    /* 0x5D8 */ f32 wb_w[12];
    /* 0x608 */ u8 pad608[0xC];
    /* 0x614 */ u8 cw[6][12];
} FxRiteWDrawB137Work;

typedef struct FxRiteWDrawB137Scratch {
    /* 0x000 */ u8 pad0[0x2F50];
    /* 0x2F50 */ Vec helix_w[12][32];
    /* 0x4150 */ s32 live_w[12];
    /* 0x4180 */ u8 alpha_w[12];
} FxRiteWDrawB137Scratch;

static void fx_rite_w_draw_b137(FxWaveHost* host, FxRiteWDrawB137Work* w, FxRiteWDrawB137Scratch* s)
{
    FxQuadT q;
    f32 seg_depth[2];
    Vec seg_view[2];
    Vec end_a;
    Vec end_b;
    Vec out[4];
    FxPrim1 dead;
    f32 width_a;
    f32 width_b;
    GfxOT* ot;
    s32 k;
    s32 i;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 tail_r;
    u8 tail_g;
    u8 tail_b;

    ot = gfx_get_ot();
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
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 12; i++) {
        if (s->live_w[i] != 0) {
            width_a = w->wa_w[i];
            width_b = w->wb_w[i];
            math_world_to_view(&w->org_w[i], host->view, &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            for (k = 0; k < 32; k++) {
                cr = w->cw[0][i];
                cg = w->cw[1][i];
                cb = w->cw[2][i];
                ca = s->alpha_w[i];
                tail_r = w->cw[3][i];
                tail_g = w->cw[4][i];
                tail_b = w->cw[5][i];
                q.q.v[0].color.r = cr;
                q.q.v[0].color.g = cg;
                q.q.v[0].color.b = cb;
                q.q.v[0].color.a = ca;
                q.q.v[1].color.r = cr;
                q.q.v[1].color.g = cg;
                q.q.v[1].color.b = cb;
                q.q.v[1].color.a = ca;
                q.q.v[2].color.r = tail_r;
                q.q.v[2].color.g = tail_g;
                q.q.v[2].color.b = tail_b;
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = tail_r;
                q.q.v[3].color.g = tail_g;
                q.q.v[3].color.b = tail_b;
                q.q.v[3].color.a = 0;
                math_world_to_view(&s->helix_w[i][k], host->view, &dead.pos, &seg_depth[1]);
                seg_view[1] = dead.pos;
                end_b = dead.pos;
                end_a = seg_view[0];
                fx_strip_quad(out, end_a, end_b, seg_depth, width_a, width_b);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}

/* z061's copy of fx_wave_helices_draw: the work offsets of z061, and the helices drawn through the work area's matrix
 * w->mtx[w->tgt16[e]] instead of the host's view (the host is unused). */
/*
 * Draws the 16 helices of the wave field (fx_wave_helices built their 32 points each) whose progress n16 is
 * in (0, 0x4000): the helix position is moved to view space, and every one of its points becomes a textured
 * strip from the helix position to the point (fx_strip_quad, widths wa16/wb16 of the helix), the colour
 * running from the helix colour A (with the helix alpha) at the position to colour B (alpha 0) at the point.
 */
typedef struct FxWaveHelicesDrawZ061Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x70];
    /* 0x078 */ Mtx mtx[6];
    /* 0x198 */ s32 tgt16[16]; /* the target of each ring */
    /* 0x1D8 */ u8 pad1D8[0x77C - 0x1D8];
    /* 0x77C */ Vec helix_pos[16];
    /* 0x83C */ s32 n16[16];
    /* 0x87C */ u8 pad87C[0x74];
    /* 0x8F0 */ f32 wa16[16];
    /* 0x930 */ f32 wb16[16];
    /* 0x970 */ u8 pad970[0xC];
    /* 0x97C */ u8 hela_r[16];
    /* 0x98C */ u8 hela_g[16];
    /* 0x99C */ u8 hela_b[16];
    /* 0x9AC */ u8 helb_r[16];
    /* 0x9BC */ u8 helb_g[16];
    /* 0x9CC */ u8 helb_b[16];
} FxWaveHelicesDrawZ061Work;

typedef struct FxWaveHelicesDrawZ061Scratch {
    /* 0x000 */ u8 pad0[0x3F68];
    /* 0x3F68 */ Vec helix[16][32];
    /* 0x5768 */ u8 pad5768[0x40];
    /* 0x57A8 */ u8 helix_alpha[16];
} FxWaveHelicesDrawZ061Scratch;

static void fx_wave_helices_draw_z061(FxWaveHost* host, FxWaveHelicesDrawZ061Work* w, FxWaveHelicesDrawZ061Scratch* s)
{
    FxQuadT q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2]; /* view-space centre and point */
    Vec a;
    Vec b;
    f32 width_a;
    f32 width_b;
    Vec* vp; /* out-parameter of the projections */
    f32* zp; /* depth out of the second projection */
    MtxPtr view_mtx;
    GfxOT* ot;
    s32 k;
    s32 e;
    s32 target;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 cr2;
    u8 cg2;
    u8 cb2;

    ot = gfx_get_ot();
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
    for (e = 0; e < 16; e++) {
        vp = &dead.pos;
        target = w->tgt16[e];
        if (w->n16[e] > 0 && w->n16[e] < 0x4000) {
            view_mtx = w->mtx[target];
            width_a = w->wa16[e];
            width_b = w->wb16[e];
            math_world_to_view(&w->helix_pos[e], view_mtx, vp, &seg_depth[0]);
            seg_view[0] = *vp;
            for (k = 0; k < 32; k++) {
                vp = &dead.pos;
                zp = &seg_depth[1];
                cr = w->hela_r[e];
                cg = w->hela_g[e];
                cb = w->hela_b[e];
                ca = s->helix_alpha[e];
                cr2 = w->helb_r[e];
                cg2 = w->helb_g[e];
                cb2 = w->helb_b[e];
                q.q.v[0].color.r = cr;
                q.q.v[0].color.g = cg;
                q.q.v[0].color.b = cb;
                q.q.v[0].color.a = ca;
                q.q.v[1].color.r = cr;
                q.q.v[1].color.g = cg;
                q.q.v[1].color.b = cb;
                q.q.v[1].color.a = ca;
                q.q.v[2].color.r = cr2;
                q.q.v[2].color.g = cg2;
                q.q.v[2].color.b = cb2;
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = cr2;
                q.q.v[3].color.g = cg2;
                q.q.v[3].color.b = cb2;
                q.q.v[3].color.a = 0;
                math_world_to_view(&s->helix[e][k], view_mtx, vp, zp);
                seg_view[1] = *vp;
                b = seg_view[1];
                a = seg_view[0];
                fx_strip_quad(out, a, b, seg_depth, width_a, width_b);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}

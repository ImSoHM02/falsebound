/* Same code as fx_wave_ring_draw, with other field offsets and constants. */
/*
 * Draws the helix of the wave ring (fx_wave_ring placed its 64 points) while it is live: the ring's origin
 * is moved to view space and every point becomes a textured strip from the origin to the point
 * (fx_strip_quad, widths swa/swb), the colour running from A (alpha = the ring's flag) at the origin to B
 * (alpha 0) at the point.
 */
typedef struct FxWaveRingDrawR1Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0xA30];
    /* 0xA38 */ f32 swa;
    /* 0xA3C */ f32 swb;
    /* 0xA40 */ u8 padA40[0xC];
    /* 0xA4C */ u8 sar;
    /* 0xA4D */ u8 sag;
    /* 0xA4E */ u8 sab;
    /* 0xA4F */ u8 sbr;
    /* 0xA50 */ u8 sbg;
    /* 0xA51 */ u8 sbb;
} FxWaveRingDrawR1Work;

typedef struct FxWaveRingDrawR1Scratch {
    /* 0x000 */ u8 pad0[0x58C8];
    /* 0x58C8 */ Vec origin;
    /* 0x58D4 */ Vec ring[64];
    /* 0x5BD4 */ s32 live;
    /* 0x5BD8 */ u8 flag;
} FxWaveRingDrawR1Scratch;

static void fx_wave_ring_draw_r1(FxWaveHost230* host, FxWaveRingDrawR1Work* w, FxWaveRingDrawR1Scratch* s)
{
    FxQuadT q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2]; /* view-space origin and point */
    Vec a;
    Vec b;
    f32 width_a;
    f32 width_b;
    Vec* vp; /* out-parameter of the projections */
    f32* zp; /* depth out of the second projection */
    GfxOT* ot;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 cr2;
    u8 cg2;
    u8 cb2;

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
    vp = &dead.pos;
    zp = &seg_depth[1];
    if (s->live != 0) {
        width_a = w->swa;
        width_b = w->swb;
        math_world_to_view(&s->origin, host->view, vp, &seg_depth[0]);
        seg_view[0] = *vp;
        for (k = 0; k < 64; k++) {
            vp = &dead.pos;
            cr = w->sar;
            cg = w->sag;
            cb = w->sab;
            ca = s->flag;
            cr2 = w->sbr;
            cg2 = w->sbg;
            cb2 = w->sbb;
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
            math_world_to_view(&s->ring[k], host->view, vp, zp);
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

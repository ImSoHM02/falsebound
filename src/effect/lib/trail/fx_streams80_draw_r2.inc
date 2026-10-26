/* Retargeted from fx_streams80_draw (same code at other offsets and constants). */
/*
 * Draws the 80 streams of the b048 family: stream t is a ribbon through its 7 points (s->pts[t][0..6]) while its
 * progress is inside [0, 0x4000), drawn as six textured strips (fx_strip_quad between neighbouring points, the
 * texture v runs down the stream by 32/128 per segment). The colour and the per-stream alpha are the same for
 * the whole stream; the sort depth is 4 times the depth of the strip's first point.
 */
typedef struct FxStreams80Work_fxstreams80drawr2 {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padC[0x4CC];
    /* 0x4D8 */ s32 prog[48];
    /* 0x598 */ u8 pad598[0xCC];
    /* 0x664 */ f32 width;
    /* 0x668 */ u8 col[3];
} FxStreams80Work_fxstreams80drawr2;

typedef struct FxStreams80Scratch_fxstreams80drawr2 {
    /* 0x000 */ u8 pad0[0x1524];
    /* 0x1524 */ Vec pts[48][7];
    /* 0x24E4 */ u8 pad24E4[0x540];
    /* 0x2A24 */ u8 alpha[48];
} FxStreams80Scratch_fxstreams80drawr2;

static void fx_streams80_draw_r2(FxWaveHost230* host, FxStreams80Work_fxstreams80drawr2* w, FxStreams80Scratch_fxstreams80drawr2* s)
{
    FxQuad1C q;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 zr[2];
    Vec pe[2]; /* view-space ends of the segment */
    Vec a;
    Vec b;
    f32 u0;
    f32 u1;
    Vec* vp; /* out-parameter of the projections */
    f32* zp; /* depth out of the second projection */
    GfxOT* ot;
    s32 i;
    s32 k;
    s16 v;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 48; i++) {
        if (w->prog[i] >= 0 && w->prog[i] < 0x4000) {
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            for (k = 0; k < 6; k++) {
                vp = &dead.pos;
                zp = &zr[1];
                q.v[0].uv.u = 0.0f;
                v = k * 0x20;
                u0 = (f32)v / 128.0f;
                u1 = (f32)(v + 0x20) / 128.0f;
                q.v[0].uv.v = u0;
                q.v[1].uv.u = 1.0f;
                q.v[1].uv.v = u0;
                q.v[2].uv.u = 1.0f;
                q.v[2].uv.v = u1;
                q.v[3].uv.u = 0.0f;
                q.v[3].uv.v = u1;
                math_world_to_view(&s->pts[i][k], host->view, vp, &zr[0]);
                pe[0] = *vp;
                math_world_to_view(&s->pts[i][k + 1], host->view, vp, zp);
                pe[1] = *vp;
                b = pe[1];
                a = pe[0];
                fx_strip_quad(out, a, b, zr, w->width, w->width);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
            }
        }
    }
}

/* Same code as fx_rite_u_draw, with other field offsets and constants. */
/*
 * Draws the nine stacked rings of the rite (fx_rite_u_place): 8 x 16 textured quads between neighbouring
 * rings, scrolled with the frame counter, coloured from colour 1 on the lower ring to colour 2 on the upper
 * ring. Every quad is drawn twice, the second time with the texture mirrored.
 */
typedef struct FxRiteUDrawR1Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[0x1C];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x2C];
    /* 0x050 */ s16 su;
    /* 0x052 */ s16 sv;
    /* 0x054 */ s16 tw;
    /* 0x056 */ s16 th;
    /* 0x058 */ s16 du;
    /* 0x05A */ s16 dv;
    /* 0x05C */ u8 cu1[4];
    /* 0x060 */ u8 cu2[4];
} FxRiteUDrawR1Work;

typedef struct FxRiteUDrawR1Scratch {
    /* 0x000 */ u8 pad0[0x1C4C];
    /* 0x1C4C */ Vec ring_u[9][17];
} FxRiteUDrawR1Scratch;

static void fx_rite_u_draw_r1(FxWaveHost* host, FxRiteUDrawR1Work* w, FxRiteUDrawR1Scratch* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 j;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s16 cell_v;
    s16 u_pos;
    s32 u_end;
    s32 v_end;
    s16 v_pos;
    s32 v_end2;
    s16 v_pos2;
    s16 cell_u;

    ot = gfx_get_ot();
    tsu = w->su * w->frame;
    tsv = w->sv * w->frame;
    cell_u = w->du;
    cell_v = w->dv;
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex0, 0);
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
    q.q.v[0].color.r = w->cu1[0];
    q.q.v[0].color.g = w->cu1[1];
    q.q.v[0].color.b = w->cu1[2];
    q.q.v[0].color.a = w->cu1[3];
    q.q.v[1].color.r = w->cu1[0];
    q.q.v[1].color.g = w->cu1[1];
    q.q.v[1].color.b = w->cu1[2];
    q.q.v[1].color.a = w->cu1[3];
    q.q.v[2].color.r = w->cu2[0];
    q.q.v[2].color.g = w->cu2[1];
    q.q.v[2].color.b = w->cu2[2];
    q.q.v[2].color.a = w->cu2[3];
    q.q.v[3].color.r = w->cu2[0];
    q.q.v[3].color.g = w->cu2[1];
    q.q.v[3].color.b = w->cu2[2];
    q.q.v[3].color.a = w->cu2[3];
    for (j = 0; j < 8; j++) {
        v_pos = j * w->dv - tsv;
        v_end = v_pos + cell_v;
        v_pos2 = (j + 1) * w->dv - tsv;
        v_end2 = v_pos2 + cell_v;
        for (k = 0; k < 16; k++) {
            u_pos = tsu + k * w->du;
            u_end = u_pos + cell_u;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[0].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[1].uv.u = (f32)u_end / (f32)w->tw;
            q.q.v[1].uv.v = (f32)v_pos / (f32)w->th;
            q.q.v[2].uv.u = (f32)u_end / (f32)w->tw;
            q.q.v[2].uv.v = (f32)v_end / (f32)w->th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[3].uv.v = (f32)v_end / (f32)w->th;
            pts[0] = s->ring_u[j][k];
            pts[1] = s->ring_u[j][k + 1];
            pts[2] = s->ring_u[j + 1][k + 1];
            pts[3] = s->ring_u[j + 1][k];
            math_prim_to_view(pts, host->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
            u_pos = k * w->du - tsu;
            u_end = u_pos + cell_u;
            q.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[0].uv.v = (f32)v_pos2 / (f32)w->th;
            q.q.v[1].uv.u = (f32)u_end / (f32)w->tw;
            q.q.v[1].uv.v = (f32)v_pos2 / (f32)w->th;
            q.q.v[2].uv.u = (f32)u_end / (f32)w->tw;
            q.q.v[2].uv.v = (f32)v_end2 / (f32)w->th;
            q.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
            q.q.v[3].uv.v = (f32)v_end2 / (f32)w->th;
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}

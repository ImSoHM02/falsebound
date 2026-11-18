/* Same code as fx_swirl_cyl_draw, with other field offsets and constants. */
/*
 * Draws the two cylinders of the swirl (fx_swirl_cyl_place) once the phase is above 0: 32 x 12 quads of the
 * outer cylinder, textured with the scrolling texture and coloured top (A) to bottom (B) with the first and
 * last ring fading out. Then the same quads again sampling the screen copy (the coordinates come from the
 * inner cylinder), tinted grey-blue. The deepest depth drawn is kept in zmax.
 */
typedef struct FxSwirlCylDrawR1Work {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[0x1C];
    /* 0x020 */ s32 frame;
    /* 0x024 */ u8 pad24[0x14];
    /* 0x038 */ f32 zmax;
    /* 0x03C */ f32 zoff;
    /* 0x040 */ s32 phase;
    /* 0x044 */ u8 pad44[0x1C];
    /* 0x060 */ s16 su;
    /* 0x062 */ s16 sv;
    /* 0x064 */ s16 tw;
    /* 0x066 */ s16 th;
    /* 0x068 */ s16 du;
    /* 0x06A */ s16 dv;
    /* 0x06C */ u8 cA[4];
    /* 0x070 */ u8 cB[4];
} FxSwirlCylDrawR1Work;

typedef struct FxSwirlCylDrawR1Scratch {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ Vec cylA[17][13];
    /* 0xA94 */ Vec cylB[17][13];
} FxSwirlCylDrawR1Scratch;

static void fx_swirl_cyl_draw_r1(FxWaveHost* host, FxSwirlCylDrawR1Work* w, FxSwirlCylDrawR1Scratch* s)
{
    FxQuadT qa;
    FxQuadT qb;
    Vec pts[4];
    f32 depth[2];
    s32 j;
    s32 k;
    GfxOT* ot;
    s16 tsu;
    s16 tsv;
    s16 u_pos;
    s32 u_end;
    s16 v_pos;
    s32 v_end;
    s16 cell_u;
    s16 cell_v;

    ot = gfx_get_ot();
    tsu = (s16)(w->su * w->frame);
    tsv = (s16)(w->sv * w->frame);
    cell_u = w->du;
    cell_v = w->dv;
    qa.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    qa.q.hdr.count_m1 = 3;
    qa.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    qa.q.hdr.tex_layers = 0;
    qa.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    qa.q.hdr.next = NULL;
    prim_set_mtx(&qa.q.hdr, 1);
    qb.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    qb.q.hdr.count_m1 = 3;
    qb.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    qb.q.hdr.tex_layers = 0;
    qb.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    qb.q.hdr.next = NULL;
    prim_set_mtx(&qb.q.hdr, 1);
    prim_set_tex_keep_mode(&qa.q.hdr, w->tex0, 0);
    qa.q.v[0].uv.u = 0.0f;
    qa.q.v[0].uv.v = 0.0f;
    qa.q.v[1].uv.u = 1.0f;
    qa.q.v[1].uv.v = 0.0f;
    qa.q.v[2].uv.u = 1.0f;
    qa.q.v[2].uv.v = 1.0f;
    qa.q.v[3].uv.u = 0.0f;
    qa.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&qa.q.hdr, 1);
    fx_quad_texture(&qb.q, w->tex0, 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    prim_set_flag_bits(&qa.q.hdr, 0x40000);
    prim_set_flag_bits(&qb.q.hdr, 0x40000);
    if (w->phase > 0) {
        for (j = 0; j < 16; j++) {
            v_pos = j * w->dv - tsv;
            if (j == 0) {
                qa.q.v[0].color.r = w->cA[0];
                qa.q.v[0].color.g = w->cA[1];
                qa.q.v[0].color.b = w->cA[2];
                qa.q.v[0].color.a = 0;
                qa.q.v[1].color.r = w->cA[0];
                qa.q.v[1].color.g = w->cA[1];
                qa.q.v[1].color.b = w->cA[2];
                qa.q.v[1].color.a = 0;
                qa.q.v[2].color.r = w->cB[0];
                qa.q.v[2].color.g = w->cB[1];
                qa.q.v[2].color.b = w->cB[2];
                qa.q.v[2].color.a = w->cB[3];
                qa.q.v[3].color.r = w->cB[0];
                qa.q.v[3].color.g = w->cB[1];
                qa.q.v[3].color.b = w->cB[2];
                qa.q.v[3].color.a = w->cB[3];
                qb.q.v[0].color.r = 0x80;
                qb.q.v[0].color.g = 0x90;
                qb.q.v[0].color.b = 0xA0;
                qb.q.v[0].color.a = 0;
                qb.q.v[1].color.r = 0x80;
                qb.q.v[1].color.g = 0x90;
                qb.q.v[1].color.b = 0xA0;
                qb.q.v[1].color.a = 0;
                qb.q.v[2].color.r = 0x80;
                qb.q.v[2].color.g = 0x90;
                qb.q.v[2].color.b = 0xA0;
                qb.q.v[2].color.a = 0x60;
                qb.q.v[3].color.r = 0x80;
                qb.q.v[3].color.g = 0x90;
                qb.q.v[3].color.b = 0xA0;
                qb.q.v[3].color.a = 0x60;
            } else if (j + 1 == 0x10) {
                qa.q.v[0].color.r = w->cA[0];
                qa.q.v[0].color.g = w->cA[1];
                qa.q.v[0].color.b = w->cA[2];
                qa.q.v[0].color.a = w->cA[3];
                qa.q.v[1].color.r = w->cA[0];
                qa.q.v[1].color.g = w->cA[1];
                qa.q.v[1].color.b = w->cA[2];
                qa.q.v[1].color.a = w->cA[3];
                qa.q.v[2].color.r = w->cB[0];
                qa.q.v[2].color.g = w->cB[1];
                qa.q.v[2].color.b = w->cB[2];
                qa.q.v[2].color.a = 0;
                qa.q.v[3].color.r = w->cB[0];
                qa.q.v[3].color.g = w->cB[1];
                qa.q.v[3].color.b = w->cB[2];
                qa.q.v[3].color.a = 0;
                qb.q.v[0].color.r = 0x80;
                qb.q.v[0].color.g = 0x90;
                qb.q.v[0].color.b = 0xA0;
                qb.q.v[0].color.a = 0x60;
                qb.q.v[1].color.r = 0x80;
                qb.q.v[1].color.g = 0x90;
                qb.q.v[1].color.b = 0xA0;
                qb.q.v[1].color.a = 0x60;
                qb.q.v[2].color.r = 0x80;
                qb.q.v[2].color.g = 0x90;
                qb.q.v[2].color.b = 0xA0;
                qb.q.v[2].color.a = 0;
                qb.q.v[3].color.r = 0x80;
                qb.q.v[3].color.g = 0x90;
                qb.q.v[3].color.b = 0xA0;
                qb.q.v[3].color.a = 0;
            } else {
                qa.q.v[0].color.r = w->cA[0];
                qa.q.v[0].color.g = w->cA[1];
                qa.q.v[0].color.b = w->cA[2];
                qa.q.v[0].color.a = w->cA[3];
                qa.q.v[1].color.r = w->cA[0];
                qa.q.v[1].color.g = w->cA[1];
                qa.q.v[1].color.b = w->cA[2];
                qa.q.v[1].color.a = w->cA[3];
                qa.q.v[2].color.r = w->cB[0];
                qa.q.v[2].color.g = w->cB[1];
                qa.q.v[2].color.b = w->cB[2];
                qa.q.v[2].color.a = w->cB[3];
                qa.q.v[3].color.r = w->cB[0];
                qa.q.v[3].color.g = w->cB[1];
                qa.q.v[3].color.b = w->cB[2];
                qa.q.v[3].color.a = w->cB[3];
                qb.q.v[0].color.r = 0x80;
                qb.q.v[0].color.g = 0x90;
                qb.q.v[0].color.b = 0xA0;
                qb.q.v[0].color.a = 0x60;
                qb.q.v[1].color.r = 0x80;
                qb.q.v[1].color.g = 0x90;
                qb.q.v[1].color.b = 0xA0;
                qb.q.v[1].color.a = 0x60;
                qb.q.v[2].color.r = 0x80;
                qb.q.v[2].color.g = 0x90;
                qb.q.v[2].color.b = 0xA0;
                qb.q.v[2].color.a = 0x60;
                qb.q.v[3].color.r = 0x80;
                qb.q.v[3].color.g = 0x90;
                qb.q.v[3].color.b = 0xA0;
                qb.q.v[3].color.a = 0x60;
            }
            v_end = v_pos + cell_v;
            for (k = 0; k < 12; k++) {
                u_pos = tsu + k * w->du;
                u_end = u_pos + cell_u;
                qa.q.v[0].uv.u = (f32)u_pos / (f32)w->tw;
                qa.q.v[0].uv.v = (f32)v_pos / (f32)w->th;
                qa.q.v[1].uv.u = (f32)u_end / (f32)w->tw;
                qa.q.v[1].uv.v = (f32)v_pos / (f32)w->th;
                qa.q.v[2].uv.u = (f32)u_end / (f32)w->tw;
                qa.q.v[2].uv.v = (f32)v_end / (f32)w->th;
                qa.q.v[3].uv.u = (f32)u_pos / (f32)w->tw;
                qa.q.v[3].uv.v = (f32)v_end / (f32)w->th;
                pts[0] = s->cylA[j][k];
                pts[1] = s->cylA[j][k + 1];
                pts[2] = s->cylA[j + 1][k + 1];
                pts[3] = s->cylA[j + 1][k];
                math_prim_to_view(pts, host->view, &qa.q.hdr, depth);
                gfx_submit(&qa.q.hdr, ot, (u32)(4.0f * (depth[0] - w->zoff)));
                pts[0] = s->cylB[j][k];
                pts[1] = s->cylB[j][k + 1];
                pts[2] = s->cylB[j + 1][k + 1];
                pts[3] = s->cylB[j + 1][k];
                math_prim_to_view(pts, host->view, &qb.q.hdr, depth);
                fx_quad_screen_uv2(&qb.q, 0, 0.9f);
                pts[0] = s->cylA[j][k];
                pts[1] = s->cylA[j][k + 1];
                pts[2] = s->cylA[j + 1][k + 1];
                pts[3] = s->cylA[j + 1][k];
                math_prim_to_view(pts, host->view, &qb.q.hdr, depth);
                if (w->zmax < depth[0]) {
                    w->zmax = depth[0];
                }
                gfx_submit(&qb.q.hdr, ot, (u32)(4.0f * (depth[0] - w->zoff)));
            }
        }
    }
}

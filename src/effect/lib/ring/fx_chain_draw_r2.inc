/* Same code as fx_chain_draw, with other field offsets and constants. */
/*
 * Draws the chain effect (placed by fx_chain_place): every point of a chain that is growing (progress inside
 * (0, 0x4000), the first point up to 0x8000) is a flat disc facing the camera, made of two layers of coloured
 * triangle fans round the projected point. Layer 0 is a fan of eight quads from the centre to a circle of the
 * point's first width, layer 1 a ring of sixteen quads between that circle and one of the second width. The
 * circles have 16 corners and are turned by 0x800 on odd frames. The colours come from the work area's colour
 * table (centre, middle, rim) with the per-point alpha values; depth is sorted by the point's depth minus its
 * second width (truncated). `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxChainDrawR2Work {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s32 step;
    /* 0x020 */ u8 pad20[0x4];
    /* 0x024 */ s32 count;
    /* 0x028 */ u8 pad28[0x11C];
    /* 0x144 */ s32 prog[4][8];
    /* 0x1C4 */ u8 pad1C4[0x110];
    /* 0x2D4 */ u8 rgb[3][3];
} FxChainDrawR2Work;

typedef struct FxChainDrawR2Scratch {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ Vec pts[4][8]; /* (the place bodies, fx_chain_place_r4 and fx_kuri_chain_place, write them here) */
    /* 0x1A0 */ u8 pad1A0[0x180];
    /* 0x320 */ f32 size[4][8][2];
    /* 0x420 */ u8 pad420[0x100];
    /* 0x520 */ u8 col[4][8][3];
} FxChainDrawR2Scratch;

static void fx_chain_draw_r2(FxOrbView* view3d, FxChainDrawR2Work* w, FxChainDrawR2Scratch* s)
{
    f32 tx[2][17];
    f32 ty[2][17];
    FxQuadCP quad;
    FxPrim1 link_prim;
    f32 depth;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 prog_end;
    s32 angle;
    s32 phase;
    GfxOT* ot;
    f32 depth_scale;
    f32 depth_bias;

    n = w->count;
    ot = gfx_get_ot();
    link_prim.hdr.flags = GFX_PRIM_POINTS;
    link_prim.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    link_prim.hdr.count_m1 = 0;
    link_prim.hdr.tex_layers = 0;
    link_prim.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    link_prim.hdr.next = NULL;
    prim_set_mtx(&link_prim.hdr, 1);
    quad.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    phase = w->step % 2 != 0 ? 0x800 : 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            prog_end = 0x4000;
            if (j == 0) {
                prog_end = 0x8000;
            }
            if (w->prog[i][j] > 0 && w->prog[i][j] < prog_end) {
                depth_bias = (f32)(s32)s->size[i][j][1];
                for (k = 0; k < 2; k++) {
                    for (m = 0; m <= 16; m++) {
                        angle = phase + (m << 16) / 16;
                        tx[k][m] = s->size[i][j][k] * math_sin(angle);
                        ty[k][m] = s->size[i][j][k] * math_sin(angle + 0x4000);
                    }
                }
                math_world_to_view(&s->pts[i][j], view3d->view, &link_prim.pos, &depth);
                for (k = 0; k < 2; k++) {
                    if (k == 0) {
                        depth_scale = 4.0f;
                        quad.v[0].color.r = w->rgb[0][k];
                        quad.v[0].color.g = w->rgb[1][k];
                        quad.v[0].color.b = w->rgb[2][k];
                        quad.v[0].color.a = s->col[i][j][k];
                        quad.v[1].color.r = w->rgb[0][k + 1];
                        quad.v[1].color.g = w->rgb[1][k + 1];
                        quad.v[1].color.b = w->rgb[2][k + 1];
                        quad.v[1].color.a = s->col[i][j][k + 1];
                        quad.v[2].color.r = w->rgb[0][k + 1];
                        quad.v[2].color.g = w->rgb[1][k + 1];
                        quad.v[2].color.b = w->rgb[2][k + 1];
                        quad.v[2].color.a = s->col[i][j][k + 1];
                        quad.v[3].color.r = w->rgb[0][k + 1];
                        quad.v[3].color.g = w->rgb[1][k + 1];
                        quad.v[3].color.b = w->rgb[2][k + 1];
                        quad.v[3].color.a = s->col[i][j][k + 1];
                        for (m = 0; m < 16; m += 2) {
                            quad.v[0].pos = link_prim.pos;
                            quad.v[1].pos = link_prim.pos;
                            quad.v[2].pos = link_prim.pos;
                            quad.v[3].pos = link_prim.pos;
                            quad.v[1].pos.x = quad.v[1].pos.x + tx[0][m];
                            quad.v[1].pos.y = quad.v[1].pos.y + ty[0][m];
                            quad.v[2].pos.x = quad.v[2].pos.x + tx[0][m + 1];
                            quad.v[2].pos.y = quad.v[2].pos.y + ty[0][m + 1];
                            quad.v[3].pos.x = quad.v[3].pos.x + tx[0][m + 2];
                            quad.v[3].pos.y = quad.v[3].pos.y + ty[0][m + 2];
                            gfx_submit(&quad.hdr, ot, (u32)(depth_scale * (depth - depth_bias)));
                        }
                    } else {
                        depth_scale = 4.0f;
                        /* layer k reads colours and alphas k and k + 1: the ring uses the middle colour inside and the
                         * rim colour outside */
                        quad.v[0].color.r = w->rgb[0][k];
                        quad.v[0].color.g = w->rgb[1][k];
                        quad.v[0].color.b = w->rgb[2][k];
                        quad.v[0].color.a = s->col[i][j][k];
                        quad.v[1].color.r = w->rgb[0][k];
                        quad.v[1].color.g = w->rgb[1][k];
                        quad.v[1].color.b = w->rgb[2][k];
                        quad.v[1].color.a = s->col[i][j][k];
                        quad.v[2].color.r = w->rgb[0][k + 1];
                        quad.v[2].color.g = w->rgb[1][k + 1];
                        quad.v[2].color.b = w->rgb[2][k + 1];
                        quad.v[2].color.a = s->col[i][j][k + 1];
                        quad.v[3].color.r = w->rgb[0][k + 1];
                        quad.v[3].color.g = w->rgb[1][k + 1];
                        quad.v[3].color.b = w->rgb[2][k + 1];
                        quad.v[3].color.a = s->col[i][j][k + 1];
                        for (m = 0; m < 16; m++) {
                            quad.v[0].pos = link_prim.pos;
                            quad.v[1].pos = link_prim.pos;
                            quad.v[2].pos = link_prim.pos;
                            quad.v[3].pos = link_prim.pos;
                            quad.v[0].pos.x = quad.v[0].pos.x + tx[0][m];
                            quad.v[0].pos.y = quad.v[0].pos.y + ty[0][m];
                            quad.v[1].pos.x = quad.v[1].pos.x + tx[0][m + 1];
                            quad.v[1].pos.y = quad.v[1].pos.y + ty[0][m + 1];
                            quad.v[2].pos.x = quad.v[2].pos.x + tx[1][m + 1];
                            quad.v[2].pos.y = quad.v[2].pos.y + ty[1][m + 1];
                            quad.v[3].pos.x = quad.v[3].pos.x + tx[1][m];
                            quad.v[3].pos.y = quad.v[3].pos.y + ty[1][m];
                            gfx_submit(&quad.hdr, ot, (u32)(depth_scale * (depth - depth_bias)));
                        }
                    }
                }
            }
        }
    }
}

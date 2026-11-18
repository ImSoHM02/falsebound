/* Same code as fx_rings2x2_draw_slf, with other field offsets and constants. */
/*
 * Draws the two double rings of the Slifer effects (z163, z181; fx_rings2x2b_place_n1 placed the tables): ring 0 once
 * at its own centre, ring 1 once at every target point (its centre is set to the point first). Each ring is the inner
 * circle as eight quads (centre in colour A, rim in colour B) and the band to the outer circle as sixteen quads (colour
 * B inside, transparent outside). The depth is reduced by twice the ring's outer radius.
 */
typedef struct FxRings2x2DrawZ110Work {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ Vec path[6];
    /* 0x084 */ u8 pad84[0x3C8];
    /* 0x44C */ Vec ctr[2];
    /* 0x464 */ u8 pad464[0x20];
    /* 0x484 */ u8 col_a[4];
    /* 0x488 */ u8 col_b[4];
} FxRings2x2DrawZ110Work;

typedef struct FxRings2x2DrawZ110Scratch {
    /* 0x000 */ u8 pad0[0x23D4];
    /* 0x23D4 */ f32 zr[2];
    /* 0x23DC */ f32 sin_t[2][2][17];
    /* 0x24EC */ f32 cos_t[2][2][17];
} FxRings2x2DrawZ110Scratch;

static void fx_rings2x2_draw_z110(FxOrb64Ctl* host, FxRings2x2DrawZ110Work* w, FxRings2x2DrawZ110Scratch* s)
{
    FxQuadCP q;
    FxPrim1 dead;
    f32 depth[2];
    f32 bias;
    s32 n;
    s32 j;
    s32 m;
    s32 i;
    s32 tgt;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (j = 0; j < 2; j++) {
        if (j == 0) {
            n = 1;
        } else {
            n = host->nb;
        }
        for (tgt = 0; tgt < n; tgt++) {
            if (j != 0) {
                w->ctr[j] = w->path[tgt];
            }
            math_world_to_view(&w->ctr[j], host->view, &dead.pos, depth);
            bias = 2.0f * s->zr[j];
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->col_a[0];
                    q.v[0].color.g = w->col_a[1];
                    q.v[0].color.b = w->col_a[2];
                    q.v[0].color.a = w->col_a[3];
                    q.v[1].color.r = w->col_b[0];
                    q.v[1].color.g = w->col_b[1];
                    q.v[1].color.b = w->col_b[2];
                    q.v[1].color.a = w->col_b[3];
                    q.v[2].color.r = w->col_b[0];
                    q.v[2].color.g = w->col_b[1];
                    q.v[2].color.b = w->col_b[2];
                    q.v[2].color.a = w->col_b[3];
                    q.v[3].color.r = w->col_b[0];
                    q.v[3].color.g = w->col_b[1];
                    q.v[3].color.b = w->col_b[2];
                    q.v[3].color.a = w->col_b[3];
                    for (i = 0; i < 16; i += 2) {
                        q.v[0].pos = dead.pos;
                        q.v[1].pos = dead.pos;
                        q.v[2].pos = dead.pos;
                        q.v[3].pos = dead.pos;
                        q.v[1].pos.x += s->sin_t[j][0][i];
                        q.v[1].pos.y += s->cos_t[j][0][i];
                        q.v[2].pos.x += s->sin_t[j][0][i + 1];
                        q.v[2].pos.y += s->cos_t[j][0][i + 1];
                        q.v[3].pos.x += s->sin_t[j][0][i + 2];
                        q.v[3].pos.y += s->cos_t[j][0][i + 2];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth[0] - bias)));
                    }
                } else {
                    q.v[0].color.r = w->col_b[0];
                    q.v[0].color.g = w->col_b[1];
                    q.v[0].color.b = w->col_b[2];
                    q.v[0].color.a = w->col_b[3];
                    q.v[1].color.r = w->col_b[0];
                    q.v[1].color.g = w->col_b[1];
                    q.v[1].color.b = w->col_b[2];
                    q.v[1].color.a = w->col_b[3];
                    q.v[2].color.r = w->col_b[0];
                    q.v[2].color.g = w->col_b[1];
                    q.v[2].color.b = w->col_b[2];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->col_b[0];
                    q.v[3].color.g = w->col_b[1];
                    q.v[3].color.b = w->col_b[2];
                    q.v[3].color.a = 0;
                    for (i = 0; i < 16; i++) {
                        q.v[0].pos = dead.pos;
                        q.v[1].pos = dead.pos;
                        q.v[2].pos = dead.pos;
                        q.v[3].pos = dead.pos;
                        q.v[0].pos.x += s->sin_t[j][0][i];
                        q.v[0].pos.y += s->cos_t[j][0][i];
                        q.v[1].pos.x += s->sin_t[j][0][i + 1];
                        q.v[1].pos.y += s->cos_t[j][0][i + 1];
                        q.v[2].pos.x += s->sin_t[j][1][i + 1];
                        q.v[2].pos.y += s->cos_t[j][1][i + 1];
                        q.v[3].pos.x += s->sin_t[j][1][i];
                        q.v[3].pos.y += s->cos_t[j][1][i];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth[0] - bias)));
                    }
                }
            }
        }
    }
}

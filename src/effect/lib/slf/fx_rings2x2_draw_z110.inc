/* Retargeted from fx_rings2x2_draw_slf (same code at other offsets and constants). */
/*
 * Draws the two double rings of the Slifer effects (z163, z181; fx_rings2x2b_place_n1 placed the tables): ring 0 once at
 * its own centre, ring 1 once at every target point (its centre is set to the point first). Each ring is the inner
 * circle as eight quads (centre in colour A, rim in colour B) and the band to the outer circle as sixteen quads
 * (colour B inside, transparent outside); the depth is reduced by twice the ring's outer radius.
 */
typedef struct FxSlfRingsWork_fxrings2x2drawz110 {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ Vec path[6];
    /* 0x084 */ u8 pad84[0x3C8];
    /* 0x44C */ Vec ctr[2];
    /* 0x464 */ u8 pad464[0x20];
    /* 0x484 */ u8 col_a[4];
    /* 0x488 */ u8 col_b[4];
} FxSlfRingsWork_fxrings2x2drawz110;

typedef struct FxSlfRingsScratch_fxrings2x2drawz110 {
    /* 0x000 */ u8 pad0[0x23D4];
    /* 0x23D4 */ f32 zr[2];
    /* 0x23DC */ f32 sin_t[2][2][17];
    /* 0x24EC */ f32 cos_t[2][2][17];
} FxSlfRingsScratch_fxrings2x2drawz110;

static void fx_rings2x2_draw_z110(FxOrb64Ctl* host, FxSlfRingsWork_fxrings2x2drawz110* w, FxSlfRingsScratch_fxrings2x2drawz110* s)
{
    FxQuadCP q;
    FxPrim1 dead;
    f32 depth[2];
    f32 bias;
    s32 n;
    s32 j;
    s32 m;
    s32 i;
    s32 t;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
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
        for (t = 0; t < n; t++) {
            if (j != 0) {
                w->ctr[j] = w->path[t];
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

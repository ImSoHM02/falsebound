/* Same code as fx_volley_disc_draw, with other field offsets and constants. */
/*
 * Draws the disc of every shot of the volley family while the shot runs (progress inside (0, 0x8000)): the disc
 * centre is projected with the shot's aim matrix, then two rings of 17 points (radius size[0] and size[1], turned by
 * 1/8 turn on odd frames) give a fan of 8 coloured quads for the inner disc (centre colour col_in, rim col_mid) and a
 * band of 16 quads between the rings (col_mid inside, col_out outside). Everything is sorted by depth minus the outer
 * radius (as an integer). The projection goes through the vertex of a one-vertex prim that is set up and never drawn.
 */
typedef struct FxVolleyDiscDrawR2Work {
    /* 0x000 */ u8 pad0[0x8C];
    /* 0x08C */ Mtx mtx[4];
    /* 0x14C */ u8 pad14C[0x4];
    /* 0x150 */ s32 frame;
    /* 0x154 */ u8 pad154[0x4];
    /* 0x158 */ s32 count;
    /* 0x15C */ s32 hit[4];
    /* 0x16C */ u8 pad16C[0x1338];
    /* 0x14A4 */ u8 col_in[4];
    /* 0x14A8 */ u8 col_mid[4];
    /* 0x14AC */ u8 col_out[4];
} FxVolleyDiscDrawR2Work;

typedef struct FxVolleyDiscDrawR2Scratch {
    /* 0x000 */ u8 pad0[0x1174];
    /* 0x1174 */ Vec pos[4];
    /* 0x11A4 */ f32 size[4][2];
    /* 0x11C4 */ u8 alpha_in[4][2];
    /* 0x11CC */ u8 alpha_rim[4][2];
} FxVolleyDiscDrawR2Scratch;

static void fx_volley_disc_draw_r2(FxWaveCtl* ctl, FxVolleyDiscDrawR2Work* w, FxVolleyDiscDrawR2Scratch* sc)
{
    FxPrim1 dead;
    FxQuadCP q;
    f32 sin_t[2][17];
    f32 cos_t[2][17];
    f32 depth;
    f32 bias;
    s32 n;
    s32 i;
    s32 k;
    s32 j;
    s32 angle;
    s32 base;
    GfxOT* ot;

    n = w->count;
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
    base = (w->frame % 2 != 0) ? 0x800 : 0;
    for (i = 0; i < n; i++) {
        if (w->hit[i] > 0 && w->hit[i] < 0x8000) {
            math_world_to_view(&sc->pos[i], w->mtx[i], &dead.pos, &depth);
            bias = (s32)sc->size[i][1];
            for (k = 0; k < 2; k++) {
                for (j = 0; j <= 16; j++) {
                    angle = base + (j * 0x10000) / 16;
                    sin_t[k][j] = sc->size[i][k] * math_sin(angle);
                    cos_t[k][j] = sc->size[i][k] * math_sin(angle + 0x4000);
                }
            }
            for (k = 0; k < 2; k++) {
                if (k == 0) {
                    q.v[0].color.r = w->col_in[0];
                    q.v[0].color.g = w->col_in[1];
                    q.v[0].color.b = w->col_in[2];
                    q.v[0].color.a = sc->alpha_in[i][k];
                    q.v[1].color.r = w->col_mid[0];
                    q.v[1].color.g = w->col_mid[1];
                    q.v[1].color.b = w->col_mid[2];
                    q.v[1].color.a = sc->alpha_rim[i][k];
                    q.v[2].color.r = w->col_mid[0];
                    q.v[2].color.g = w->col_mid[1];
                    q.v[2].color.b = w->col_mid[2];
                    q.v[2].color.a = sc->alpha_rim[i][k];
                    q.v[3].color.r = w->col_mid[0];
                    q.v[3].color.g = w->col_mid[1];
                    q.v[3].color.b = w->col_mid[2];
                    q.v[3].color.a = sc->alpha_rim[i][k];
                    for (j = 0; j < 16; j += 2) {
                        q.v[0].pos = dead.pos;
                        q.v[1].pos = dead.pos;
                        q.v[2].pos = dead.pos;
                        q.v[3].pos = dead.pos;
                        q.v[1].pos.x = q.v[1].pos.x + sin_t[0][j];
                        q.v[1].pos.y = q.v[1].pos.y + cos_t[0][j];
                        q.v[2].pos.x = q.v[2].pos.x + sin_t[0][j + 1];
                        q.v[2].pos.y = q.v[2].pos.y + cos_t[0][j + 1];
                        q.v[3].pos.x = q.v[3].pos.x + sin_t[0][j + 2];
                        q.v[3].pos.y = q.v[3].pos.y + cos_t[0][j + 2];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                    }
                } else {
                    q.v[0].color.r = w->col_mid[0];
                    q.v[0].color.g = w->col_mid[1];
                    q.v[0].color.b = w->col_mid[2];
                    q.v[0].color.a = sc->alpha_rim[i][k];
                    q.v[1].color.r = w->col_mid[0];
                    q.v[1].color.g = w->col_mid[1];
                    q.v[1].color.b = w->col_mid[2];
                    q.v[1].color.a = sc->alpha_rim[i][k];
                    q.v[2].color.r = w->col_out[0];
                    q.v[2].color.g = w->col_out[1];
                    q.v[2].color.b = w->col_out[2];
                    q.v[2].color.a = w->col_out[3];
                    q.v[3].color.r = w->col_out[0];
                    q.v[3].color.g = w->col_out[1];
                    q.v[3].color.b = w->col_out[2];
                    q.v[3].color.a = w->col_out[3];
                    for (j = 0; j < 16; j++) {
                        q.v[0].pos = dead.pos;
                        q.v[1].pos = dead.pos;
                        q.v[2].pos = dead.pos;
                        q.v[3].pos = dead.pos;
                        q.v[0].pos.x = q.v[0].pos.x + sin_t[0][j];
                        q.v[0].pos.y = q.v[0].pos.y + cos_t[0][j];
                        q.v[1].pos.x = q.v[1].pos.x + sin_t[0][j + 1];
                        q.v[1].pos.y = q.v[1].pos.y + cos_t[0][j + 1];
                        q.v[2].pos.x = q.v[2].pos.x + sin_t[1][j + 1];
                        q.v[2].pos.y = q.v[2].pos.y + cos_t[1][j + 1];
                        q.v[3].pos.x = q.v[3].pos.x + sin_t[1][j];
                        q.v[3].pos.y = q.v[3].pos.y + cos_t[1][j];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                    }
                }
            }
        }
    }
}

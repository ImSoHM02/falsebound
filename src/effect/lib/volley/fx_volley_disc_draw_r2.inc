/* Retargeted from fx_volley_disc_draw (same code at other offsets and constants). */
/*
 * Draws the disc of every shot of the volley family while the shot runs (progress inside (0, 0x8000)): the disc
 * centre is projected with the shot's aim matrix, then two rings of 17 points (radius size[0] and size[1], turned by
 * 1/8 turn on odd frames) give a fan of 8 coloured quads for the inner disc (centre colour col_in, rim col_mid) and a
 * band of 16 quads between the rings (col_mid inside, col_out outside). Everything is sorted by depth minus the outer
 * radius (as an integer). The projection goes through the vertex of a one-vertex prim that is set up and never drawn.
 */
typedef struct FxVolleyWork_fxvolleydiscdrawr2 {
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
} FxVolleyWork_fxvolleydiscdrawr2;

typedef struct FxVolleyScratch_fxvolleydiscdrawr2 {
    /* 0x000 */ u8 pad0[0x1174];
    /* 0x1174 */ Vec pos[4];
    /* 0x11A4 */ f32 size[4][2];
    /* 0x11C4 */ u8 alpha_in[4][2];
    /* 0x11CC */ u8 alpha_rim[4][2];
} FxVolleyScratch_fxvolleydiscdrawr2;

static void fx_volley_disc_draw_r2(FxWaveCtl* ctl, FxVolleyWork_fxvolleydiscdrawr2* w, FxVolleyScratch_fxvolleydiscdrawr2* sc)
{
    FxPrim1 p2;
    FxQuadCP q;
    f32 s[2][17];
    f32 c[2][17];
    f32 depth;
    f32 bias;
    GfxOT* ot;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 base;
    s32 a;

    n = w->count;
    ot = fn_800A1998();
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    base = (w->frame % 2 != 0) ? 0x800 : 0;
    for (i = 0; i < n; i++) {
        if (w->hit[i] > 0 && w->hit[i] < 0x8000) {
            math_world_to_view(&sc->pos[i], w->mtx[i], &p2.pos, &depth);
            bias = (s32)sc->size[i][1];
            for (k = 0; k < 2; k++) {
                for (j = 0; j <= 16; j++) {
                    a = base + (j * 0x10000) / 16;
                    s[k][j] = sc->size[i][k] * fn_800A99F4(a);
                    c[k][j] = sc->size[i][k] * fn_800A99F4(a + 0x4000);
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
                        q.v[0].pos = p2.pos;
                        q.v[1].pos = p2.pos;
                        q.v[2].pos = p2.pos;
                        q.v[3].pos = p2.pos;
                        q.v[1].pos.x = q.v[1].pos.x + s[0][j];
                        q.v[1].pos.y = q.v[1].pos.y + c[0][j];
                        q.v[2].pos.x = q.v[2].pos.x + s[0][j + 1];
                        q.v[2].pos.y = q.v[2].pos.y + c[0][j + 1];
                        q.v[3].pos.x = q.v[3].pos.x + s[0][j + 2];
                        q.v[3].pos.y = q.v[3].pos.y + c[0][j + 2];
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
                        q.v[0].pos = p2.pos;
                        q.v[1].pos = p2.pos;
                        q.v[2].pos = p2.pos;
                        q.v[3].pos = p2.pos;
                        q.v[0].pos.x = q.v[0].pos.x + s[0][j];
                        q.v[0].pos.y = q.v[0].pos.y + c[0][j];
                        q.v[1].pos.x = q.v[1].pos.x + s[0][j + 1];
                        q.v[1].pos.y = q.v[1].pos.y + c[0][j + 1];
                        q.v[2].pos.x = q.v[2].pos.x + s[1][j + 1];
                        q.v[2].pos.y = q.v[2].pos.y + c[1][j + 1];
                        q.v[3].pos.x = q.v[3].pos.x + s[1][j];
                        q.v[3].pos.y = q.v[3].pos.y + c[1][j];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                    }
                }
            }
        }
    }
}

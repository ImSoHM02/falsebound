/* z061's copy of fx_wave_fields_draw: the work offsets of z061, and the fields drawn through the work area's matrix
 * w->mtx[w->tgt16[e]] instead of the host's view (the host is unused). */
/*
 * Draws the 16 shape rings of the wave field (fx_wave_fields filled the tables) whose progress prog58c is in
 * (0, 0x4000): the ring's position is moved to view space and the band between the two radii is drawn as 32
 * quads, fading from nothing at the outer rim to the ring's alpha at the inner one. The depth is biased by 1.
 */
typedef struct FxWaveWork_fxwavefieldsdrawz061 {
    /* 0x000 */ u8 pad0[0x78];
    /* 0x078 */ Mtx mtx[6];
    /* 0x198 */ s32 tgt16[16]; /* the target of each ring */
    /* 0x1D8 */ u8 pad1D8[0x5C4 - 0x1D8];
    /* 0x5C4 */ Vec pos5c4[16];
    /* 0x684 */ u8 pad684[0x6C4 - 0x684];
    /* 0x6C4 */ u8 cola_r[16];
    /* 0x6D4 */ u8 cola_g[16];
    /* 0x6E4 */ u8 cola_b[16];
    /* 0x6F4 */ u8 colb_r[16];
    /* 0x704 */ u8 colb_g[16];
    /* 0x714 */ u8 colb_b[16];
    /* 0x724 */ u8 pad724[0x14];
    /* 0x738 */ s32 prog58c[16];
} FxWaveWork_fxwavefieldsdrawz061;

typedef struct FxWaveScratch_fxwavefieldsdrawz061 {
    /* 0x000 */ u8 pad0[0x1E58];
    /* 0x1E58 */ f32 shape_sin[16][2][33];
    /* 0x2ED8 */ f32 shape_cos[16][2][33];
    /* 0x3F58 */ u8 shape_alpha16[16];
} FxWaveScratch_fxwavefieldsdrawz061;

static void fx_wave_fields_draw_z061(FxWaveHost* host, FxWaveWork_fxwavefieldsdrawz061* w, FxWaveScratch_fxwavefieldsdrawz061* s)
{
    f32 depth;
    FxProjSlot vpx;
    FxQuadCP q;
    GfxPrim dead;
    s32 e;
    s32 k;
    s32 m;
    s32 tg;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (e = 0; e < 16; e++) {
        tg = w->tgt16[e];
        if (w->prog58c[e] > 0 && w->prog58c[e] < 0x4000) {
            math_world_to_view(&w->pos5c4[e], w->mtx[tg], &vpx.pos, &depth);
            for (m = 0; m < 1; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->colb_r[e];
                    q.v[0].color.g = w->colb_g[e];
                    q.v[0].color.b = w->colb_b[e];
                    q.v[0].color.a = 0;
                    q.v[1].color.r = w->colb_r[e];
                    q.v[1].color.g = w->colb_g[e];
                    q.v[1].color.b = w->colb_b[e];
                    q.v[1].color.a = 0;
                    q.v[2].color.r = w->cola_r[e];
                    q.v[2].color.g = w->cola_g[e];
                    q.v[2].color.b = w->cola_b[e];
                    q.v[2].color.a = s->shape_alpha16[e];
                    q.v[3].color.r = w->cola_r[e];
                    q.v[3].color.g = w->cola_g[e];
                    q.v[3].color.b = w->cola_b[e];
                    q.v[3].color.a = s->shape_alpha16[e];
                } else {
                    q.v[0].color.r = w->cola_r[e];
                    q.v[0].color.g = w->cola_g[e];
                    q.v[0].color.b = w->cola_b[e];
                    q.v[0].color.a = s->shape_alpha16[e];
                    q.v[1].color.r = w->cola_r[e];
                    q.v[1].color.g = w->cola_g[e];
                    q.v[1].color.b = w->cola_b[e];
                    q.v[1].color.a = s->shape_alpha16[e];
                    q.v[2].color.r = w->colb_r[e];
                    q.v[2].color.g = w->colb_g[e];
                    q.v[2].color.b = w->colb_b[e];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->colb_r[e];
                    q.v[3].color.g = w->colb_g[e];
                    q.v[3].color.b = w->colb_b[e];
                    q.v[3].color.a = 0;
                }
                for (k = 0; k < 32; k++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->shape_sin[e][m][k];
                    q.v[0].pos.y += s->shape_cos[e][m][k];
                    q.v[1].pos.x += s->shape_sin[e][m][k + 1];
                    q.v[1].pos.y += s->shape_cos[e][m][k + 1];
                    q.v[2].pos.x += s->shape_sin[e][m + 1][k + 1];
                    q.v[2].pos.y += s->shape_cos[e][m + 1][k + 1];
                    q.v[3].pos.x += s->shape_sin[e][m + 1][k];
                    q.v[3].pos.y += s->shape_cos[e][m + 1][k];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
                }
            }
        }
    }
}

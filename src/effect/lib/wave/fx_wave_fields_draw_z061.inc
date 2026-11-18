/* z061's copy of fx_wave_fields_draw: the work offsets of z061, and the fields drawn through the work area's matrix
 * w->mtx[w->tgt16[e]] instead of the host's view (the host is unused). */
/*
 * Draws the 16 shape rings of the wave field (fx_wave_fields filled the tables) whose progress field_prog is in
 * (0, 0x4000): the ring's position is moved to view space and the band between the two radii is drawn as 32
 * quads, fading from nothing at the outer rim to the ring's alpha at the inner one. The depth is biased by 1.
 */
typedef struct FxWaveFieldsDrawZ061Work {
    /* 0x000 */ u8 pad0[0x78];
    /* 0x078 */ Mtx mtx[6];
    /* 0x198 */ s32 tgt16[16]; /* the target of each ring */
    /* 0x1D8 */ u8 pad1D8[0x5C4 - 0x1D8];
    /* 0x5C4 */ Vec field_pos[16];
    /* 0x684 */ u8 pad684[0x6C4 - 0x684];
    /* 0x6C4 */ u8 cola_r[16];
    /* 0x6D4 */ u8 cola_g[16];
    /* 0x6E4 */ u8 cola_b[16];
    /* 0x6F4 */ u8 colb_r[16];
    /* 0x704 */ u8 colb_g[16];
    /* 0x714 */ u8 colb_b[16];
    /* 0x724 */ u8 pad724[0x14];
    /* 0x738 */ s32 field_prog[16];
} FxWaveFieldsDrawZ061Work;

typedef struct FxWaveFieldsDrawZ061Scratch {
    /* 0x000 */ u8 pad0[0x1E58];
    /* 0x1E58 */ f32 shape_sin[16][2][33];
    /* 0x2ED8 */ f32 shape_cos[16][2][33];
    /* 0x3F58 */ u8 shape_alpha16[16];
} FxWaveFieldsDrawZ061Scratch;

static void fx_wave_fields_draw_z061(FxWaveHost* host, FxWaveFieldsDrawZ061Work* w, FxWaveFieldsDrawZ061Scratch* s)
{
    f32 depth;
    FxProjSlot vpx;
    FxQuadCP q;
    GfxPrim dead;
    s32 e;
    s32 k;
    s32 m;
    s32 target;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (e = 0; e < 16; e++) {
        target = w->tgt16[e];
        if (w->field_prog[e] > 0 && w->field_prog[e] < 0x4000) {
            math_world_to_view(&w->field_pos[e], w->mtx[target], &vpx.pos, &depth);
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

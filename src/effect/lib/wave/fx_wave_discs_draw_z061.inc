/* z061's copy of fx_wave_discs_draw: the work offsets of z061, and the rings drawn through the work area's matrix
 * w->mtx[w->tgt16[e]] instead of the host's view (the host is unused). */
/*
 * Draws the 16 discs of the wave field (fx_wave_rings16 filled the sine tables) for the rings whose life16 is
 * positive and whose progress is below 0x4000: the centre of ring e is moved to view space and the first
 * radius is drawn as eight quads (the centre and three consecutive rim points, the centre in the first
 * colour and the rim in the second), the band between the two radii as sixteen quads (second colour on the
 * inner rim, nothing on the outer). The depth is biased by the ring's second radius for e > 0.
 */
typedef struct FxWaveDiscsDrawZ061Work {
    /* 0x000 */ u8 pad0[0x78];
    /* 0x078 */ Mtx mtx[6];
    /* 0x198 */ s32 tgt16[16]; /* the target of each ring */
    /* 0x1D8 */ u8 pad1D8[0x3A4 - 0x1D8];
    /* 0x3A4 */ s32 life16[16];
    /* 0x3E4 */ u8 pad3E4[0x414 - 0x3E4];
    /* 0x414 */ Vec disc_pos[16];
    /* 0x4D4 */ u8 pad4D4[0x514 - 0x4D4];
    /* 0x514 */ f32 rb16[16];
    /* 0x554 */ u8 pad554[0x10];
    /* 0x564 */ u8 c2r;
    /* 0x565 */ u8 c2g;
    /* 0x566 */ u8 c2b;
    /* 0x567 */ u8 pad567[0x2];
    /* 0x569 */ u8 c3r;
    /* 0x56A */ u8 c3g;
    /* 0x56B */ u8 c3b;
    /* 0x56C */ u8 pad56C[0xC];
    /* 0x578 */ s32 prog16[16];
} FxWaveDiscsDrawZ061Work;

typedef struct FxWaveDiscsDrawZ061Scratch {
    /* 0x000 */ u8 pad0[0xD38];
    /* 0xD38 */ f32 sin16[16][2][17];
    /* 0x15B8 */ f32 cos16[16][2][17];
    /* 0x1E38 */ u8 alpha16[16][2];
} FxWaveDiscsDrawZ061Scratch;

static void fx_wave_discs_draw_z061(FxWaveHost* host, FxWaveDiscsDrawZ061Work* w, FxWaveDiscsDrawZ061Scratch* s)
{
    f32 depth;
    FxProjSlot vpx;
    FxQuadCP q;
    GfxPrim dead;
    s32 e;
    s32 m;
    s32 i;
    GfxOT* ot;
    s32 bias;
    s32 target;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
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
        if (w->life16[e] > 0 && w->prog16[e] < 0x4000) {
            math_world_to_view(&w->disc_pos[e], w->mtx[target], &vpx.pos, &depth);
            if (e == 0) {
                bias = 0;
            } else {
                bias = (s32)w->rb16[e];
            }
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->c2r;
                    q.v[0].color.g = w->c2g;
                    q.v[0].color.b = w->c2b;
                    q.v[0].color.a = s->alpha16[e][0];
                    q.v[1].color.r = w->c3r;
                    q.v[1].color.g = w->c3g;
                    q.v[1].color.b = w->c3b;
                    q.v[1].color.a = s->alpha16[e][1];
                    q.v[2].color.r = q.v[1].color.r;
                    q.v[2].color.g = q.v[1].color.g;
                    q.v[2].color.b = q.v[1].color.b;
                    q.v[2].color.a = q.v[1].color.a;
                    q.v[3].color.r = q.v[1].color.r;
                    q.v[3].color.g = q.v[1].color.g;
                    q.v[3].color.b = q.v[1].color.b;
                    q.v[3].color.a = q.v[1].color.a;
                    for (i = 0; i < 16; i += 2) {
                        q.v[0].pos = vpx.pos;
                        q.v[1].pos = vpx.pos;
                        q.v[2].pos = vpx.pos;
                        q.v[3].pos = vpx.pos;
                        q.v[1].pos.x += s->sin16[e][0][i];
                        q.v[1].pos.y += s->cos16[e][0][i];
                        q.v[2].pos.x += s->sin16[e][0][i + 1];
                        q.v[2].pos.y += s->cos16[e][0][i + 1];
                        q.v[3].pos.x += s->sin16[e][0][i + 2];
                        q.v[3].pos.y += s->cos16[e][0][i + 2];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                    }
                } else {
                    q.v[0].color.r = w->c3r;
                    q.v[0].color.g = w->c3g;
                    q.v[0].color.b = w->c3b;
                    q.v[0].color.a = s->alpha16[e][1];
                    q.v[1].color.r = q.v[0].color.r;
                    q.v[1].color.g = q.v[0].color.g;
                    q.v[1].color.b = q.v[0].color.b;
                    q.v[1].color.a = q.v[0].color.a;
                    q.v[2].color.r = 0;
                    q.v[2].color.g = 0;
                    q.v[2].color.b = 0;
                    q.v[2].color.a = 0;
                    q.v[3].color.r = q.v[2].color.r;
                    q.v[3].color.g = q.v[2].color.g;
                    q.v[3].color.b = q.v[2].color.b;
                    q.v[3].color.a = q.v[2].color.a;
                    for (i = 0; i < 16; i++) {
                        q.v[0].pos = vpx.pos;
                        q.v[1].pos = vpx.pos;
                        q.v[2].pos = vpx.pos;
                        q.v[3].pos = vpx.pos;
                        q.v[0].pos.x += s->sin16[e][0][i];
                        q.v[0].pos.y += s->cos16[e][0][i];
                        q.v[1].pos.x += s->sin16[e][0][i + 1];
                        q.v[1].pos.y += s->cos16[e][0][i + 1];
                        q.v[2].pos.x += s->sin16[e][1][i + 1];
                        q.v[2].pos.y += s->cos16[e][1][i + 1];
                        q.v[3].pos.x += s->sin16[e][1][i];
                        q.v[3].pos.y += s->cos16[e][1][i];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                    }
                }
            }
        }
    }
}

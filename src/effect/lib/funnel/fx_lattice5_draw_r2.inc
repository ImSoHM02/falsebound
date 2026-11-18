/* Same code as fx_lattice5_draw, with other field offsets and constants. */
/*
 * Draws the five glowing helices of a funnel lattice (fx_funnel_lattice placed them) whose progress is above
 * 0: the helix centre is moved to view space and a band of 24 quads between the two radii is drawn, from
 * nothing outside to colour A (with the helix alpha) inside. The depth is biased by 1.
 */
typedef struct FxLattice5DrawR2Host {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ Mtx view;
} FxLattice5DrawR2Host;

typedef struct FxLattice5DrawR2Work {
    /* 0x000 */ u8 pad0[0x134];
    /* 0x134 */ u8 inner_r[6];
    /* 0x13A */ u8 inner_g[6];
    /* 0x140 */ u8 inner_b[6];
    /* 0x146 */ u8 outer_r[6];
    /* 0x14C */ u8 outer_g[6];
    /* 0x152 */ u8 outer_b[6];
    /* 0x158 */ u8 pad158[0xC];
    /* 0x164 */ s32 prog[6];
} FxLattice5DrawR2Work;

typedef struct FxLattice5DrawR2Scratch {
    /* 0x000 */ u8 pad0[0x34];
    /* 0x034 */ Vec org[6];
    /* 0x07C */ f32 sin_tab[6][2][25];
    /* 0x52C */ f32 cos_tab[6][2][25];
    /* 0x9DC */ u8 alpha[6];
} FxLattice5DrawR2Scratch;

static void fx_lattice5_draw_r2(FxLattice5DrawR2Host* host, FxLattice5DrawR2Work* w, FxLattice5DrawR2Scratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    s32 i;
    s32 m;
    s32 k;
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
    for (i = 0; i < 6; i++) {
        if (w->prog[i] > 0) {
            math_world_to_view(&s->org[i], host->view, &vpx.pos, &depth);
            for (m = 0; m < 1; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->outer_r[i];
                    q.v[0].color.g = w->outer_g[i];
                    q.v[0].color.b = w->outer_b[i];
                    q.v[0].color.a = 0;
                    q.v[1].color.r = w->outer_r[i];
                    q.v[1].color.g = w->outer_g[i];
                    q.v[1].color.b = w->outer_b[i];
                    q.v[1].color.a = 0;
                    q.v[2].color.r = w->inner_r[i];
                    q.v[2].color.g = w->inner_g[i];
                    q.v[2].color.b = w->inner_b[i];
                    q.v[2].color.a = s->alpha[i];
                    q.v[3].color.r = w->inner_r[i];
                    q.v[3].color.g = w->inner_g[i];
                    q.v[3].color.b = w->inner_b[i];
                    q.v[3].color.a = s->alpha[i];
                } else {
                    q.v[0].color.r = w->inner_r[i];
                    q.v[0].color.g = w->inner_g[i];
                    q.v[0].color.b = w->inner_b[i];
                    q.v[0].color.a = s->alpha[i];
                    q.v[1].color.r = w->inner_r[i];
                    q.v[1].color.g = w->inner_g[i];
                    q.v[1].color.b = w->inner_b[i];
                    q.v[1].color.a = s->alpha[i];
                    q.v[2].color.r = w->outer_r[i];
                    q.v[2].color.g = w->outer_g[i];
                    q.v[2].color.b = w->outer_b[i];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->outer_r[i];
                    q.v[3].color.g = w->outer_g[i];
                    q.v[3].color.b = w->outer_b[i];
                    q.v[3].color.a = 0;
                }
                for (k = 0; k < 24; k++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->sin_tab[i][m][k];
                    q.v[0].pos.y += s->cos_tab[i][m][k];
                    q.v[1].pos.x += s->sin_tab[i][m][k + 1];
                    q.v[1].pos.y += s->cos_tab[i][m][k + 1];
                    q.v[2].pos.x += s->sin_tab[i][m + 1][k + 1];
                    q.v[2].pos.y += s->cos_tab[i][m + 1][k + 1];
                    q.v[3].pos.x += s->sin_tab[i][m + 1][k];
                    q.v[3].pos.y += s->cos_tab[i][m + 1][k];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - 1);
                }
            }
        }
    }
}

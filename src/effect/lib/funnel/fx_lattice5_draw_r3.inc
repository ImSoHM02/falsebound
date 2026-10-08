/* Retargeted from fx_lattice5_draw (same code at other offsets and constants). */
/*
 * Draws the five glowing helices of a funnel lattice (fx_funnel_lattice placed them) whose progress is above
 * 0: the helix centre is moved to view space and a band of 24 quads between the two radii is drawn, from
 * nothing outside to colour A (with the helix alpha) inside. The depth is biased by 1.
 */
typedef struct FxWaveHost230_fxlattice5drawr3 {
    /* 0x000 */ u8 pad0[0x230];
    /* 0x230 */ Mtx view;
} FxWaveHost230_fxlattice5drawr3;

typedef struct FxLat5DrawWork_fxlattice5drawr3 {
    /* 0x000 */ u8 pad0[0x180];
    /* 0x180 */ u8 c1[5];
    /* 0x185 */ u8 c2[5];
    /* 0x18A */ u8 c3[5];
    /* 0x18F */ u8 c4[5];
    /* 0x194 */ u8 c5[5];
    /* 0x199 */ u8 c6[5];
    /* 0x19E */ u8 pad19E[0xA];
    /* 0x1A8 */ s32 prog[5];
} FxLat5DrawWork_fxlattice5drawr3;

typedef struct FxFnLatticeScratch_fxlattice5drawr3 {
    /* 0x000 */ u8 pad0[0x19C0];
    /* 0x19C0 */ Vec org[5];
    /* 0x19FC */ f32 sin_tab[5][2][25];
    /* 0x1DE4 */ f32 cos_tab[5][2][25];
    /* 0x21CC */ u8 alpha[5];
} FxFnLatticeScratch_fxlattice5drawr3;

static void fx_lattice5_draw_r3(FxWaveHost230_fxlattice5drawr3* host, FxLat5DrawWork_fxlattice5drawr3* w, FxFnLatticeScratch_fxlattice5drawr3* s)
{
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    Vec vp;
    f32 depth;
    s32 i;
    s32 m;
    s32 k;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    fn_8009FAD4(&dead, 1);
    q.hdr.flags = 0x86;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x58;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    fn_8009FAD4(&q.hdr, 1);
    fn_8009FA6C(&q.hdr, 1);
    fn_8009FB34(&q.hdr, 0x40000);
    for (i = 0; i < 5; i++) {
        if (w->prog[i] > 0) {
            fn_800A2768(&s->org[i], host->view, &vp, &depth);
            for (m = 0; m < 1; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->c4[i];
                    q.v[0].color.g = w->c5[i];
                    q.v[0].color.b = w->c6[i];
                    q.v[0].color.a = 0;
                    q.v[1].color.r = w->c4[i];
                    q.v[1].color.g = w->c5[i];
                    q.v[1].color.b = w->c6[i];
                    q.v[1].color.a = 0;
                    q.v[2].color.r = w->c1[i];
                    q.v[2].color.g = w->c2[i];
                    q.v[2].color.b = w->c3[i];
                    q.v[2].color.a = s->alpha[i];
                    q.v[3].color.r = w->c1[i];
                    q.v[3].color.g = w->c2[i];
                    q.v[3].color.b = w->c3[i];
                    q.v[3].color.a = s->alpha[i];
                } else {
                    q.v[0].color.r = w->c1[i];
                    q.v[0].color.g = w->c2[i];
                    q.v[0].color.b = w->c3[i];
                    q.v[0].color.a = s->alpha[i];
                    q.v[1].color.r = w->c1[i];
                    q.v[1].color.g = w->c2[i];
                    q.v[1].color.b = w->c3[i];
                    q.v[1].color.a = s->alpha[i];
                    q.v[2].color.r = w->c4[i];
                    q.v[2].color.g = w->c5[i];
                    q.v[2].color.b = w->c6[i];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->c4[i];
                    q.v[3].color.g = w->c5[i];
                    q.v[3].color.b = w->c6[i];
                    q.v[3].color.a = 0;
                }
            }
            for (k = 0; k < 24; k++) {
                q.v[0].pos = vp;
                q.v[1].pos = vp;
                q.v[2].pos = vp;
                q.v[3].pos = vp;
                q.v[0].pos.x += s->sin_tab[i][0][k];
                q.v[0].pos.y += s->cos_tab[i][0][k];
                q.v[1].pos.x += s->sin_tab[i][0][k + 1];
                q.v[1].pos.y += s->cos_tab[i][0][k + 1];
                q.v[2].pos.x += s->sin_tab[i][1][k + 1];
                q.v[2].pos.y += s->cos_tab[i][1][k + 1];
                q.v[3].pos.x += s->sin_tab[i][1][k];
                q.v[3].pos.y += s->cos_tab[i][1][k];
                fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth) - 1);
            }
        }
    }
}

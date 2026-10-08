/*
 * Draws the two fans of a funnel's rings (fx_funnel_rings2 placed the tables) with the view matrix kept in the
 * work area (+0x14): each fan centre is moved to view space; the first circle is drawn as eight quads (the
 * centre in colour A, the rim in colour B), the band between the two circles as sixteen quads (colour B inside,
 * nothing outside). The depth of the second fan is reduced by 3 * its second radius.
 */
typedef struct FxRings2DrawWork {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Mtx view;
    /* 0x44 */ u8 pad44[0x98 - 0x44];
    /* 0x98 */ f32 k[2][2];
    /* 0xA8 */ u8 ca[3];
    /* 0xAB */ u8 padab;
    /* 0xAC */ u8 cb[3];
} FxRings2DrawWork;

static void fx_rings2_draw(void* unused, FxRings2DrawWork* w, FxFnRingsScratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    Vec vp;
    f32 depth;
    f32 bias;
    s32 j;
    s32 m;
    s32 i;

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
    for (j = 0; j < 2; j++) {
        fn_800A2768(&s->stage[j], w->view, &vp, &depth);
        if (j == 0) {
            bias = 0.0f;
        } else {
            bias = 3.0f * w->k[j][1];
        }
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->ca[0];
                q.v[0].color.g = w->ca[1];
                q.v[0].color.b = w->ca[2];
                q.v[0].color.a = s->alpha[0][j];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = s->alpha[1][j];
                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = s->alpha[1][j];
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
                q.v[3].color.a = s->alpha[1][j];
                for (i = 0; i < 16; i += 2) {
                    q.v[1].pos = vp;
                    q.v[2].pos = vp;
                    q.v[3].pos = vp;
                    q.v[0].pos = vp;
                    q.v[1].pos.x += s->sin_tab[j][0][i];
                    q.v[1].pos.y += s->cos_tab[j][0][i];
                    q.v[2].pos.x += s->sin_tab[j][0][i + 1];
                    q.v[2].pos.y += s->cos_tab[j][0][i + 1];
                    q.v[3].pos.x += s->sin_tab[j][0][i + 2];
                    q.v[3].pos.y += s->cos_tab[j][0][i + 2];
                    fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            } else {
                q.v[0].color.r = w->cb[0];
                q.v[0].color.g = w->cb[1];
                q.v[0].color.b = w->cb[2];
                q.v[0].color.a = s->alpha[1][j];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = s->alpha[1][j];
                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
                q.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {
                    q.v[0].pos = vp;
                    q.v[1].pos = vp;
                    q.v[2].pos = vp;
                    q.v[3].pos = vp;
                    q.v[0].pos.x += s->sin_tab[j][0][i];
                    q.v[0].pos.y += s->cos_tab[j][0][i];
                    q.v[1].pos.x += s->sin_tab[j][0][i + 1];
                    q.v[1].pos.y += s->cos_tab[j][0][i + 1];
                    q.v[2].pos.x += s->sin_tab[j][1][i + 1];
                    q.v[2].pos.y += s->cos_tab[j][1][i + 1];
                    q.v[3].pos.x += s->sin_tab[j][1][i];
                    q.v[3].pos.y += s->cos_tab[j][1][i];
                    fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            }
        }
    }
}

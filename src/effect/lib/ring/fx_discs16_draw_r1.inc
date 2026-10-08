/* Retargeted from fx_discs16_draw (same code at other offsets and constants). */
/*
 * Draws the 16 small discs of fx_discs16_place: each disc origin is moved to view space; the first circle is
 * drawn as eight quads (the origin in colour A, the rim in colour B), the ring between the two circles as
 * sixteen quads (colour B inside, nothing outside); the colours carry the disc's own alphas. The depth is
 * reduced by twice the second circle's radius.
 */
typedef struct FxWaveHost230_fxdiscs16drawr1 {
    /* 0x000 */ u8 pad0[0x230];
    /* 0x230 */ Mtx view;
} FxWaveHost230_fxdiscs16drawr1;

typedef struct FxDiscs16DrawWork_fxdiscs16drawr1 {
    /* 0x000 */ u8 pad0[0x650];
    /* 0x650 */ Vec org[16];
    /* 0x710 */ u8 pad710[0xD0];
    /* 0x7E0 */ u8 ca[3];
    /* 0x7E3 */ u8 pad7E3;
    /* 0x7E4 */ u8 cb[3];
} FxDiscs16DrawWork_fxdiscs16drawr1;

typedef struct FxDiscs16Scratch_fxdiscs16drawr1 {
    /* 0x000 */ u8 pad0[0x51D0];
    /* 0x51D0 */ f32 zr[16];
    /* 0x5210 */ f32 sin_t[16][2][17];
    /* 0x5A90 */ f32 cos_t[16][2][17];
    /* 0x6310 */ u8 alpha_a[16];
    /* 0x6320 */ u8 alpha_b[16];
} FxDiscs16Scratch_fxdiscs16drawr1;

static void fx_discs16_draw_r1(FxWaveHost230_fxdiscs16drawr1* host, FxDiscs16DrawWork_fxdiscs16drawr1* w, FxDiscs16Scratch_fxdiscs16drawr1* s)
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
    for (j = 0; j < 16; j++) {
        fn_800A2768(&w->org[j], host->view, &vp, &depth);
        bias = 2.0f * s->zr[j];
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->ca[0];
                q.v[0].color.g = w->ca[1];
                q.v[0].color.b = w->ca[2];
                q.v[0].color.a = s->alpha_a[j];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = s->alpha_b[j];
                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = s->alpha_b[j];
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
                q.v[3].color.a = s->alpha_b[j];
                for (i = 0; i < 16; i += 2) {
                    q.v[1].pos = vp;
                    q.v[2].pos = vp;
                    q.v[3].pos = vp;
                    q.v[0].pos = vp;
                    q.v[1].pos.x += s->sin_t[j][0][i];
                    q.v[1].pos.y += s->cos_t[j][0][i];
                    q.v[2].pos.x += s->sin_t[j][0][i + 1];
                    q.v[2].pos.y += s->cos_t[j][0][i + 1];
                    q.v[3].pos.x += s->sin_t[j][0][i + 2];
                    q.v[3].pos.y += s->cos_t[j][0][i + 2];
                    fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            } else {
                q.v[0].color.r = w->cb[0];
                q.v[0].color.g = w->cb[1];
                q.v[0].color.b = w->cb[2];
                q.v[0].color.a = s->alpha_b[j];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = s->alpha_b[j];
                q.v[2].color.r = 0;
                q.v[2].color.g = 0;
                q.v[2].color.b = 0;
                q.v[2].color.a = 0;
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {
                    q.v[0].pos = vp;
                    q.v[1].pos = vp;
                    q.v[2].pos = vp;
                    q.v[3].pos = vp;
                    q.v[0].pos.x += s->sin_t[j][0][i];
                    q.v[0].pos.y += s->cos_t[j][0][i];
                    q.v[1].pos.x += s->sin_t[j][0][i + 1];
                    q.v[1].pos.y += s->cos_t[j][0][i + 1];
                    q.v[2].pos.x += s->sin_t[j][1][i + 1];
                    q.v[2].pos.y += s->cos_t[j][1][i + 1];
                    q.v[3].pos.x += s->sin_t[j][1][i];
                    q.v[3].pos.y += s->cos_t[j][1][i];
                    fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            }
        }
    }
}

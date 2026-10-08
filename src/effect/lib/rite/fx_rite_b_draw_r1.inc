/* Retargeted from fx_rite_b_draw (same code at other offsets and constants). */
/*
 * Draws the two spiralling bands of the rite (fx_rite_b_place): each band origin is moved to view space; the
 * first circle is drawn as eight quads (the origin in colour 1, the rim in colour 2), the ring between the two
 * circles as sixteen quads (colour 2 inside, nothing outside). The depth of the second band is biased by its
 * second radius.
 */
typedef struct FxWaveHost230_fxritebdrawr1 {
    /* 0x000 */ u8 pad0[0x230];
    /* 0x230 */ Mtx view;
} FxWaveHost230_fxritebdrawr1;

typedef struct FxRiteWork_fxritebdrawr1 {
    /* 0x000 */ u8 pad0[0x60];
    /* 0x060 */ Vec org[2];
    /* 0x078 */ u8 pad78[0x8];
    /* 0x080 */ f32 rb[2];
    /* 0x088 */ u8 pad88[0x8];
    /* 0x090 */ u8 cb1[4];
    /* 0x094 */ u8 pad94;
    /* 0x095 */ u8 cb2[4];
} FxRiteWork_fxritebdrawr1;

typedef struct FxRiteScratch_fxritebdrawr1 {
    /* 0x000 */ u8 pad0[0x5E8];
    /* 0x5E8 */ f32 sin_b[2][2][17];
    /* 0x6F8 */ u8 pad6F8[0x80];
    /* 0x778 */ f32 cos_b[2][2][17];
} FxRiteScratch_fxritebdrawr1;

static void fx_rite_b_draw_r1(FxWaveHost230_fxritebdrawr1* host, FxRiteWork_fxritebdrawr1* w, FxRiteScratch_fxritebdrawr1* s)
{
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    Vec vp;
    f32 depth;
    s32 j;
    s32 m;
    s32 i;
    s32 bias;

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
        fn_800A2768(&w->org[j], host->view, &vp, &depth);
        if (j == 0) {
            bias = 0;
        } else {
            bias = (s32)w->rb[j];
        }
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->cb1[0];
                q.v[0].color.g = w->cb1[1];
                q.v[0].color.b = w->cb1[2];
                q.v[0].color.a = w->cb1[3];
                q.v[1].color.r = w->cb2[0];
                q.v[1].color.g = w->cb2[1];
                q.v[1].color.b = w->cb2[2];
                q.v[1].color.a = w->cb2[3];
                q.v[2].color.r = w->cb2[0];
                q.v[2].color.g = w->cb2[1];
                q.v[2].color.b = w->cb2[2];
                q.v[2].color.a = w->cb2[3];
                q.v[3].color.r = w->cb2[0];
                q.v[3].color.g = w->cb2[1];
                q.v[3].color.b = w->cb2[2];
                q.v[3].color.a = w->cb2[3];
                for (i = 0; i < 24; i += 2) {
                    q.v[1].pos = vp;
                    q.v[2].pos = vp;
                    q.v[3].pos = vp;
                    q.v[0].pos = vp;
                    q.v[1].pos.x += s->sin_b[j][0][i];
                    q.v[1].pos.y += s->cos_b[j][0][i];
                    q.v[2].pos.x += s->sin_b[j][0][i + 1];
                    q.v[2].pos.y += s->cos_b[j][0][i + 1];
                    q.v[3].pos.x += s->sin_b[j][0][i + 2];
                    q.v[3].pos.y += s->cos_b[j][0][i + 2];
                    fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                }
            } else {
                q.v[0].color.r = w->cb2[0];
                q.v[0].color.g = w->cb2[1];
                q.v[0].color.b = w->cb2[2];
                q.v[0].color.a = w->cb2[3];
                q.v[1].color.r = w->cb2[0];
                q.v[1].color.g = w->cb2[1];
                q.v[1].color.b = w->cb2[2];
                q.v[1].color.a = w->cb2[3];
                q.v[2].color.r = 0;
                q.v[2].color.g = 0;
                q.v[2].color.b = 0;
                q.v[2].color.a = 0;
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
                for (i = 0; i < 24; i++) {
                    q.v[0].pos = vp;
                    q.v[1].pos = vp;
                    q.v[2].pos = vp;
                    q.v[3].pos = vp;
                    q.v[0].pos.x += s->sin_b[j][0][i];
                    q.v[0].pos.y += s->cos_b[j][0][i];
                    q.v[1].pos.x += s->sin_b[j][0][i + 1];
                    q.v[1].pos.y += s->cos_b[j][0][i + 1];
                    q.v[2].pos.x += s->sin_b[j][1][i + 1];
                    q.v[2].pos.y += s->cos_b[j][1][i + 1];
                    q.v[3].pos.x += s->sin_b[j][1][i];
                    q.v[3].pos.y += s->cos_b[j][1][i];
                    fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                }
            }
        }
    }
}

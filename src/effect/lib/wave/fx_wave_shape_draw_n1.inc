/* Retargeted from fx_wave_shape_draw (same code at other offsets and constants). */
/*
 * Draws the cross-section band of the wave ring (fx_wave_shape filled the tables) while its progress t is in
 * (0, 0x4000): point0 is moved to view space and the band between the outer and the inner circle is drawn as 32
 * quads, fading from nothing at the outer rim to colour A with the shape alpha at the inner one. The depth is
 * biased by 1.
 */
typedef struct FxWaveWork_fxwaveshapedrawn1 {
    /* 0x000 */ u8 pad0[0x10C];
    /* 0x10C */ u8 ca_r;
    /* 0x10D */ u8 ca_g;
    /* 0x10E */ u8 ca_b;
    /* 0x10F */ u8 cb_r;
    /* 0x110 */ u8 cb_g;
    /* 0x111 */ u8 cb_b;
    /* 0x112 */ u8 pad112[0x7AA];
    /* 0x8BC */ s32 t;
} FxWaveWork_fxwaveshapedrawn1;

typedef struct FxWaveScratch_fxwaveshapedrawn1 {
    /* 0x000 */ u8 pad0[0x908];
    /* 0x908 */ Vec point0;
    /* 0x914 */ f32 out_sin[33];
    /* 0x998 */ f32 in_sin[33];
    /* 0xA1C */ f32 out_cos[33];
    /* 0xAA0 */ f32 in_cos[33];
    /* 0xB24 */ u8 shape_alpha;
} FxWaveScratch_fxwaveshapedrawn1;

static void fx_wave_shape_draw_n1(FxWaveHost230* host, FxWaveWork_fxwaveshapedrawn1* w, FxWaveScratch_fxwaveshapedrawn1* s)
{
    f32 depth;
    Vec vp;
    FxQuadCP q;
    GfxPrim dead;
    GfxOT* ot;
    s32 k;
    s32 m;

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
    if (w->t > 0 && w->t < 0x4000) {
        fn_800A2768(&s->point0, host->view, &vp, &depth);
        for (m = 0; m < 1; m++) {
            if (m == 0) {
                q.v[0].color.r = w->cb_r;
                q.v[0].color.g = w->cb_g;
                q.v[0].color.b = w->cb_b;
                q.v[0].color.a = 0;
                q.v[1].color.r = w->cb_r;
                q.v[1].color.g = w->cb_g;
                q.v[1].color.b = w->cb_b;
                q.v[1].color.a = 0;
                q.v[2].color.r = w->ca_r;
                q.v[2].color.g = w->ca_g;
                q.v[2].color.b = w->ca_b;
                q.v[2].color.a = s->shape_alpha;
                q.v[3].color.r = w->ca_r;
                q.v[3].color.g = w->ca_g;
                q.v[3].color.b = w->ca_b;
                q.v[3].color.a = s->shape_alpha;
            } else {
                q.v[0].color.r = w->ca_r;
                q.v[0].color.g = w->ca_g;
                q.v[0].color.b = w->ca_b;
                q.v[0].color.a = s->shape_alpha;
                q.v[1].color.r = w->ca_r;
                q.v[1].color.g = w->ca_g;
                q.v[1].color.b = w->ca_b;
                q.v[1].color.a = s->shape_alpha;
                q.v[2].color.r = w->cb_r;
                q.v[2].color.g = w->cb_g;
                q.v[2].color.b = w->cb_b;
                q.v[2].color.a = 0;
                q.v[3].color.r = w->cb_r;
                q.v[3].color.g = w->cb_g;
                q.v[3].color.b = w->cb_b;
                q.v[3].color.a = 0;
            }
        }
        for (k = 0; k < 32; k++) {
            q.v[0].pos = vp;
            q.v[1].pos = vp;
            q.v[2].pos = vp;
            q.v[3].pos = vp;
            q.v[0].pos.x += s->out_sin[k];
            q.v[0].pos.y += s->out_cos[k];
            q.v[1].pos.x += s->out_sin[k + 1];
            q.v[1].pos.y += s->out_cos[k + 1];
            q.v[2].pos.x += s->in_sin[k + 1];
            q.v[2].pos.y += s->in_cos[k + 1];
            q.v[3].pos.x += s->in_sin[k];
            q.v[3].pos.y += s->in_cos[k];
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * depth) - 1);
        }
    }
}

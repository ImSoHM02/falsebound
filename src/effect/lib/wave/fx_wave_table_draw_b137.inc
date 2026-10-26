/* b137's copy of fx_wave_table_draw_r1: b137's offsets, and the depth is always biased by the second radius. */
/*
 * Draws the disc of the wave ring (fx_wave_table filled the two 17-entry sine/cosine tables): its centre
 * (center2) is moved to view space; the first radius is drawn as eight quads (the centre in colour 0 and the
 * rim in colour 1, three consecutive rim points per quad), the band between the two radii as sixteen quads
 * (colour 1 on the inner rim, nothing on the outer). The one-pass n loop is a loop over the bands between
 * consecutive rings (sin_tab[n], sin_tab[n + 1]; one band here); this copy always biases the depth.
 */
typedef struct FxWaveWork_fxwavetabledrawr1_fxwavetabledrawb137 {
    /* 0x000 */ u8 pad0[0x660];
    /* 0x660 */ Vec center2;
    /* 0x66C */ u8 pad66C[0x4];
    /* 0x670 */ f32 radius1;
    /* 0x674 */ u8 pad674[0x8];
    /* 0x67C */ u8 d0r;
    /* 0x67D */ u8 d0g;
    /* 0x67E */ u8 d0b;
    /* 0x67F */ u8 d0a;
    /* 0x680 */ u8 pad680;
    /* 0x681 */ u8 d1r;
    /* 0x682 */ u8 d1g;
    /* 0x683 */ u8 d1b;
    /* 0x684 */ u8 d1a;
} FxWaveWork_fxwavetabledrawr1_fxwavetabledrawb137;

typedef struct FxWaveScratch_fxwavetabledrawr1_fxwavetabledrawb137 {
    /* 0x000 */ u8 pad0[0x418C];
    /* 0x418C */ f32 sin_tab[2][17];
    /* 0x4214 */ f32 cos_tab[2][17];
} FxWaveScratch_fxwavetabledrawr1_fxwavetabledrawb137;

static void fx_wave_table_draw_b137(FxWaveHost230* host, FxWaveWork_fxwavetabledrawr1_fxwavetabledrawb137* w, FxWaveScratch_fxwavetabledrawr1_fxwavetabledrawb137* s)
{
    f32 depth;
    FxProjSlot vpx;
    FxQuadCP q;
    GfxPrim dead;
    s32 m;
    s32 i;
    GfxOT* ot;
    s32 bias;
    s32 n;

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
    for (n = 0; n < 1; n++) {
        math_world_to_view(&w->center2, host->view, &vpx.pos, &depth);
        bias = (s32)w->radius1;
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->d0r;
                q.v[0].color.g = w->d0g;
                q.v[0].color.b = w->d0b;
                q.v[0].color.a = w->d0a;
                q.v[1].color.r = w->d1r;
                q.v[1].color.g = w->d1g;
                q.v[1].color.b = w->d1b;
                q.v[1].color.a = w->d1a;
                q.v[2].color.r = w->d1r;
                q.v[2].color.g = w->d1g;
                q.v[2].color.b = w->d1b;
                q.v[2].color.a = w->d1a;
                q.v[3].color.r = w->d1r;
                q.v[3].color.g = w->d1g;
                q.v[3].color.b = w->d1b;
                q.v[3].color.a = w->d1a;
                for (i = 0; i < 16; i += 2) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[1].pos.x += s->sin_tab[n][i];
                    q.v[1].pos.y += s->cos_tab[n][i];
                    q.v[2].pos.x += s->sin_tab[n][i + 1];
                    q.v[2].pos.y += s->cos_tab[n][i + 1];
                    q.v[3].pos.x += s->sin_tab[n][i + 2];
                    q.v[3].pos.y += s->cos_tab[n][i + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                }
            } else {
                q.v[0].color.r = w->d1r;
                q.v[0].color.g = w->d1g;
                q.v[0].color.b = w->d1b;
                q.v[0].color.a = w->d1a;
                q.v[1].color.r = w->d1r;
                q.v[1].color.g = w->d1g;
                q.v[1].color.b = w->d1b;
                q.v[1].color.a = w->d1a;
                q.v[2].color.r = 0;
                q.v[2].color.g = 0;
                q.v[2].color.b = 0;
                q.v[2].color.a = 0;
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->sin_tab[n][i];
                    q.v[0].pos.y += s->cos_tab[n][i];
                    q.v[1].pos.x += s->sin_tab[n][i + 1];
                    q.v[1].pos.y += s->cos_tab[n][i + 1];
                    q.v[2].pos.x += s->sin_tab[n + 1][i + 1];
                    q.v[2].pos.y += s->cos_tab[n + 1][i + 1];
                    q.v[3].pos.x += s->sin_tab[n + 1][i];
                    q.v[3].pos.y += s->cos_tab[n + 1][i];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                }
            }
        }
    }
}

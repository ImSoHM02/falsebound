/* Same code as fx_wave_table_draw, with other field offsets and constants. */
/*
 * Draws the disc of the wave ring (fx_wave_table filled the two 17-entry sine/cosine tables): its centre
 * (center2) is moved to view space. The n radius is drawn as eight quads (the centre in colour 0 and the
 * rim in colour 1, three consecutive rim points per quad), the band between the two radii as sixteen quads
 * (colour 1 on the inner rim, nothing on the outer). The depth is biased by the second radius unless the
 * disc is the n one (always, here).
 */
typedef struct FxWaveTableDrawR1Work {
    /* 0x000 */ u8 pad0[0x9E0];
    /* 0x9E0 */ Vec center2;
    /* 0x9EC */ u8 pad9EC[0x4];
    /* 0x9F0 */ f32 radius1;
    /* 0x9F4 */ u8 pad9F4[0x8];
    /* 0x9FC */ u8 d0r;
    /* 0x9FD */ u8 d0g;
    /* 0x9FE */ u8 d0b;
    /* 0x9FF */ u8 d0a;
    /* 0xA00 */ u8 padA00;
    /* 0xA01 */ u8 d1r;
    /* 0xA02 */ u8 d1g;
    /* 0xA03 */ u8 d1b;
    /* 0xA04 */ u8 d1a;
} FxWaveTableDrawR1Work;

typedef struct FxWaveTableDrawR1Scratch {
    /* 0x000 */ u8 pad0[0x57B8];
    /* 0x57B8 */ f32 sin_tab[2][17];
    /* 0x5840 */ f32 cos_tab[2][17];
} FxWaveTableDrawR1Scratch;

static void fx_wave_table_draw_r1(FxWaveHost230* host, FxWaveTableDrawR1Work* w, FxWaveTableDrawR1Scratch* s)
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
    for (n = 0; n < 1; n++) {
        math_world_to_view(&w->center2, host->view, &vpx.pos, &depth);
        if (n == 0) {
            bias = 0;
        } else {
            bias = (s32)w->radius1;
        }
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

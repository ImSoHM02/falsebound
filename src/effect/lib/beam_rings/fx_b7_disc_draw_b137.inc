/*
 * b137's copy of fx_b7_disc_draw: twelve discs, drawn while their life is positive and their progress below 0x4000,
 * centred on points kept in the work area and moved to view space with the host's view at +0x290.
 */
typedef struct FxB137DiscWork {
    /* 0x000 */ u8 pad0[0x188];
    /* 0x188 */ s32 life[12];
    /* 0x1B8 */ u8 pad1B8[0x1F0 - 0x1B8];
    /* 0x1F0 */ Vec pos[12];
    /* 0x280 */ u8 pad280[0x2B0 - 0x280];
    /* 0x2B0 */ f32 r2[12];
    /* 0x2E0 */ u8 pad2E0[0x2F0 - 0x2E0];
    /* 0x2F0 */ FxB7Col5 dc0;
    /* 0x2F5 */ FxB7Col5 dc1;
    /* 0x2FA */ u8 pad2FA[0x304 - 0x2FA];
    /* 0x304 */ s32 prog[12];
} FxB137DiscWork;

typedef struct FxB137DiscScratch {
    /* 0x0000 */ u8 pad0[0x9C4];
    /* 0x09C4 */ f32 sn[12][2][17];
    /* 0x1024 */ f32 cs[12][2][17];
} FxB137DiscScratch;

static void fx_b7_disc_draw_b137(FxWaveHost* host, FxB137DiscWork* w, FxB137DiscScratch* s)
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
    for (e = 0; e < 12; e++) {
        if (w->life[e] > 0 && w->prog[e] < 0x4000) {
            math_world_to_view(&w->pos[e], host->view, &vpx.pos, &depth);
            bias = (s32)w->r2[e];
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->dc0.c[0];
                    q.v[0].color.g = w->dc0.c[1];
                    q.v[0].color.b = w->dc0.c[2];
                    q.v[0].color.a = w->dc0.c[3];
                    q.v[1].color.r = w->dc1.c[0];
                    q.v[1].color.g = w->dc1.c[1];
                    q.v[1].color.b = w->dc1.c[2];
                    q.v[1].color.a = w->dc1.c[3];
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
                        q.v[1].pos.x += s->sn[e][0][i];
                        q.v[1].pos.y += s->cs[e][0][i];
                        q.v[2].pos.x += s->sn[e][0][i + 1];
                        q.v[2].pos.y += s->cs[e][0][i + 1];
                        q.v[3].pos.x += s->sn[e][0][i + 2];
                        q.v[3].pos.y += s->cs[e][0][i + 2];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                    }
                } else {
                    q.v[0].color.r = w->dc1.c[0];
                    q.v[0].color.g = w->dc1.c[1];
                    q.v[0].color.b = w->dc1.c[2];
                    q.v[0].color.a = w->dc1.c[3];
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
                        q.v[0].pos.x += s->sn[e][0][i];
                        q.v[0].pos.y += s->cs[e][0][i];
                        q.v[1].pos.x += s->sn[e][0][i + 1];
                        q.v[1].pos.y += s->cs[e][0][i + 1];
                        q.v[2].pos.x += s->sn[e][1][i + 1];
                        q.v[2].pos.y += s->cs[e][1][i + 1];
                        q.v[3].pos.x += s->sn[e][1][i];
                        q.v[3].pos.y += s->cs[e][1][i];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                    }
                }
            }
        }
    }
}

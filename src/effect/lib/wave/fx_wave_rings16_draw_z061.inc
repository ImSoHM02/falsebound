/*
 * z061's copy of fx_wave_rings16_draw: the work offsets of z061, the ring points at +0x78 of each 0xCC-byte scratch
 * record, and each ring drawn through the matrix of its target (w->mtx[w->tgt16[e]]) instead of the host's view
 * (the host is unused; the target index is read first in each ring). Otherwise fx_wave_rings16_draw's body.
 */
typedef struct FxWaveRings16DrawZ061Work {
    /* 0x000 */ u8 pad0[0x78];
    /* 0x078 */ Mtx mtx[6];
    /* 0x198 */ s32 tgt16[16]; /* the target of each ring */
    /* 0x1D8 */ u8 pad1D8[0x3F0 - 0x1D8];
    /* 0x3F0 */ f32 line_w;
    /* 0x3F4 */ f32 line_k;
    /* 0x3F8 */ u8 pad3F8[0x40C - 0x3F8];
    /* 0x40C */ GXColor col0;
    /* 0x410 */ GXColor col1;
} FxWaveRings16DrawZ061Work;

typedef struct FxWaveRings16DrawZ061Scratch {
    struct {
        /* 0x00 */ u8 pad0[0x78];
        /* 0x78 */ Vec v78; /* the first of 17 points, running on past the record */
        /* 0x84 */ u8 pad84[0xCC - 0x84];
    } rec[16];
} FxWaveRings16DrawZ061Scratch;

static void fx_wave_rings16_draw_z061(FxWaveHost* host, FxWaveRings16DrawZ061Work* w, FxWaveRings16DrawZ061Scratch* s)
{
    f32 depth[16][17];
    FxLineOut cur;
    FxLineOut prev;
    GfxPrim dead;
    f32 seg_depth[2];
    FxProjSlot view_pt;
    FxQuadCP q;
    s32 e;
    s32 m;
    s32 k;
    s32 left;
    GfxOT* ot;
    u8 r0, g0, b0, r1, g1, b1;
    s32 left1;
    s32 alpha0;
    s32 target;
    u8 al1_left, al0_left, al1_left1, al0_left1;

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
    for (e = 0; e < 16; e++) {
        target = w->tgt16[e];
        r0 = w->col0.r;
        g0 = w->col0.g;
        b0 = w->col0.b;
        r1 = w->col1.r;
        g1 = w->col1.g;
        b1 = w->col1.b;
        for (k = 0; k <= 16; k++) {
            math_world_to_view(&(&s->rec[e].v78)[k], w->mtx[target], &view_pt.pos, &depth[e][k]);
            (&s->rec[e].v78)[k] = view_pt.pos;
        }
        for (m = 0; m < 4; m++) {
            for (k = 0; k < 16; k++) {
                left = 16 - k;
                alpha0 = w->col0.a;
                left1 = left + 1;
                al1_left = (w->col1.a * left) / 16;
                al0_left = (alpha0 * left) / 16;
                al1_left1 = (w->col1.a * left1) / 16;
                al0_left1 = (alpha0 * left1) / 16;
                switch (m) {
                case 0:
                case 1:
                    q.v[0].color.r = r1;
                    q.v[0].color.g = g1;
                    q.v[0].color.b = b1;
                    q.v[0].color.a = al1_left1;
                    q.v[1].color.r = r0;
                    q.v[1].color.g = g0;
                    q.v[1].color.b = b0;
                    q.v[1].color.a = al0_left1;
                    q.v[2].color.r = r0;
                    q.v[2].color.g = g0;
                    q.v[2].color.b = b0;
                    q.v[2].color.a = al0_left;
                    q.v[3].color.r = r1;
                    q.v[3].color.g = g1;
                    q.v[3].color.b = b1;
                    q.v[3].color.a = al1_left;
                    break;
                case 2:
                case 3:
                    q.v[0].color.r = 0;
                    q.v[0].color.g = 0;
                    q.v[0].color.b = 0;
                    q.v[0].color.a = 0;
                    q.v[1].color.r = r1;
                    q.v[1].color.g = g1;
                    q.v[1].color.b = b1;
                    q.v[1].color.a = al1_left1;
                    q.v[2].color.r = r1;
                    q.v[2].color.g = g1;
                    q.v[2].color.b = b1;
                    q.v[2].color.a = al1_left;
                    q.v[3].color.r = 0;
                    q.v[3].color.g = 0;
                    q.v[3].color.b = 0;
                    q.v[3].color.a = 0;
                    break;
                }
                seg_depth[0] = depth[e][k];
                seg_depth[1] = depth[e][k + 1];
                fx_line_quads(cur.v, (&s->rec[e].v78)[k], (&s->rec[e].v78)[k + 1], seg_depth, w->line_w, w->line_w, w->line_k);
                if (k == 0) {
                    q.v[0].pos = cur.v[m * 4];
                    q.v[1].pos = cur.v[m * 4 + 1];
                    q.v[2].pos = cur.v[m * 4 + 2];
                    q.v[3].pos = cur.v[m * 4 + 3];
                } else {
                    q.v[0].pos = prev.v[m * 4 + 3];
                    q.v[1].pos = prev.v[m * 4 + 2];
                    q.v[2].pos = cur.v[m * 4 + 2];
                    q.v[3].pos = cur.v[m * 4 + 3];
                }
                prev = cur;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}

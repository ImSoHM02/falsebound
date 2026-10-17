/* Retargeted from fx_swirl_b_draw (same code at other offsets and constants). */
/*
 * Draws the points of the 32 B rings of the swirl whose progress is in (0, 0x4000): every point is a textured
 * square (one of three cells of the texture, by point and ring number), moved to view space, turned by an
 * angle that grows with the point and ring number, of the point's glow size and the ring colour; the
 * depth is shifted by zoff and zoff2.
 */
typedef struct FxSwirlWork_fxswirlbdrawr1 {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padC[0x30];
    /* 0x03C */ f32 zoff;
    /* 0x040 */ u8 pad40[0x34];
    /* 0x074 */ f32 zoff2;
    /* 0x078 */ s32 progB[32];
    /* 0x0F8 */ u8 padF8[0x20];
    /* 0x118 */ u8 colB[4];
} FxSwirlWork_fxswirlbdrawr1;

typedef struct FxSwirlScratch_fxswirlbdrawr1 {
    /* 0x000 */ u8 pad0[0x14F0];
    /* 0x14F0 */ Vec ringB[32][16];
    /* 0x2CF0 */ f32 sizeB[32][16];
} FxSwirlScratch_fxswirlbdrawr1;

static void fx_swirl_b_draw_r1(FxWaveHost* host, FxSwirlWork_fxswirlbdrawr1* w, FxSwirlScratch_fxswirlbdrawr1* s)
{
    FxQuad1C q;
    FxProjSlot vp;
    GfxPrim dead;
    Vec tmp;
    GfxOT* ot;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    f32 u0;
    f32 u1;
    s32 j;
    s32 k;
    s16 r;
    s32 a;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 jj;
    s32 kk;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.75f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.75f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    cr = w->colB[0];
    cg = w->colB[1];
    cb = w->colB[2];
    ca = w->colB[3];
    q.color.r = cr;
    q.color.g = cg;
    q.color.b = cb;
    q.color.a = ca;
    for (j = 0, jj = 7; j < 32; j++, jj++) {
        if (w->progB[j] > 0 && w->progB[j] < 0x4000) {
            for (k = 0, kk = 7; k < 16; k++, kk++) {
                r = (((jj + kk) % 3) << 5) + 0x20;
                a = (k % 3) * 0x850 + (jj + kk) * 0x4850;
                u0 = (f32)(r + 0x00) / 128.0f;
                u1 = (f32)(r + 0x20) / 128.0f;
                q.v[0].uv.v = 0.0f;
                q.v[1].uv.v = 0.0f;
                q.v[2].uv.v = 1.0f;
                q.v[3].uv.v = 1.0f;
                q.v[0].uv.u = u0;
                q.v[1].uv.u = u1;
                q.v[2].uv.u = u1;
                q.v[3].uv.u = u0;
                math_world_to_view(&s->ringB[j][k], host->view, &vp.pos, &depth);
                tmp = vp.pos;
                sz = s->sizeB[j][k];
                dx = sz * fn_800A99F4(a - 0x2000);
                dy = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = tmp;
                q.v[1].pos = tmp;
                q.v[2].pos = tmp;
                q.v[3].pos = tmp;
                q.v[0].pos.x += dx;
                q.v[0].pos.y += dy;
                q.v[1].pos.x -= dy;
                q.v[1].pos.y += dx;
                q.v[2].pos.x -= dx;
                q.v[2].pos.y -= dy;
                q.v[3].pos.x += dy;
                q.v[3].pos.y -= dx;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * ((depth - w->zoff) - w->zoff2)));
            }
        }
    }
}

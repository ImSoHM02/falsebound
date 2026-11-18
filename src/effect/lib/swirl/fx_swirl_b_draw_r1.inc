/* Same code as fx_swirl_b_draw, with other field offsets and constants. */
/*
 * Draws the points of the 32 B rings of the swirl whose progress is in (0, 0x4000): every point is a textured
 * square (one of three cells of the texture, by point and ring number), moved to view space, turned by an
 * angle that grows with the point and ring number, of the point's glow size and the ring colour. The
 * depth is shifted by zoff and zoff2.
 */
typedef struct FxSwirlBDrawR1Work {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padC[0x30];
    /* 0x03C */ f32 zoff;
    /* 0x040 */ u8 pad40[0x34];
    /* 0x074 */ f32 zoff2;
    /* 0x078 */ s32 progB[32];
    /* 0x0F8 */ u8 padF8[0x20];
    /* 0x118 */ u8 colB[4];
} FxSwirlBDrawR1Work;

typedef struct FxSwirlBDrawR1Scratch {
    /* 0x000 */ u8 pad0[0x14F0];
    /* 0x14F0 */ Vec ringB[32][16];
    /* 0x2CF0 */ f32 sizeB[32][16];
} FxSwirlBDrawR1Scratch;

static void fx_swirl_b_draw_r1(FxWaveHost* host, FxSwirlBDrawR1Work* w, FxSwirlBDrawR1Scratch* s)
{
    FxQuad1C q;
    FxProjSlot proj;
    GfxPrim dead;
    Vec tmp;
    GfxOT* ot;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 size;
    f32 u_left;
    f32 u_right;
    s32 j;
    s32 k;
    s16 cell_x;
    s32 spin;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 ring_seed;
    s32 point_seed;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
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
    for (j = 0, ring_seed = 7; j < 32; j++, ring_seed++) {
        if (w->progB[j] > 0 && w->progB[j] < 0x4000) {
            for (k = 0, point_seed = 7; k < 16; k++, point_seed++) {
                cell_x = (((ring_seed + point_seed) % 3) << 5) + 0x20;
                spin = (k % 3) * 0x850 + (ring_seed + point_seed) * 0x4850;
                u_left = (f32)(cell_x + 0x00) / 128.0f;
                u_right = (f32)(cell_x + 0x20) / 128.0f;
                q.v[0].uv.v = 0.0f;
                q.v[1].uv.v = 0.0f;
                q.v[2].uv.v = 1.0f;
                q.v[3].uv.v = 1.0f;
                q.v[0].uv.u = u_left;
                q.v[1].uv.u = u_right;
                q.v[2].uv.u = u_right;
                q.v[3].uv.u = u_left;
                math_world_to_view(&s->ringB[j][k], host->view, &proj.pos, &depth);
                tmp = proj.pos;
                size = s->sizeB[j][k];
                dx = size * math_sin(spin - 0x2000);
                dy = size * math_sin(spin + 0x2000);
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

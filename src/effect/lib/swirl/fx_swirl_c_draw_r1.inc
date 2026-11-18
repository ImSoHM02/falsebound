/* Same code as fx_swirl_c_draw, with other field offsets and constants. */
/*
 * Draws the points of the 16 C rings of the swirl whose progress is in (0, 0x4000): like ring B, but the
 * colour is the ring colour C with the ring's own alpha and only quads farther than zmin are drawn.
 */
typedef struct FxSwirlCDrawR1Work {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padC[0x28];
    /* 0x034 */ f32 zmin;
    /* 0x038 */ u8 pad38[0xE4];
    /* 0x11C */ s32 progC[16];
    /* 0x15C */ u8 pad15C[0x68];
    /* 0x1C4 */ u8 colC[3];
} FxSwirlCDrawR1Work;

typedef struct FxSwirlCDrawR1Scratch {
    /* 0x000 */ u8 pad0[0x34F0];
    /* 0x34F0 */ Vec ringC[16][16];
    /* 0x40F0 */ f32 sizeC[16][16];
    /* 0x44F0 */ u8 alphaC[16];
} FxSwirlCDrawR1Scratch;

static void fx_swirl_c_draw_r1(FxWaveHost* host, FxSwirlCDrawR1Work* w, FxSwirlCDrawR1Scratch* s)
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
    for (j = 0, ring_seed = 7; j < 16; j++, ring_seed++) {
        if (w->progC[j] > 0 && w->progC[j] < 0x4000) {
            cr = w->colC[0];
            cg = w->colC[1];
            cb = w->colC[2];
            ca = s->alphaC[j];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            for (k = 0, point_seed = 7; k < 16; k++, point_seed++) {
                spin = (k % 3) * 0x850 + (ring_seed + point_seed) * 0x4850;
                cell_x = (((ring_seed + point_seed) % 3) << 5) + 0x20;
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
                math_world_to_view(&s->ringC[j][k], host->view, &proj.pos, &depth);
                tmp = proj.pos;
                size = s->sizeC[j][k];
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
                if (w->zmin < depth) {
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
                }
            }
        }
    }
}

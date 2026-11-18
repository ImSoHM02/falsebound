/*
 * Draws the points of the swirl's two A rings (one while the phase is 0 or less): 48 textured squares per
 * ring for the points whose progress is in (0, 0x4000), like ring C but with the colour A. Only quads farther
 * than 1.5 zmin are drawn, their depth shifted by zoffA (b117's variant, FxSwirl4Work).
 */
static void fx_swirl_a_draw_n1(FxWaveHost* host, FxSwirl4Work* w, FxSwirl4Scratch* s)
{
    FxQuad1C q;
    FxProjSlot proj;
    GfxPrim dead;
    Vec tmp;
    GfxOT* ot;
    s32 n;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 size;
    f32 u_left;
    f32 u_right;
    s32 j;
    s16 cell_x;
    s32 spin;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 ring_seed;
    s32 point_seed;

    ot = gfx_get_ot();
    n = 2;
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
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
    cr = w->colA[0];
    cg = w->colA[1];
    cb = w->colA[2];
    ca = w->colA[3];
    q.color.r = cr;
    q.color.g = cg;
    q.color.b = cb;
    q.color.a = ca;
    if (w->phase <= 0) {
        n = 1;
    }
    for (j = 0, ring_seed = 7; j < n; j++, ring_seed++) {
        for (k = 0, point_seed = 7; k < 48; k++, point_seed++) {
            if (w->progA[k] > 0 && w->progA[k] < 0x4000) {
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
                math_world_to_view(&s->ringA[j][k], host->view, &proj.pos, &depth);
                tmp = proj.pos;
                size = s->sizeA[j][k];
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
                if (1.5f * w->zmin < depth) {
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - w->zoffA)));
                }
            }
        }
    }
}

/*
 * Draws the grid of the b019 family (b019, z010) placed by fx_b19_grid_place: 12 x 12 textured cells round the centre
 * (moved to view space), each a quad of the grid colour with the grid alpha and a 1/6-wide window of the texture
 * (u from 1 + 2 * row / 12, v from 2 * column / 12). While the wave runs the corners are the placed points; otherwise
 * each cell is a flat cell-size square at its point. Once the clock breaks up (mode 2) each corner also wobbles on an
 * ellipse of half the cell size by its own running seed. Two two-vertex prims are set up and never drawn.
 */
static void fx_b19_grid_draw(FxWaveHost230* host, FxB19Work* w, FxB19Scratch* s)
{
    s32 ang;
    FxRect1C r1;
    FxRect1C r2;
    FxQuad1C q;
    Vec p[4];
    Vec off[4];
    FxPrim1 dead;
    f32 depth[2];
    GfxOT* ot;
    GameTexBuf* tex;
    s32 j;
    s32 spin;
    f32 hx;
    f32 hy;
    f32 du;
    f32 u;
    f32 v;
    s32 i;
    u8 alpha;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 a3;
    u8 cr;
    u8 cg;
    u8 cb;
    s32 seed;

    ot = gfx_get_ot();
    spin = w->spin2;
    hx = 0.5f * w->cell.x;
    hy = 0.5f * w->cell.y;
    seed = 0x8532;
    du = 0.16666667f;
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    r1.hdr.flags = 0x807;
    r1.hdr.tag = 0x48;
    r1.hdr.count_m1 = 1;
    r1.hdr.tex_layers = 0;
    r1.hdr.vtx_prog = 0x9D9DB;
    r1.hdr.next = NULL;
    prim_set_mtx(&r1.hdr, 1);
    r2.hdr.flags = 0x807;
    r2.hdr.tag = 0x48;
    r2.hdr.count_m1 = 1;
    r2.hdr.tex_layers = 0;
    r2.hdr.vtx_prog = 0x9D9DB;
    r2.hdr.next = NULL;
    prim_set_mtx(&r2.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    tex = w->tex[3];
    prim_set_tex_keep_mode(&q.hdr, tex, 0);
    prim_set_tex(&q.hdr, tex, 0, 2, 2, 1, 1);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    tex = w->tex[3];
    prim_set_tex_keep_mode(&r1.hdr, tex, 0);
    prim_set_tex(&r1.hdr, tex, 0, 2, 2, 1, 1);
    r1.v[0].uv.u = 1.0f;
    r1.v[0].uv.v = 0.0f;
    r1.v[1].uv.u = 3.0f;
    r1.v[1].uv.v = 2.0f;
    prim_set_blend_mode(&r1.hdr, 0);
    tex = w->tex[3];
    prim_set_tex_keep_mode(&r2.hdr, tex, 0);
    prim_set_tex(&r2.hdr, tex, 0, 2, 2, 1, 1);
    r2.v[0].uv.u = 1.0f;
    r2.v[0].uv.v = 0.0f;
    r2.v[1].uv.u = 3.0f;
    r2.v[1].uv.v = 2.0f;
    prim_set_blend_mode(&r2.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&r1.hdr, 0x40000);
    prim_set_flag_bits(&r2.hdr, 0x40000);
    math_world_to_view(&w->org, host->view, &dead.pos, depth);
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            a0 = spin * (seed % 6);
            a1 = spin * (seed % 5) + 0x4358;
            a2 = spin * (seed % 7) + 0x3314;
            a3 = spin * (seed % 4) + 0x7872;
            alpha = s->galpha;
            if (alpha != 0) {
                u = 1.0f + 2.0f * (f32)i / 12.0f;
                v = 2.0f * (f32)j / 12.0f;
                cr = w->gcol[0];
                cg = w->gcol[1];
                cb = w->gcol[2];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = alpha;
                q.v[0].uv.u = u;
                q.v[0].uv.v = v;
                q.v[1].uv.u = u + du;
                q.v[1].uv.v = v;
                q.v[2].uv.u = u + du;
                q.v[2].uv.v = v + du;
                q.v[3].uv.u = u;
                q.v[3].uv.v = v + du;
                if (w->wave != 0) {
                    p[0] = s->pts[i][j];
                    p[1] = s->pts[i + 1][j];
                    p[2] = s->pts[i + 1][j + 1];
                    p[3] = s->pts[i][j + 1];
                } else {
                    p[0] = s->pts[i][j];
                    p[1] = s->pts[i][j];
                    p[2] = s->pts[i][j];
                    p[3] = s->pts[i][j];
                    p[1].x += w->cell.x;
                    p[2].x += w->cell.x;
                    p[2].y += w->cell.y;
                    p[3].y += w->cell.y;
                }
                if (w->mode > 1) {
                    ang = a0 + seed;
                    off[0].x = hx * math_sin(ang);
                    off[0].y = hy * math_sin(ang);
                    off[0].z = hx * math_sin(ang + 0x4000);
                    a1 += seed;
                    off[1].x = hx * math_sin(a1);
                    off[1].y = hy * math_sin(a1);
                    off[1].z = hx * math_sin(a1 + 0x4000);
                    a2 += seed;
                    off[2].x = hx * math_sin(a2);
                    off[2].y = hy * math_sin(a2);
                    off[2].z = hx * math_sin(a2 + 0x4000);
                    a3 += seed;
                    off[3].x = hx * math_sin(a3);
                    off[3].y = hy * math_sin(a3);
                    off[3].z = hx * math_sin(a3 + 0x4000);
                    PSVECAdd(&off[0], &p[0], &p[0]);
                    PSVECAdd(&off[1], &p[1], &p[1]);
                    PSVECAdd(&off[2], &p[2], &p[2]);
                    PSVECAdd(&off[3], &p[3], &p[3]);
                }
                PSVECAdd(&dead.pos, &p[0], &q.v[0].pos);
                PSVECAdd(&dead.pos, &p[1], &q.v[1].pos);
                PSVECAdd(&dead.pos, &p[2], &q.v[2].pos);
                PSVECAdd(&dead.pos, &p[3], &q.v[3].pos);
                gfx_submit(&q.hdr, ot, 0);
                seed += 0x9863;
            }
        }
    }
}

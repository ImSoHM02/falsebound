/*
 * Draws the points of the swirl's two A rings (one while the phase is 0 or less): 48 textured squares per
 * ring for the points whose progress is in (0, 0x4000), like ring C but with the colour A; only quads farther
 * than 1.5 zmin are drawn, their depth shifted by zoffA (b117's variant, FxSwirl4Work).
 */
static void fx_swirl_a_draw_n1(FxWaveHost* host, FxSwirl4Work* w, FxSwirl4Scratch* s)
{
    FxQuad1C q;
    FxProjSlot vp;
    GfxPrim dead;
    Vec tmp;
    GfxOT* ot;
    s32 n;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    f32 u0;
    f32 u1;
    s32 j;
    s16 r;
    s32 a;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    s32 jj;
    s32 kk;

    ot = fn_800A1998();
    n = 2;
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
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
    for (j = 0, jj = 7; j < n; j++, jj++) {
        for (k = 0, kk = 7; k < 48; k++, kk++) {
            if (w->progA[k] > 0 && w->progA[k] < 0x4000) {
                a = (k % 3) * 0x850 + (jj + kk) * 0x4850;
                r = (((jj + kk) % 3) << 5) + 0x20;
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
                math_world_to_view(&s->ringA[j][k], host->view, &vp.pos, &depth);
                tmp = vp.pos;
                sz = s->sizeA[j][k];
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
                if (1.5f * w->zmin < depth) {
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - w->zoffA)));
                }
            }
        }
    }
}

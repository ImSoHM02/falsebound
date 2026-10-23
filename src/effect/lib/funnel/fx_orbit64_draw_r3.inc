/* Retargeted from fx_orbit64_draw (same code at other offsets and constants). */
/*
 * Draws the 64 orbiting streams of a funnel (fx_orbit64_place): every stream is six textured strips between
 * its seven points (fx_strip_quad, one width kd0, 0.3 times that on odd frames), the texture scrolling along
 * the stream by a quarter per segment, in the stream colour with the stream's alpha.
 */
typedef struct FxOrbit64DrawWork_fxorbit64drawr3 {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x28];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x1C8];
    /* 0x208 */ f32 kd0;
    /* 0x20C */ u8 col[3];
} FxOrbit64DrawWork_fxorbit64drawr3;

typedef struct FxOrbit64Scratch_fxorbit64drawr3 {
    /* 0x000 */ u8 pad0[0x13E4];
    /* 0x13E4 */ Vec pts[24][11];
    /* 0x2044 */ u8 pad2044[0x420];
    /* 0x2464 */ u8 alpha[24];
} FxOrbit64Scratch_fxorbit64drawr3;

static void fx_orbit64_draw_r3(FxWaveHost230* host, FxOrbit64DrawWork_fxorbit64drawr3* w, FxOrbit64Scratch_fxorbit64drawr3* s)
{
    FxQuad1C q;
    GfxOT* ot;
    f32 zr[2];
    Vec pv[2];
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 wd;
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    wd = w->kd0;
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    if (w->frame % 2 != 0) {
        wd = 0.3f * w->kd0;
    }
    for (i = 0; i < 24; i++) {
        cr = w->col[0];
        cg = w->col[1];
        cb = w->col[2];
        ca = s->alpha[i];
        q.color.r = cr;
        q.color.g = cg;
        q.color.b = cb;
        q.color.a = ca;
        for (k = 0; k < 10; k++) {
            q.v[0].uv.u = 0.0f;
            u0 = (f32)(s16)(k * 0x20) / 128.0f;
            q.v[1].uv.u = 1.0f;
            q.v[2].uv.u = 1.0f;
            u1 = (f32)((s16)(k * 0x20) + 0x20) / 128.0f;
            q.v[0].uv.v = u0;
            q.v[1].uv.v = u0;
            q.v[2].uv.v = u1;
            q.v[3].uv.u = 0.0f;
            q.v[3].uv.v = u1;
            math_world_to_view(&s->pts[i][k], host->view, &dead.pos, &zr[0]);
            pv[0] = dead.pos;
            math_world_to_view(&s->pts[i][k + 1], host->view, &dead.pos, &zr[1]);
            pv[1] = dead.pos;
            fx_strip_quad(out, pv[0], pv[1], zr, wd, wd);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}

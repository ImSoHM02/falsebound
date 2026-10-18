/* Retargeted from fx_scr80_orbit_draw (same code at other offsets and constants). */
/*
 * The stream drawing of fx_orbit64b_draw for the scr80 family (fx_orbit64b_place_r2): 80 streams of 8 segments,
 * width at +0x24D8 (odd frames 0.3 times that), colour at +0x24DC, alpha at +0x4260 of the scratch; every strip is
 * sorted with key 0.
 */
typedef struct FxScr80OrbitDrawWork_fxscr80orbitdrawz020 {
    /* 0x000 */ u8 pad0[0x4C];
    /* 0x04C */ GameTexBuf* tex;
    /* 0x050 */ u8 pad50[0xF4];
    /* 0x144 */ s32 frame;
    /* 0x148 */ u8 pad148[0x273C];
    /* 0x2884 */ f32 k2458;
    /* 0x2888 */ u8 col[3];
} FxScr80OrbitDrawWork_fxscr80orbitdrawz020;

typedef struct FxOrbit64bScratch_fxorbit64bplacer2_fxscr80orbitdrawz020 {
    /* 0x000 */ u8 pad0[0x2D30];
    /* 0x2D30 */ Vec pts[32][9];
    /* 0x3AB0 */ u8 pad3AB0[0x480];
    /* 0x3F30 */ u8 alpha[32];
} FxOrbit64bScratch_fxorbit64bplacer2_fxscr80orbitdrawz020;

static void fx_scr80_orbit_draw_z020(FxWaveHost230* host, FxScr80OrbitDrawWork_fxscr80orbitdrawz020* w, FxOrbit64bScratch_fxorbit64bplacer2_fxscr80orbitdrawz020* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    f32 zr[2];
    Vec vp;
    Vec pc;
    FxProjSlot tmpx;
    Vec cur;
    Vec a;
    Vec b;
    Vec out[4];
    f32 wd;
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;
    s16 t;

    wd = w->k2458;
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
        wd = 0.3f * w->k2458;
    }
    for (i = 0; i < 32; i++) {
        q.color.r = w->col[0];
        q.color.g = w->col[1];
        q.color.b = w->col[2];
        q.color.a = s->alpha[i];
        t = 0;
        for (k = 0; k < 8; k++) {
            q.v[0].uv.u = 0.0f;
            q.v[1].uv.u = 1.0f;
            q.v[2].uv.u = 1.0f;
            q.v[3].uv.u = 0.0f;
            u0 = (f32)t * 0.0078125f;
            u1 = (f32)(t + 0x20) * 0.0078125f;
            q.v[0].uv.v = u0;
            q.v[1].uv.v = u0;
            q.v[2].uv.v = u1;
            q.v[3].uv.v = u1;
            math_world_to_view(&s->pts[i][k], host->view, &tmpx.pos, &zr[0]);
            pc = tmpx.pos;
            a = tmpx.pos;
            math_world_to_view(&s->pts[i][k + 1], host->view, &tmpx.pos, &zr[1]);
            cur = tmpx.pos;
            b = tmpx.pos;
            fx_strip_quad(out, a, b, zr, wd, wd);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, 0);
            t += 0x20;
        }
    }
}

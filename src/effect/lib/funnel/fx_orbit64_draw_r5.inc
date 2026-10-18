/* Retargeted from fx_orbit64_draw (same code at other offsets and constants). */
/*
 * Draws the 64 orbiting streams of a funnel (fx_orbit64_place): every stream is six textured strips between
 * its seven points (fx_strip_quad, one width kd0, 0.3 times that on odd frames), the texture scrolling along
 * the stream by a quarter per segment, in the stream colour with the stream's alpha.
 */
typedef struct FxOrbit64DrawWork_fxorbit64drawr2_fxorbit64drawr5 {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x28];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x5C];
    /* 0x09C */ Mtx view;
    /* 0x0CC */ u8 padCC[0xA7C];
    /* 0xB48 */ f32 kd0;
    /* 0xB4C */ u8 col[3];
} FxOrbit64DrawWork_fxorbit64drawr2_fxorbit64drawr5;

typedef struct FxOrbit64Scratch_fxorbit64drawr2_fxorbit64drawr5 {
    /* 0x000 */ u8 pad0[0x42C];
    /* 0x42C */ Vec pts[40][7];
    /* 0x114C */ u8 pad114C[0x460];
    /* 0x15AC */ u8 alpha[40];
} FxOrbit64Scratch_fxorbit64drawr2_fxorbit64drawr5;

static void fx_orbit64_draw_r5(FxWaveHost230* host, FxOrbit64DrawWork_fxorbit64drawr2_fxorbit64drawr5* w, FxOrbit64Scratch_fxorbit64drawr2_fxorbit64drawr5* s)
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

    wd = w->kd0;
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
        wd = 0.3f * w->kd0;
    }
    for (i = 0; i < 40; i++) {
        q.color.r = w->col[0];
        q.color.g = w->col[1];
        q.color.b = w->col[2];
        q.color.a = s->alpha[i];
        for (k = 0; k < 6; k++) {
            q.v[0].uv.u = 0.0f;
            q.v[1].uv.u = 1.0f;
            q.v[2].uv.u = 1.0f;
            q.v[3].uv.u = 0.0f;
            u0 = (f32)(k * 0x20) * 0.0078125f;
            u1 = (f32)(k * 0x20 + 0x20) * 0.0078125f;
            q.v[0].uv.v = u0;
            q.v[1].uv.v = u0;
            q.v[2].uv.v = u1;
            q.v[3].uv.v = u1;
            math_world_to_view(&s->pts[i][k], w->view, &tmpx.pos, &zr[0]);
            pc = tmpx.pos;
            a = tmpx.pos;
            math_world_to_view(&s->pts[i][k + 1], w->view, &tmpx.pos, &zr[1]);
            cur = tmpx.pos;
            b = tmpx.pos;
            fx_strip_quad(out, a, b, zr, wd, wd);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}

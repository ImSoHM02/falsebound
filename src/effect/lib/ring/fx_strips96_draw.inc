/*
 * Draws the 96 textured strips of the b004 family's spray while their progress is inside (0, 0x4000): every
 * strip runs between two stored view points (fx_strip_quad, one width k3F0), the colour is colour B (alpha 0) at
 * the first end and colour A with the strip's own alpha at the second. A strip nearer than 20 units is skipped.
 */
typedef struct FxStrips96Work {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0xE8 - 0xC];
    /* 0x0E8 */ s32 prog[96];
    /* 0x268 */ u8 pad268[0x3F0 - 0x268];
    /* 0x3F0 */ f32 wd;
    /* 0x3F4 */ u8 ca[3];
    /* 0x3F7 */ u8 cb[3];
} FxStrips96Work;

typedef struct FxStrips96Scratch {
    /* 0x0000 */ u8 pad0[0x119C];
    /* 0x119C */ Vec seg[96][2];
    /* 0x1A9C */ u8 pad1a9c[0x1C1C - 0x1A9C];
    /* 0x1C1C */ u8 alpha[96];
} FxStrips96Scratch;

static void fx_strips96_draw(FxWaveHost230* host, FxStrips96Work* w, FxStrips96Scratch* s)
{
    FxQuadT q;
    f32 zr[2];
    Vec pp[2];
    Vec out[4];
    FxPrim1 dead;
    s32 i;
    GfxOT* ot;
    u8 ar;
    u8 ag;
    u8 ab;
    u8 br;
    u8 bg;
    u8 bb;
    u8 al;

    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 96; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            ar = w->ca[0];
            ag = w->ca[1];
            ab = w->ca[2];
            br = w->cb[0];
            bg = w->cb[1];
            bb = w->cb[2];
            al = s->alpha[i];
            q.q.v[0].color.r = br;
            q.q.v[0].color.g = bg;
            q.q.v[0].color.b = bb;
            q.q.v[0].color.a = 0;
            q.q.v[1].color.r = br;
            q.q.v[1].color.g = bg;
            q.q.v[1].color.b = bb;
            q.q.v[1].color.a = 0;
            q.q.v[2].color.r = ar;
            q.q.v[2].color.g = ag;
            q.q.v[2].color.b = ab;
            q.q.v[2].color.a = al;
            q.q.v[3].color.r = ar;
            q.q.v[3].color.g = ag;
            q.q.v[3].color.b = ab;
            q.q.v[3].color.a = al;
            math_world_to_view(&s->seg[i][0], host->view, &dead.pos, &zr[0]);
            pp[0] = dead.pos;
            math_world_to_view(&s->seg[i][1], host->view, &dead.pos, &zr[1]);
            pp[1] = dead.pos;
            fx_strip_quad(out, pp[0], pp[1], zr, w->wd, w->wd);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            if (20.0f < zr[0]) {
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * (zr[0] - 1.0f)));
            }
        }
    }
}

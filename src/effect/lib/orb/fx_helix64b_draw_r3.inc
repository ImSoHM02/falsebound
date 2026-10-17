/* Retargeted from fx_helix64b_draw (same code at other offsets and constants). */
/*
 * Draws the helix of fx_helix64b_place while it is live: the helix origin is moved to view space and every
 * one of the 64 points becomes a textured strip from the origin to the point (fx_strip_quad, widths ka / kb of
 * the scratch), the colour running from colour A (with the helix alpha) at the origin to colour B (alpha 0) at
 * the point.
 */
typedef struct FxHelix64bDrawWork_fxhelix64bdrawr3 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x9D4];
    /* 0x9DC */ u8 ca[3];
    /* 0x9DF */ u8 cb[3];
} FxHelix64bDrawWork_fxhelix64bdrawr3;

typedef struct FxHelix64bScratch_fxhelix64bdrawr3 {
    /* 0x000 */ u8 pad0[0x79D0];
    /* 0x79D0 */ Vec org;
    /* 0x79DC */ Vec pts[64];
    /* 0x7CDC */ s32 live;
    /* 0x7CE0 */ u8 alpha;
    /* 0x7CE1 */ u8 pad7CE1[0x3];
    /* 0x7CE4 */ f32 ka;
    /* 0x7CE8 */ f32 kb;
} FxHelix64bScratch_fxhelix64bdrawr3;

static void fx_helix64b_draw_r3(FxWaveHost230* host, FxHelix64bDrawWork_fxhelix64bdrawr3* w, FxHelix64bScratch_fxhelix64bdrawr3* s)
{
    FxQuadT q;
    GfxPrim dead;
    f32 zr[2];
    Vec vp;
    Vec pc;
    Vec tmp;
    Vec cur;
    Vec a;
    Vec b;
    Vec out[4];
    f32 wa;
    f32 wb;
    s32 k;
    GfxOT* ot;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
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
    if (s->live != 0) {
        wa = s->ka;
        wb = s->kb;
        math_world_to_view(&s->org, host->view, &tmp, &zr[0]);
        vp = tmp;
        pc = vp;
        for (k = 0; k < 64; k++) {
            cr = w->ca[0];
            cg = w->ca[1];
            cb = w->ca[2];
            ca = s->alpha;
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = ca;
            cr = w->ca[0];
            cg = w->ca[1];
            cb = w->ca[2];
            ca = s->alpha;
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = ca;
            cr = w->cb[0];
            cg = w->cb[1];
            cb = w->cb[2];
            ca = 0;
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = ca;
            cr = w->cb[0];
            cg = w->cb[1];
            cb = w->cb[2];
            ca = 0;
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = ca;
            math_world_to_view(&s->pts[k], host->view, &tmp, &zr[1]);
            cur = tmp;
            b = tmp;
            a = vp;
            fx_strip_quad(out, a, b, zr, wa, wb);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}

/* Retargeted from fx_orbs_draw_a (same code at other offsets and constants). */
/*
 * Draws the 128 orbs of the large orb ring (FxOrbWorkA / FxOrbScratchA, placed
 * by fx_orbs_place_a) as rotated squares with the whole texture: like
 * fx_orbs_draw, but the texture rectangle is fixed (0..1), the colour comes
 * from the work area, the per-orb alpha from the scratch, and an orb is drawn
 * only while its progress is strictly between 0 and 0x4000.
 */
typedef struct FxOrbWorkA_fxorbsdrawar4 {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padC[0x34];
    /* 0x040 */ s32 frame;
    /* 0x044 */ u8 pad44[0x2574];
    /* 0x25B8 */ s32 prog[256];
    /* 0x29B8 */ u8 pad29B8[0x20C];
    /* 0x2BC4 */ s32 spin;
    /* 0x2BC8 */ u8 pad2BC8[0x10];
    /* 0x2BD8 */ u8 color[3];
} FxOrbWorkA_fxorbsdrawar4;

typedef struct FxOrbScratchA_fxorbsdrawar4 {
    /* 0x000 */ u8 pad0[0x1C80];
    /* 0x1C80 */ Vec pos[256];
    /* 0x2880 */ f32 scale[256];
    /* 0x2C80 */ u8 pad2C80[0x400];
    /* 0x3080 */ u8 alpha[256];
} FxOrbScratchA_fxorbsdrawar4;

static void fx_orbs_draw_a_r4(FxOrbView* view3d, FxOrbWorkA_fxorbsdrawar4* w, FxOrbScratchA_fxorbsdrawar4* sc)
{
    FxQuad1C q;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec vp2;
    f32 depth;
    s32 t;
    GfxOT* ot;
    s32 i;
    s32 base;
    s32 a;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    f32 su;
    f32 sz;
    f32 sv;

    ot = fn_800A1998();
    base = w->spin * w->frame;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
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
    p2.flags = 0;
    p2.tag = 0x28;
    p2.count_m1 = 0;
    p2.tex_layers = 0;
    p2.vtx_prog = 0x9B;
    p2.next = NULL;
    prim_set_mtx(&p2, 1);
    for (i = 0; i < 256; i++) {
        t = w->prog[i];
        if (t > 0 && t < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->color[0];
            cg = w->color[1];
            cb = w->color[2];
            ca = sc->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&sc->pos[i], view3d->view, &vpx.pos, &depth);
            vp2 = vpx.pos;
            sz = sc->scale[i];
            su = sz * fn_800A99F4(a - 0x2000);
            sv = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = vp2;
            q.v[1].pos = vp2;
            q.v[2].pos = vp2;
            q.v[3].pos = vp2;
            q.v[0].pos.x = q.v[0].pos.x + su;
            q.v[0].pos.y = q.v[0].pos.y + sv;
            q.v[1].pos.x = q.v[1].pos.x - sv;
            q.v[1].pos.y = q.v[1].pos.y + su;
            q.v[2].pos.x = q.v[2].pos.x - su;
            q.v[2].pos.y = q.v[2].pos.y - sv;
            q.v[3].pos.x = q.v[3].pos.x + sv;
            q.v[3].pos.y = q.v[3].pos.y - su;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}

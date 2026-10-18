/*
 * Draws the three rings of fx_rings3_place (z030 family): for every point whose progress is inside (0, 0x4000) each
 * ring draws one textured square at the point's view-space position, turned by an angle that depends on the point's
 * number (rings 0 and 1 add their own spin), of the ring's own colour and alpha; the third ring skips points with
 * alpha 0 and scales its colour by the alpha over the ring's maximum, like the second layer of fx_orbs3_draw.
 */
typedef struct FxRings3DrawCfg {
    /* 0x00 */ f32 amp;
    /* 0x04 */ f32 base;
    /* 0x08 */ f32 spin;
    /* 0x0C */ f32 amp2;
    /* 0x10 */ f32 base2;
    /* 0x14 */ u8 col[4];
    /* 0x18 */ u8 pad18[4];
} FxRings3DrawCfg;

typedef struct FxRings3DrawWork {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ GameTexBuf* tex0;
    /* 0x00C */ GameTexBuf* tex1;
    /* 0x010 */ u8 pad10[0x154 - 0x10];
    /* 0x154 */ s32 prog[16];
    /* 0x194 */ u8 pad194[0x1D8 - 0x194];
    /* 0x1D8 */ FxRings3DrawCfg cfg[3];
} FxRings3DrawWork;

typedef struct FxRings3DrawOut {
    /* 0x000 */ Vec pos[16];
    /* 0x0C0 */ f32 scale[16];
    /* 0x100 */ u8 alpha[16];
} FxRings3DrawOut;

typedef struct FxRings3DrawScratch {
    /* 0x000 */ u8 pad0[0x128];
    /* 0x128 */ FxRings3DrawOut out[3];
} FxRings3DrawScratch;

static void fx_rings3_draw(FxOrbView* view3d, FxRings3DrawWork* w, FxRings3DrawScratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    FxQuad1C q2;
    FxQuad1C q3;
    FxProjSlot vpx;
    GfxPrim p2;
    Vec va;
    Vec vb;
    Vec vc;
    f32 depth;
    s32 i;
    s32 j = 7;
    s32 a;
    s32 acc;
    s32 ang;
    u8 al;
    u8 cr;
    u8 cg;
    u8 cb;
    f32 sz;
    f32 su;
    f32 sv;

    ot = fn_800A1998();
    p2.flags = 0;
    p2.tag = 0x28;
    p2.count_m1 = 0;
    p2.tex_layers = 0;
    p2.vtx_prog = 0x9B;
    p2.next = NULL;
    prim_set_mtx(&p2, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.tag = 0x70;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    q3.hdr.flags = 0x806;
    q3.hdr.tag = 0x70;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = 0x9D9D9D9DBull;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex0, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex1, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q3.hdr, w->tex0, 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    acc = 0x41680;
    for (i = 0; i < 16; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = acc + j % 5 * 0x1383;
            cr = w->cfg[0].col[0];
            cg = w->cfg[0].col[1];
            cb = w->cfg[0].col[2];
            al = s->out[0].alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = al;
            math_world_to_view(&s->out[0].pos[i], view3d->view, &vpx.pos, &depth);
            va = vpx.pos;
            ang = (s32)((f32)a + w->cfg[0].spin);
            sz = s->out[0].scale[i];
            su = sz * fn_800A99F4(ang - 0x2000);
            sv = sz * fn_800A99F4(ang + 0x2000);
            q.v[0].pos = va;
            q.v[1].pos = va;
            q.v[2].pos = va;
            q.v[3].pos = va;
            q.v[0].pos.x = q.v[0].pos.x + su;
            q.v[0].pos.y = q.v[0].pos.y + sv;
            q.v[1].pos.x = q.v[1].pos.x - sv;
            q.v[1].pos.y = q.v[1].pos.y + su;
            q.v[2].pos.x = q.v[2].pos.x - su;
            q.v[2].pos.y = q.v[2].pos.y - sv;
            q.v[3].pos.x = q.v[3].pos.x + sv;
            q.v[3].pos.y = q.v[3].pos.y - su;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));

            cr = w->cfg[1].col[0];
            cg = w->cfg[1].col[1];
            cb = w->cfg[1].col[2];
            al = s->out[1].alpha[i];
            q2.color.r = cr;
            q2.color.g = cg;
            q2.color.b = cb;
            q2.color.a = al;
            math_world_to_view(&s->out[1].pos[i], view3d->view, &vpx.pos, &depth);
            vb = vpx.pos;
            ang = (s32)((f32)a + w->cfg[1].spin);
            sz = s->out[1].scale[i];
            su = sz * fn_800A99F4(ang - 0x2000);
            sv = sz * fn_800A99F4(ang + 0x2000);
            q2.v[0].pos = vb;
            q2.v[1].pos = vb;
            q2.v[2].pos = vb;
            q2.v[3].pos = vb;
            q2.v[0].pos.x = q2.v[0].pos.x + su;
            q2.v[0].pos.y = q2.v[0].pos.y + sv;
            q2.v[1].pos.x = q2.v[1].pos.x - sv;
            q2.v[1].pos.y = q2.v[1].pos.y + su;
            q2.v[2].pos.x = q2.v[2].pos.x - su;
            q2.v[2].pos.y = q2.v[2].pos.y - sv;
            q2.v[3].pos.x = q2.v[3].pos.x + sv;
            q2.v[3].pos.y = q2.v[3].pos.y - su;
            gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));

            al = s->out[2].alpha[i];
            if (al != 0) {
                cr = FX_DIV(w->cfg[2].col[0] * al, w->cfg[2].col[3]);
                cg = FX_DIV(w->cfg[2].col[1] * al, w->cfg[2].col[3]);
                cb = FX_DIV(w->cfg[2].col[2] * al, w->cfg[2].col[3]);
                q3.color.a = al;
                q3.color.r = cr;
                q3.color.g = cg;
                q3.color.b = cb;
                math_world_to_view(&s->out[2].pos[i], view3d->view, &vpx.pos, &depth);
                vc = vpx.pos;
                sz = s->out[2].scale[i];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q3.v[0].pos = vc;
                q3.v[1].pos = vc;
                q3.v[2].pos = vc;
                q3.v[3].pos = vc;
                q3.v[0].pos.x = q3.v[0].pos.x + su;
                q3.v[0].pos.y = q3.v[0].pos.y + sv;
                q3.v[1].pos.x = q3.v[1].pos.x - sv;
                q3.v[1].pos.y = q3.v[1].pos.y + su;
                q3.v[2].pos.x = q3.v[2].pos.x - su;
                q3.v[2].pos.y = q3.v[2].pos.y - sv;
                q3.v[3].pos.x = q3.v[3].pos.x + sv;
                q3.v[3].pos.y = q3.v[3].pos.y - su;
                gfx_submit(&q3.hdr, ot, (u32)(4.0f * depth));
            }
        }
        acc += 0x9580;
        j++;
    }
}

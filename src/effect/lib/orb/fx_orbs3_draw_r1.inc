/* Retargeted from fx_orbs3_draw (same code at other offsets and constants). */
/*
 * Draws the 128 orbs of the two-layer orb effect (FxOrbs3Work / FxOrbs3Scratch) while their progress is inside
 * (0, 0x4000). Every live orb is moved to view space; the first layer (alpha1) is a square of the orb's size in
 * the work colour, drawn with one of two prims (even and odd orbs), the second layer (alpha2, odd orbs only) is a
 * square of 1.5 times the size in the second colour scaled by its alpha. Each square is turned by an angle that
 * depends on the orb number and the frame, and sorted by depth minus the size. `view3d` supplies the view
 * matrix (+0x230).
 */
typedef struct FxOrbs3Work_fxorbs3drawr1 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex0;
    /* 0x008 */ GameTexBuf* tex1;
    /* 0x00C */ u8 padC[0x10];
    /* 0x01C */ s32 step;
    /* 0x020 */ u8 pad20[0x1E04];
    /* 0x1E24 */ s32 prog[128];
    /* 0x2024 */ u8 pad2024[0x10C];
    /* 0x2130 */ s32 spin;
    /* 0x2134 */ u8 pad2134[0x10];
    /* 0x2144 */ u8 col1[3];
    /* 0x2147 */ u8 pad2147;
    /* 0x2148 */ u8 col2[3];
    /* 0x214B */ u8 col2_max;
} FxOrbs3Work_fxorbs3drawr1;

typedef struct FxOrbs3Scratch_fxorbs3drawr1 {
    /* 0x000 */ u8 pad0[0x2560];
    /* 0x2560 */ Vec pos[128];
    /* 0x2B60 */ f32 size[128];
    /* 0x2D60 */ u8 alpha1[128];
    /* 0x2DE0 */ u8 alpha2[128];
} FxOrbs3Scratch_fxorbs3drawr1;

static void fx_orbs3_draw_r1(FxOrbView* view3d, FxOrbs3Work_fxorbs3drawr1* w, FxOrbs3Scratch_fxorbs3drawr1* s)
{
    GfxOT* ot;
    FxQuad1C q;
    FxQuad1C q2;
    FxQuad1C q3;
    FxPrim1 p2;
    Vec va;
    Vec vb;
    Vec vc;
    f32 depth;
    s32 i;
    s32 base;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;

    ot = fn_800A1998();
    base = w->spin * w->step;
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
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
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
    prim_set_tex_keep_mode(&q3.hdr, w->tex1, 0);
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
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = i * 0x1850 + (i % 3) * 0x850 + base;
            math_world_to_view(&s->pos[i], view3d->view, &p2.pos, &depth);
            if (s->alpha1[i] != 0) {
                cr = w->col1[0];
                cg = w->col1[1];
                cb = w->col1[2];
                if (i % 2 != 0) {
                    q.color.r = cr;
                    q.color.g = cg;
                    q.color.b = cb;
                    q.color.a = s->alpha1[i];
                    va = p2.pos;
                    sz = s->size[i];
                    su = sz * fn_800A99F4(a - 0x2000);
                    sv = sz * fn_800A99F4(a + 0x2000);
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
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
                } else {
                    q2.color.r = cr;
                    q2.color.g = cg;
                    q2.color.b = cb;
                    q2.color.a = s->alpha1[i];
                    vb = p2.pos;
                    sz = s->size[i];
                    su = sz * fn_800A99F4(a - 0x2000);
                    sv = sz * fn_800A99F4(a + 0x2000);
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
                    gfx_submit(&q2.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
                }
            }
            if (s->alpha2[i] != 0) {
                if (i % 2 != 0) {
                    cr = FX_DIV(w->col2[0] * s->alpha2[i], w->col2_max);
                    cg = FX_DIV(w->col2[1] * s->alpha2[i], w->col2_max);
                    cb = FX_DIV(w->col2[2] * s->alpha2[i], w->col2_max);
                    q3.color.r = cr;
                    q3.color.g = cg;
                    q3.color.b = cb;
                    q3.color.a = s->alpha2[i];
                    vc = p2.pos;
                    sz = 1.5f * s->size[i];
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
                    gfx_submit(&q3.hdr, ot, (u32)(4.0f * (depth - s->size[i])));
                }
            }
        }
    }
}

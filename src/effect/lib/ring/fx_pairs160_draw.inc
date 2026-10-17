/*
 * Draws the 160 spark pairs of fx_pairs160_place: spark i is drawn while its progress is inside (0, 0x4000), its
 * first point as a rotated textured square of its glow size (texture +0x8, colour 1, blend mode from +0x6C), and
 * on odd sparks the second point as a square 1.5 times as big (texture +0x10, colour 2, blend mode 1); the angle is
 * 0x48F0 per spark plus 0x850 per spark modulo 3. The original adds an angle base that nothing sets (an
 * uninitialised register, r21): 0 on the PC.
 */
typedef struct FxPairs160DrawWork {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex1;
    /* 0x00C */ u8 padc[0x10 - 0xC];
    /* 0x010 */ GameTexBuf* tex2;
    /* 0x014 */ u8 pad14[0x6C - 0x14];
    /* 0x06C */ s32 blend;
    /* 0x070 */ u8 pad70[0x284 - 0x70];
    /* 0x284 */ s32 prog[160];
    /* 0x504 */ u8 pad504[0x524 - 0x504];
    /* 0x524 */ u8 c1[4];
    /* 0x528 */ u8 c2[4];
} FxPairs160DrawWork;

static void fx_pairs160_draw(FxOrbView* view3d, FxPairs160DrawWork* w, FxPairs160Scratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec vp;
    Vec vp2;
    f32 depth;
    s32 i;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;

    ot = fn_800A1998();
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
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    if (w->blend == 0) {
        prim_set_tex_keep_mode(&q.hdr, w->tex1, 0);
        q.v[0].uv.u = 0.0f;
        q.v[0].uv.v = 0.0f;
        q.v[1].uv.u = 1.0f;
        q.v[1].uv.v = 0.0f;
        q.v[2].uv.u = 1.0f;
        q.v[2].uv.v = 1.0f;
        q.v[3].uv.u = 0.0f;
        q.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&q.hdr, 0);
    } else {
        prim_set_tex_keep_mode(&q.hdr, w->tex1, 0);
        q.v[0].uv.u = 0.0f;
        q.v[0].uv.v = 0.0f;
        q.v[1].uv.u = 1.0f;
        q.v[1].uv.v = 0.0f;
        q.v[2].uv.u = 1.0f;
        q.v[2].uv.v = 1.0f;
        q.v[3].uv.u = 0.0f;
        q.v[3].uv.v = 1.0f;
        prim_set_blend_mode(&q.hdr, 1);
    }
    prim_set_tex_keep_mode(&q2.hdr, w->tex2, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 160; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            s32 base; /* never set (see above) */
#ifdef TARGET_PC
            base = 0;
#endif
            cr = w->c1[0];
            cg = w->c1[1];
            cb = w->c1[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            a = (i % 3) * 0x850 + (i * 0x48F0 + base);
            math_world_to_view(&s->pts1[i], view3d->view, &dead.pos, &depth);
            vp = dead.pos;
            sz = s->size[i];
            su = sz * fn_800A99F4(a - 0x2000);
            sv = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = vp;
            q.v[1].pos = vp;
            q.v[2].pos = vp;
            q.v[3].pos = vp;
            q.v[0].pos.x += su;
            q.v[0].pos.y += sv;
            q.v[1].pos.x -= sv;
            q.v[1].pos.y += su;
            q.v[2].pos.x -= su;
            q.v[2].pos.y -= sv;
            q.v[3].pos.x += sv;
            q.v[3].pos.y -= su;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            if (i % 2 != 0) {
                cr = w->c2[0];
                cg = w->c2[1];
                cb = w->c2[2];
                ca = s->alpha[i];
                q2.color.r = cr;
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                math_world_to_view(&s->pts2[i], view3d->view, &dead.pos, &depth);
                vp2 = dead.pos;
                sz = 1.5f * s->size[i];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q2.v[0].pos = vp2;
                q2.v[1].pos = vp2;
                q2.v[2].pos = vp2;
                q2.v[3].pos = vp2;
                q2.v[0].pos.x += su;
                q2.v[0].pos.y += sv;
                q2.v[1].pos.x -= sv;
                q2.v[1].pos.y += su;
                q2.v[2].pos.x -= su;
                q2.v[2].pos.y -= sv;
                q2.v[3].pos.x += sv;
                q2.v[3].pos.y -= su;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}

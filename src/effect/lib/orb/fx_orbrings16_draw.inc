/*
 * Draws the 16 x 16 orbs of the b078 family (fx_orbrings16_place): fx_orbs100_draw for sixteen rings of sixteen,
 * with the blend mode chosen by the work's +0x6C (0: prim_set_blend_mode mode 0, else 1). Every orb is a rotated textured
 * square at its stored size, turned by 0x1850 per orb number (3 numbers per ring) plus 0x850 per orb modulo 3.
 * The original adds an angle base that nothing sets (an uninitialised register, r14): 0 on the PC.
 */
typedef struct FxOrbRings16DWork {
    /* 0x000 */ u8 pad0[0x8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0x6C - 0xC];
    /* 0x06C */ s32 blend;
    /* 0x070 */ u8 pad70[0x17C - 0x70];
    /* 0x17C */ s32 prog[16];
    /* 0x1BC */ u8 pad1bc[0x1DC - 0x1BC];
    /* 0x1DC */ u8 col[3];
} FxOrbRings16DWork;

typedef struct FxOrbRings16DScratch {
    /* 0x0000 */ u8 pad0[0x34F8];
    /* 0x34F8 */ Vec pos[16][16];
    /* 0x40F8 */ u8 pad40f8[0x4CF8 - 0x40F8];
    /* 0x4CF8 */ f32 size[16][16];
    /* 0x50F8 */ u8 pad50f8[0x54F8 - 0x50F8];
    /* 0x54F8 */ u8 alpha[16];
} FxOrbRings16DScratch;

static void fx_orbrings16_draw(FxOrbView* view3d, FxOrbRings16DWork* w, FxOrbRings16DScratch* s)
{
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec vp2;
    f32 depth;
    s32 idx;
    s32 row;
    GfxOT* ot;
    s32 i;
    s32 j;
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
    if (w->blend == 0) {
        prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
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
    }
    prim_set_flag_bits(&q.hdr, 0x40000);
    row = 0;
    for (i = 0; i < 16; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            idx = row;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            for (j = 0; j < 16; j++) {
                s32 base; /* never set (see above) */
#ifdef TARGET_PC
                base = 0;
#endif
                a = idx++ * 0x1850 + base;
                a = (j % 3) * 0x850 + a;
                math_world_to_view(&s->pos[i][j], view3d->view, &dead.pos, &depth);
                vp2 = dead.pos;
                sz = s->size[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp2;
                q.v[1].pos = vp2;
                q.v[2].pos = vp2;
                q.v[3].pos = vp2;
                q.v[0].pos.x += su;
                q.v[0].pos.y += sv;
                q.v[1].pos.x -= sv;
                q.v[1].pos.y += su;
                q.v[2].pos.x -= su;
                q.v[2].pos.y -= sv;
                q.v[3].pos.x += sv;
                q.v[3].pos.y -= su;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
        row += 3;
    }
}

/* Retargeted from fx_orbs100_draw (same code at other offsets and constants). */
/*
 * Draws the 10 x 10 orbs of the b164 family as rotated textured squares: row i is drawn while its progress
 * counter is inside (0, 0x4000), with the row's alpha and the work colour; every orb is moved to view space and
 * drawn at its stored size, turned by an angle of 0x1850 per orb number (continuing from row to row, 3 per row
 * offset 0x850 per number modulo 3), sorted by depth. The original adds an angle base that nothing sets (the
 * register r14 of the caller): it is 0 on the PC. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxOrbs100Work_fxorbs100drawr2 {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x1FC];
    /* 0x210 */ s32 prog[10];
    /* 0x238 */ u8 pad238[0x20];
    /* 0x258 */ u8 col[3];
} FxOrbs100Work_fxorbs100drawr2;

typedef struct FxOrbs100Scratch_fxorbs100drawr2 {
    /* 0x000 */ u8 pad0[0x35C0];
    /* 0x35C0 */ Vec pos[10][8];
    /* 0x3980 */ f32 size[10][8];
    /* 0x3AC0 */ u8 alpha[10];
} FxOrbs100Scratch_fxorbs100drawr2;

static void fx_orbs100_draw_r2(FxOrbView* view3d, FxOrbs100Work_fxorbs100drawr2* w, FxOrbs100Scratch_fxorbs100drawr2* s)
{
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    GfxOT* ot;
    FxQuad1C q;
    FxPrim1 p2;
    Vec vp2;
    f32 depth;
    s32 i;
    s32 j;
    s32 a;
    s32 base;
    f32 sz;
    f32 su;
    f32 sv;

#ifdef TARGET_PC
    base = 0;
#endif
    ot = fn_800A1998();
    p2.hdr.flags = 0;
    p2.hdr.count_m1 = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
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
    for (i = 0; i < 10; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            for (j = 0; j < 8; j++) {
                a = (j % 3) * 0x850 + (i * 3 + j) * 0x1850 + base;
                math_world_to_view(&s->pos[i][j], view3d->view, &p2.pos, &depth);
                vp2 = p2.pos;
                sz = s->size[i][j];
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
}

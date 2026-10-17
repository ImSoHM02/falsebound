/* Retargeted from fx_orbs256_draw (same code at other offsets and constants). */
/*
 * Draws the 256 orbs of the b091 family as rotated textured squares while their progress is inside
 * (0, 0x4000): the same drawing as fx_orbs_draw (one texture rectangle for all, size and alpha from the scratch,
 * angle from the orb number and the frame, sorted by depth), with the liveness taken from the work area's
 * progress counters. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxOrbs256Work_fxorbs256drawn1 {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ GameTexBuf* tex;
    /* 0x014 */ u8 pad14[0x28];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0xCC4];
    /* 0xD04 */ s32 prog[256];
    /* 0x1104 */ u8 pad1104[0x210];
    /* 0x1314 */ s32 spin;
    /* 0x1318 */ u8 pad1318[0x10];
    /* 0x1328 */ u8 color[3];
    /* 0x132B */ u8 pad132B;
    /* 0x132C */ f32 tex_w;
    /* 0x1330 */ f32 tex_h;
    /* 0x1334 */ s16 tx;
    /* 0x1336 */ s16 ty;
    /* 0x1338 */ s16 tw;
    /* 0x133A */ s16 th;
} FxOrbs256Work_fxorbs256drawn1;

typedef struct FxOrbs256Scratch_fxorbs256drawn1 {
    /* 0x000 */ u8 pad0[0x2E4];
    /* 0x2E4 */ Vec pos[256];
    /* 0xEE4 */ f32 scale[256];
    /* 0x12E4 */ u8 alpha[256];
} FxOrbs256Scratch_fxorbs256drawn1;

static void fx_orbs256_draw_n1(FxOrbView* view3d, FxOrbs256Work_fxorbs256drawn1* w, FxOrbs256Scratch_fxorbs256drawn1* sc)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec vp2;
    f32 depth;
    s32 i;
    s32 base;
    s32 a;
    f32 su;
    f32 sv;
    f32 sz;
    f32 v1, u1, v0, u0;

    ot = fn_800A1998();
    base = w->spin * w->frame;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    v1 = (f32)(w->ty + w->th) / w->tex_h;
    u0 = (f32)w->tx / w->tex_w;
    u1 = (f32)(w->tx + w->tw) / w->tex_w;
    v0 = (f32)w->ty / w->tex_h;
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = u0;
    q.v[0].uv.v = v0;
    q.v[1].uv.u = u1;
    q.v[1].uv.v = v0;
    q.v[2].uv.u = u1;
    q.v[2].uv.v = v1;
    q.v[3].uv.u = u0;
    q.v[3].uv.v = v1;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 256; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            a = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->color[0];
            cg = w->color[1];
            cb = w->color[2];
            ca = sc->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&sc->pos[i], view3d->view, &dead.pos, &depth);
            vp2 = dead.pos;
            sz = sc->scale[i];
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - sc->scale[i])));
        }
    }
}

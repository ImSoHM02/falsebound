/* Retargeted from fx_sparks128_draw (same code at other offsets and constants). */
/*
 * Draws the 128 glow sprites of a spark swarm while their progress is inside (0, 0x4000): every spark is a square of
 * its stored glow size turned by an angle that depends on its number (modulo 3), its index and the spin * frame
 * base, in the work colour with the spark's alpha, and sorted by its depth minus the glow size.
 */
typedef struct FxSparks128Work_fxsparks128drawr1 {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0xC];
    /* 0x014 */ s32 frame;
    /* 0x018 */ u8 pad18[0x690];
    /* 0x6A8 */ s32 prog[128];
    /* 0x8A8 */ u8 pad8A8[0x10C];
    /* 0x9B4 */ s32 spin;
    /* 0x9B8 */ u8 pad9B8[0x10];
    /* 0x9C8 */ u8 col[3];
} FxSparks128Work_fxsparks128drawr1;

typedef struct FxSparks128Scratch_fxsparks128drawr1 {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ Vec pts[128];
    /* 0x618 */ f32 size[128];
    /* 0x818 */ u8 pad818[0x200];
    /* 0xA18 */ u8 alpha[128];
} FxSparks128Scratch_fxsparks128drawr1;

static void fx_sparks128_draw_r1(FxWaveHost230* host, FxSparks128Work_fxsparks128drawr1* w, FxSparks128Scratch_fxsparks128drawr1* s)
{
    GfxOT* ot;
    FxQuad1C q;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec c;
    f32 zr;
    s32 i;
    s32 base;
    s32 t;
    f32 sn;
    f32 cs;
    f32 sz;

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
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 128; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            t = (i * 0x1850 + (i % 3) * 0x850) + base;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &dead.pos, &zr);
            sz = s->size[i];
            c = dead.pos;
            sn = sz * fn_800A99F4(t - 0x2000);
            cs = sz * fn_800A99F4(t + 0x2000);
            q.v[0].pos = c;
            q.v[1].pos = c;
            q.v[2].pos = c;
            q.v[3].pos = c;
            q.v[0].pos.x += sn;
            q.v[0].pos.y += cs;
            q.v[1].pos.x -= cs;
            q.v[1].pos.y += sn;
            q.v[2].pos.x -= sn;
            q.v[2].pos.y -= cs;
            q.v[3].pos.x += cs;
            q.v[3].pos.y -= sn;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * (zr - s->size[i])));
        }
    }
}

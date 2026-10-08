/* Retargeted from fx_sprites64_draw (same code at other offsets and constants). */
/*
 * Draws the 64 glow sprites of fx_motes64_place while their progress is inside (0, 0x4000): the point is moved
 * to view space and the quad is a square of the stored glow size turned by an angle that depends on the mote
 * number and the mote's running seed (0x6580 per mote, 0x6983 per number modulo 5). The second textured prim
 * (texture at +8) is set up but never drawn.
 */
typedef struct FxWaveHost230_fxsprites64drawr1 {
    /* 0x000 */ u8 pad0[0x230];
    /* 0x230 */ Mtx view;
} FxWaveHost230_fxsprites64drawr1;

typedef struct FxSprites64Work_fxsprites64drawr1 {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[0x4];
    /* 0x008 */ GameTexBuf* tex1;
    /* 0x00C */ u8 padC[0x1258];
    /* 0x1264 */ s32 prog[192];
    /* 0x1564 */ u8 pad1564[0x1C];
    /* 0x1580 */ u8 col[3];
} FxSprites64Work_fxsprites64drawr1;

typedef struct FxSprites64Scratch_fxsprites64drawr1 {
    /* 0x000 */ Vec pts[192];
    /* 0x900 */ f32 size[192];
    /* 0xC00 */ u8 alpha[192];
} FxSprites64Scratch_fxsprites64drawr1;

static void fx_sprites64_draw_r1(FxWaveHost230_fxsprites64drawr1* host, FxSprites64Work_fxsprites64drawr1* w, FxSprites64Scratch_fxsprites64drawr1* s)
{
    FxQuad1C q;
    FxQuad1C q2;
    Vec tmp;
    GfxPrim dead;
    Vec c;
    f32 zr;
    GfxOT* ot;
    f32 sz;
    f32 sn;
    f32 cs;
    s32 i;
    s32 seed;
    s32 t;

    ot = fn_800A1998();
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    fn_8009FAD4(&q.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    fn_8009FAD4(&q2.hdr, 1);
    fn_8009F914(&q.hdr, w->tex0, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q.hdr, 1);
    fn_8009F914(&q2.hdr, w->tex1, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    fn_8009FA6C(&q2.hdr, 0);
    fn_8009FB34(&q.hdr, 0x40000);
    fn_8009FB34(&q2.hdr, 0x40000);
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    fn_8009FAD4(&dead, 1);
    seed = 0;
    for (i = 0; i < 192; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            q.color.r = w->col[0];
            q.color.g = w->col[1];
            q.color.b = w->col[2];
            q.color.a = s->alpha[i];
            t = seed + (i % 5) * 0x6983;
            fn_800A2768(&s->pts[i], host->view, &tmp, &zr);
            c = tmp;
            sz = s->size[i];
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
            fn_800A0BE4(&q.hdr, ot, (u32)(4.0f * zr));
        }
        seed += 0x6580;
    }
}

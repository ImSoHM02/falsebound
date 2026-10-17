/* Retargeted from fx_sprites64_draw (same code at other offsets and constants). */
/*
 * Draws the 64 glow sprites of fx_motes64_place while their progress is inside (0, 0x4000): the point is moved
 * to view space and the quad is a square of the stored glow size turned by an angle that depends on the mote
 * number and the mote's running seed (0x6580 per mote, 0x6983 per number modulo 5). The second textured prim
 * (texture at +8) is set up but never drawn.
 */
typedef struct FxSprites64Work_fxsprites64drawr2 {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ u8 pad4[0x4];
    /* 0x008 */ GameTexBuf* tex1;
    /* 0x00C */ u8 padC[0x12A4];
    /* 0x12B0 */ s32 prog[192];
    /* 0x15B0 */ u8 pad15B0[0x1C];
    /* 0x15CC */ u8 col[3];
} FxSprites64Work_fxsprites64drawr2;

typedef struct FxSprites64Scratch_fxsprites64drawr2 {
    /* 0x000 */ Vec pts[192];
    /* 0x900 */ f32 size[192];
    /* 0xC00 */ u8 alpha[192];
} FxSprites64Scratch_fxsprites64drawr2;

static void fx_sprites64_draw_r2(FxWaveHost230* host, FxSprites64Work_fxsprites64drawr2* w, FxSprites64Scratch_fxsprites64drawr2* s)
{
    FxQuad1C q;
    f32 sn;
    FxQuad1C q2;
    FxProjSlot tmpx;
    GfxPrim dead;
    s32 i;
    Vec c;
    f32 zr;
    GfxOT* ot;
    f32 sz;
    f32 cs;
    s32 t;
    s32 seed;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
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
    prim_set_blend_mode(&q2.hdr, 0);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    for (i = 0; i < 192; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            seed = i * 0x6580;
            t = seed + (i % 5) * 0x6983;
            cr = w->col[0];
            cg = w->col[1];
            cb = w->col[2];
            ca = s->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pts[i], host->view, &tmpx.pos, &zr);
            c = tmpx.pos;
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
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr));
        }
    }
}

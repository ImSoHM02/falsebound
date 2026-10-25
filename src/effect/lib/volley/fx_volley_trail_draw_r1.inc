/* Retargeted from fx_volley_trail_draw (same code at other offsets and constants). */
/*
 * Draws the trail sprites of the volley family (placed by fx_volley_trail_place) as turned squares of tex[1], each
 * projected with its shot's aim matrix; a shot's sprites share a base angle (i * 0x1850 + (i % 3) * 0x850) that turns
 * by spin_t per frame. A sprite is drawn only while its progress is strictly between 0 and 0x4000, sorted by depth
 * minus its size. The projection goes through the vertex of a one-vertex prim that is set up and never drawn.
 */
typedef struct FxVolleyWork_fxvolleytraildrawr1 {
    /* 0x000 */ GameTexBuf* tex[5];
    /* 0x014 */ u8 pad14[0xCC];
    /* 0x0E0 */ Mtx mtx[12];
    /* 0x320 */ u8 pad320[0x70];
    /* 0x390 */ s32 frame;
    /* 0x394 */ u8 pad394[0x4];
    /* 0x398 */ s32 count;
    /* 0x39C */ u8 pad39C[0x12F0];
    /* 0x168C */ s32 prog_t[12][32];
    /* 0x1C8C */ u8 pad1C8C[0x4];
    /* 0x1C90 */ s32 spin_t;
    /* 0x1C94 */ u8 pad1C94[0x14];
    /* 0x1CA8 */ u8 col_t[4];
} FxVolleyWork_fxvolleytraildrawr1;

static void fx_volley_trail_draw_r1(FxWaveCtl* ctl, FxVolleyWork_fxvolleytraildrawr1* w, FxVolleyScratch* sc)
{
    FxQuad1C q;
    FxPrim1 p2;
    Vec vp;
    f32 depth;
    GfxOT* ot;
    s32 n;
    s32 i;
    s32 j;
    s32 a;
    s32 spin;
    f32 sz;
    f32 zb;
    f32 su;
    f32 sv;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    n = w->count;
    spin = w->spin_t * w->frame;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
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
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    for (i = 0; i < n; i++) {
        for (j = 0; j < 32; j++) {
            if (w->prog_t[i][j] > 0 && w->prog_t[i][j] < 0x4000) {
                zb = sc->size_t[i][j];
                cr = w->col_t[0];
                cg = w->col_t[1];
                cb = w->col_t[2];
                ca = sc->alpha_t[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                a = i * 0x1850 + (i % 3) * 0x850 + spin;
                math_world_to_view(&sc->pos_t[i][j], w->mtx[i], &p2.pos, &depth);
                vp = p2.pos;
                sz = sc->size_t[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp;
                q.v[1].pos = vp;
                q.v[2].pos = vp;
                q.v[3].pos = vp;
                q.v[0].pos.x = q.v[0].pos.x + su;
                q.v[0].pos.y = q.v[0].pos.y + sv;
                q.v[1].pos.x = q.v[1].pos.x - sv;
                q.v[1].pos.y = q.v[1].pos.y + su;
                q.v[2].pos.x = q.v[2].pos.x - su;
                q.v[2].pos.y = q.v[2].pos.y - sv;
                q.v[3].pos.x = q.v[3].pos.x + sv;
                q.v[3].pos.y = q.v[3].pos.y - su;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - zb)));
            }
        }
    }
}

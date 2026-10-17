/* Retargeted from fx_part_draw (same code at other offsets and constants). */
/*
 * Draws the live particles of the swarm (fx_part_place): each is a textured square round its position (moved
 * to view space), turned by an angle that grows with the tick, the particle number and its place in a
 * group of three, with the swarm colour scaled by the particle's alpha. Particles that are not live are skipped.
 */
typedef struct FxWaveHost230_fxpartdrawr1 {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ Mtx view;
} FxWaveHost230_fxpartdrawr1;

typedef struct FxPartWork_fxpartdrawr1 {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0x1214];
    /* 0x1218 */ s32 tick;
    /* 0x121C */ u8 pad121C[0xC];
    /* 0x1228 */ s32 spin;
    /* 0x122C */ u8 pad122C[0x18];
    /* 0x1244 */ u8 col[3];
    /* 0x1247 */ u8 amax;
    /* 0x1248 */ u8 alpha[256];
} FxPartWork_fxpartdrawr1;

static void fx_part_draw_r1(FxWaveHost230_fxpartdrawr1* host, FxPartWork_fxpartdrawr1* w, FxPartScratch* s)
{
    GfxOT* ot;
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec vp2;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sz;
    s32 i;
    s32 a;
    s32 spin;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    spin = w->spin * w->tick;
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
    for (i = 0; i < 256; i++) {
        if (s->live[i] != 0) {
            a = (i * 0x1850 + (i % 3) * 0x850) + spin;
            cr = FX_DIV(w->col[0] * w->alpha[i], w->amax);
            cg = FX_DIV(w->col[1] * w->alpha[i], w->amax);
            cb = FX_DIV(w->col[2] * w->alpha[i], w->amax);
            ca = w->alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->pos[i], host->view, &dead.pos, &depth);
            vp2 = dead.pos;
            sz = s->size[i];
            dx = sz * fn_800A99F4(a - 0x2000);
            dy = sz * fn_800A99F4(a + 0x2000);
            q.v[0].pos = vp2;
            q.v[1].pos = vp2;
            q.v[2].pos = vp2;
            q.v[3].pos = vp2;
            q.v[0].pos.x += dx;
            q.v[0].pos.y += dy;
            q.v[1].pos.x -= dy;
            q.v[1].pos.y += dx;
            q.v[2].pos.x -= dx;
            q.v[2].pos.y -= dy;
            q.v[3].pos.x += dy;
            q.v[3].pos.y -= dx;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
        }
    }
}

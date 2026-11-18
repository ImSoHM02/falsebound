/* Same code as fx_swarm40_draw, with other field offsets and constants. */
/*
 * Draws the 40 sparks of a funnel (fx_funnel_orbs40 placed them) whose progress is in (0, 0x4000): each is a
 * textured square (blend 1) round its projected position, turned by an angle that grows with the tick, the spark
 * number and its place in a group of three, of the glow size in the scratch, in colour A with the spark's alpha;
 * odd sparks get a second, additive square (blend 2) at their second position in colour B scaled by the alpha.
 * The depth is reduced by the glow size.
 */
typedef struct FxSwarm40DrawR3Work {
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ u8 pad8[0x34];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x9C4];
    /* 0xA04 */ s32 prog[64];
    /* 0xB04 */ u8 padB04[0xC];
    /* 0xB10 */ s32 spin;
    /* 0xB14 */ u8 padB14[0x14];
    /* 0xB28 */ u8 color_a[3];
    /* 0xB2B */ u8 amax;
    /* 0xB2C */ u8 color_b[3];
} FxSwarm40DrawR3Work;

typedef struct FxSwarm40DrawR3Scratch {
    /* 0x000 */ u8 pad0[0x598];
    /* 0x598 */ Vec pos2[64];
    /* 0x898 */ Vec pos3[64];
    /* 0xB98 */ f32 scale[64];
    /* 0xC98 */ u8 alpha[64];
} FxSwarm40DrawR3Scratch;

static void fx_swarm40_draw_r3(FxWaveHost230* host, FxSwarm40DrawR3Work* w, FxSwarm40DrawR3Scratch* s)
{
    FxQuad1C q1;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    GfxOT* ot;
    Vec center;
    Vec center2;
    f32 depth;
    f32 dy;
    f32 glow_size;
    f32 dx;
    s32 i;
    s32 spin_ang;
    s32 spin_step;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    spin_step = w->spin * w->frame;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q1.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q1.hdr.count_m1 = 3;
    q1.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q1.hdr.tex_layers = 0;
    q1.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q1.hdr.next = NULL;
    prim_set_mtx(&q1.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q1.hdr, w->tex, 0);
    q1.v[0].uv.u = 0.0f;
    q1.v[0].uv.v = 0.0f;
    q1.v[1].uv.u = 1.0f;
    q1.v[1].uv.v = 0.0f;
    q1.v[2].uv.u = 1.0f;
    q1.v[2].uv.v = 1.0f;
    q1.v[3].uv.u = 0.0f;
    q1.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q1.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 2);
    prim_set_flag_bits(&q1.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 64; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            spin_ang = (i * 0x1850 + (i % 3) * 0x850) + spin_step;
            cr = w->color_a[0];
            cg = w->color_a[1];
            cb = w->color_a[2];
            ca = s->alpha[i];
            q1.color.r = cr;
            q1.color.g = cg;
            q1.color.b = cb;
            q1.color.a = ca;
            math_world_to_view(&s->pos2[i], host->view, &dead.pos, &depth);
            center = dead.pos;
            glow_size = s->scale[i];
            dx = glow_size * math_sin(spin_ang - 0x2000);
            dy = glow_size * math_sin(spin_ang + 0x2000);
            q1.v[0].pos = center;
            q1.v[1].pos = center;
            q1.v[2].pos = center;
            q1.v[3].pos = center;
            q1.v[0].pos.x += dx;
            q1.v[0].pos.y += dy;
            q1.v[1].pos.x -= dy;
            q1.v[1].pos.y += dx;
            q1.v[2].pos.x -= dx;
            q1.v[2].pos.y -= dy;
            q1.v[3].pos.x += dy;
            q1.v[3].pos.y -= dx;
            gfx_submit(&q1.hdr, ot, (u32)(4.0f * (depth - s->scale[i])));
            if (i % 2 != 0) {
                cr = FX_DIV(w->color_b[0] * s->alpha[i], w->amax);
                cg = FX_DIV(w->color_b[1] * s->alpha[i], w->amax);
                cb = FX_DIV(w->color_b[2] * s->alpha[i], w->amax);
                ca = s->alpha[i];
                q2.color.r = cr;
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                math_world_to_view(&s->pos3[i], host->view, &dead.pos, &depth);
                center2 = dead.pos;
                glow_size = s->scale[i];
                dx = glow_size * math_sin(spin_ang - 0x2000);
                dy = glow_size * math_sin(spin_ang + 0x2000);
                q2.v[0].pos = center2;
                q2.v[1].pos = center2;
                q2.v[2].pos = center2;
                q2.v[3].pos = center2;
                q2.v[0].pos.x += dx;
                q2.v[0].pos.y += dy;
                q2.v[1].pos.x -= dy;
                q2.v[1].pos.y += dx;
                q2.v[2].pos.x -= dx;
                q2.v[2].pos.y -= dy;
                q2.v[3].pos.x += dy;
                q2.v[3].pos.y -= dx;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * (depth - s->scale[i])));
            }
        }
    }
}

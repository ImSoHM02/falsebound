/* Same code as fx_part_draw, with other field offsets and constants. */
/*
 * Draws the live particles of the swarm (fx_part_place): each is a textured square round its position (moved
 * to view space), turned by an angle that grows with the tick, the particle number and its place in a
 * group of three, with the swarm colour scaled by the particle's alpha. Particles that are not live are skipped.
 */
typedef struct FxPartDrawR1Host {
    /* 0x000 */ u8 pad0[0x290];
    /* 0x290 */ Mtx view;
} FxPartDrawR1Host;

typedef struct FxPartDrawR1Work {
    /* 0x000 */ GameTexBuf* tex;
    /* 0x004 */ u8 pad4[0x1214];
    /* 0x1218 */ s32 tick;
    /* 0x121C */ u8 pad121C[0xC];
    /* 0x1228 */ s32 spin;
    /* 0x122C */ u8 pad122C[0x18];
    /* 0x1244 */ u8 col[3];
    /* 0x1247 */ u8 amax;
    /* 0x1248 */ u8 alpha[256];
} FxPartDrawR1Work;

static void fx_part_draw_r1(FxPartDrawR1Host* host, FxPartDrawR1Work* w, FxPartScratch* s)
{
    GfxOT* ot;
    FxQuad1C quad;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec cen_view;
    f32 depth;
    f32 dx;
    f32 dy;
    f32 sprite_r;
    s32 i;
    s32 angle;
    s32 spin;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    spin = w->spin * w->tick;
    quad.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    quad.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    quad.hdr.count_m1 = 3;
    quad.hdr.tex_layers = 0;
    quad.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    quad.hdr.next = NULL;
    prim_set_mtx(&quad.hdr, 1);
    prim_set_tex_keep_mode(&quad.hdr, w->tex, 0);
    quad.v[0].uv.u = 0.0f;
    quad.v[0].uv.v = 0.0f;
    quad.v[1].uv.u = 1.0f;
    quad.v[1].uv.v = 0.0f;
    quad.v[2].uv.u = 1.0f;
    quad.v[2].uv.v = 1.0f;
    quad.v[3].uv.u = 0.0f;
    quad.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.hdr, 1);
    prim_set_flag_bits(&quad.hdr, 0x40000);
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 256; i++) {
        if (s->live[i] != 0) {
            angle = (i * 0x1850 + (i % 3) * 0x850) + spin;
            cr = FX_DIV(w->col[0] * w->alpha[i], w->amax);
            cg = FX_DIV(w->col[1] * w->alpha[i], w->amax);
            cb = FX_DIV(w->col[2] * w->alpha[i], w->amax);
            ca = w->alpha[i];
            quad.color.r = cr;
            quad.color.g = cg;
            quad.color.b = cb;
            quad.color.a = ca;
            math_world_to_view(&s->pos[i], host->view, &dead.pos, &depth);
            cen_view = dead.pos;
            sprite_r = s->size[i];
            dx = sprite_r * math_sin(angle - 0x2000);
            dy = sprite_r * math_sin(angle + 0x2000);
            quad.v[0].pos = cen_view;
            quad.v[1].pos = cen_view;
            quad.v[2].pos = cen_view;
            quad.v[3].pos = cen_view;
            quad.v[0].pos.x += dx;
            quad.v[0].pos.y += dy;
            quad.v[1].pos.x -= dy;
            quad.v[1].pos.y += dx;
            quad.v[2].pos.x -= dx;
            quad.v[2].pos.y -= dy;
            quad.v[3].pos.x += dy;
            quad.v[3].pos.y -= dx;
            gfx_submit(&quad.hdr, ot, (u32)(4.0f * depth));
        }
    }
}

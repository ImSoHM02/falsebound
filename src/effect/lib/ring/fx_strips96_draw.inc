/*
 * Draws the 96 textured strips of the b004 family's spray while their progress is inside (0, 0x4000): every
 * strip runs between two stored view points (fx_strip_quad, one width `width`), the colour is colour B (alpha 0) at
 * the first end and colour A with the strip's own alpha at the second. A strip nearer than 20 units is skipped.
 */
typedef struct FxStrips96Work {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0xE8 - 0xC];
    /* 0x0E8 */ s32 prog[96];
    /* 0x268 */ u8 pad268[0x3F0 - 0x268];
    /* 0x3F0 */ f32 width;
    /* 0x3F4 */ u8 ca[3];
    /* 0x3F7 */ u8 cb[3];
} FxStrips96Work;

typedef struct FxStrips96Scratch {
    /* 0x0000 */ u8 pad0[0x119C];
    /* 0x119C */ Vec seg[96][2];
    /* 0x1A9C */ u8 pad1a9c[0x1C1C - 0x1A9C];
    /* 0x1C1C */ u8 alpha[96];
} FxStrips96Scratch;

static void fx_strips96_draw(FxWaveHost230* host, FxStrips96Work* w, FxStrips96Scratch* s)
{
    FxQuadT quad;
    f32 depth[2];
    Vec ends[2];
    Vec corners[4];
    FxPrim1 dead;
    s32 i;
    GfxOT* ot;
    u8 ar;
    u8 ag;
    u8 ab;
    u8 br;
    u8 bg;
    u8 bb;
    u8 al;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    quad.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    quad.q.hdr.count_m1 = 3;
    quad.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    quad.q.hdr.tex_layers = 0;
    quad.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    quad.q.hdr.next = NULL;
    prim_set_mtx(&quad.q.hdr, 1);
    prim_set_tex_keep_mode(&quad.q.hdr, w->tex, 0);
    quad.q.v[0].uv.u = 0.0f;
    quad.q.v[0].uv.v = 0.0f;
    quad.q.v[1].uv.u = 1.0f;
    quad.q.v[1].uv.v = 0.0f;
    quad.q.v[2].uv.u = 1.0f;
    quad.q.v[2].uv.v = 1.0f;
    quad.q.v[3].uv.u = 0.0f;
    quad.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&quad.q.hdr, 1);
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    for (i = 0; i < 96; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            ar = w->ca[0];
            ag = w->ca[1];
            ab = w->ca[2];
            br = w->cb[0];
            bg = w->cb[1];
            bb = w->cb[2];
            al = s->alpha[i];
            quad.q.v[0].color.r = br;
            quad.q.v[0].color.g = bg;
            quad.q.v[0].color.b = bb;
            quad.q.v[0].color.a = 0;
            quad.q.v[1].color.r = br;
            quad.q.v[1].color.g = bg;
            quad.q.v[1].color.b = bb;
            quad.q.v[1].color.a = 0;
            quad.q.v[2].color.r = ar;
            quad.q.v[2].color.g = ag;
            quad.q.v[2].color.b = ab;
            quad.q.v[2].color.a = al;
            quad.q.v[3].color.r = ar;
            quad.q.v[3].color.g = ag;
            quad.q.v[3].color.b = ab;
            quad.q.v[3].color.a = al;
            math_world_to_view(&s->seg[i][0], host->view, &dead.pos, &depth[0]);
            ends[0] = dead.pos;
            math_world_to_view(&s->seg[i][1], host->view, &dead.pos, &depth[1]);
            ends[1] = dead.pos;
            fx_strip_quad(corners, ends[0], ends[1], depth, w->width, w->width);
            quad.q.v[0].pos = corners[0];
            quad.q.v[1].pos = corners[1];
            quad.q.v[2].pos = corners[2];
            quad.q.v[3].pos = corners[3];
            if (20.0f < depth[0]) {
                gfx_submit(&quad.q.hdr, ot, (u32)(4.0f * (depth[0] - 1.0f)));
            }
        }
    }
}

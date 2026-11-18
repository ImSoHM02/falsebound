/* Same code as fx_mb_draw, with other field offsets and constants. */
/*
 * Draws the shell of the motes burst (FxMbWork): 16 rings of 32 segments round the projected origin (`s->org`) as
 * textured quads. Ring 0 is a fan: 16 quads of two segments each (the origin and points i, i + 1, i + 2 of the ring);
 * ring r > 0 joins ring r - 1 and ring r, one quad per segment. The positions come from the tables
 * of fx_mb_place (ta/tb: the polygon, tc/td: the texture window source through fx_quad_screen_uv), the vertex
 * alphas from the ramp (ring r: ramp[r] on the inner side and ramp[r + 1] on the outer).
 */
typedef struct FxMbDrawR3Work {
    /* 0x000 */ GameTexBuf* tex[5];
    /* 0x014 */ u8 pad14[0x29C];
    /* 0x2B0 */ Mtx view;
    /* 0x2E0 */ u8 pad2E0[0x10];
    /* 0x2F0 */ f32 ta[16][33];
    /* 0xB30 */ f32 tb[16][33];
    /* 0x1370 */ f32 tc[16][33];
    /* 0x1BB0 */ f32 td[16][33];
    /* 0x23F0 */ u8 pad23F0[0x28];
    /* 0x2418 */ u8 shell_col[4];
    /* 0x241C */ u8 ramp[17];
    /* 0x242D */ u8 pad242D[0x117];
    /* 0x2544 */ s32 mode;
} FxMbDrawR3Work;

typedef struct FxMbDrawR3Scratch {
    /* 0x000 */ u8 pad0[0x1344];
    /* 0x1344 */ Vec org;
} FxMbDrawR3Scratch;

static void fx_mb_draw_r3(void* unused, FxMbDrawR3Work* w, FxMbDrawR3Scratch* s)
{
    f32 depth;
    Vec pts[4];
    FxPrim1 dead;
    FxQuadT quad;
    u8 cg;
    u8 cb;
    s32 i;
    s32 j;
    u8 cr;
    s32 ring;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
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
    if (w->mode == 0) {
        fx_quad_texture(&quad.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        fx_quad_texture(&quad.q, w->tex[1], 2, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    }
    prim_set_flag_bits(&quad.q.hdr, 0x40000);
    math_world_to_view(&s->org, w->view, &dead.pos, &depth);
    for (ring = 0; ring < 16; ring++) {
        cr = w->shell_col[0];
        cg = w->shell_col[1];
        cb = w->shell_col[2];
        if (ring == 0) {
            cr = w->shell_col[0];
            cg = w->shell_col[1];
            cb = w->shell_col[2];
            quad.q.v[0].color.r = cr;
            quad.q.v[0].color.g = cg;
            quad.q.v[0].color.b = cb;
            quad.q.v[0].color.a = w->ramp[ring];
            quad.q.v[1].color.r = cr;
            quad.q.v[1].color.g = cg;
            quad.q.v[1].color.b = cb;
            quad.q.v[1].color.a = w->ramp[ring + 1];
            quad.q.v[2].color.r = cr;
            quad.q.v[2].color.g = cg;
            quad.q.v[2].color.b = cb;
            quad.q.v[2].color.a = w->ramp[ring + 1];
            quad.q.v[3].color.r = cr;
            quad.q.v[3].color.g = cg;
            quad.q.v[3].color.b = cb;
            quad.q.v[3].color.a = w->ramp[ring + 1];
            for (j = 0; j < 32; j += 2) {
                pts[0] = dead.pos;
                pts[1] = dead.pos;
                pts[2] = dead.pos;
                pts[3] = dead.pos;
                pts[1].x += w->tc[ring][j];
                pts[1].y += w->td[ring][j];
                pts[2].x += w->tc[ring][j + 1];
                pts[2].y += w->td[ring][j + 1];
                pts[3].x += w->tc[ring][j + 2];
                pts[3].y += w->td[ring][j + 2];
                fx_quad_screen_uv(&quad.q, pts, 1.0f);
                quad.q.v[0].pos = dead.pos;
                quad.q.v[1].pos = dead.pos;
                quad.q.v[2].pos = dead.pos;
                quad.q.v[3].pos = dead.pos;
                quad.q.v[1].pos.x += w->ta[ring][j];
                quad.q.v[1].pos.y += w->tb[ring][j];
                quad.q.v[2].pos.x += w->ta[ring][j + 1];
                quad.q.v[2].pos.y += w->tb[ring][j + 1];
                quad.q.v[3].pos.x += w->ta[ring][j + 2];
                quad.q.v[3].pos.y += w->tb[ring][j + 2];
                gfx_submit(&quad.q.hdr, ot, 0);
            }
        } else {
            quad.q.v[0].color.r = cr;
            quad.q.v[0].color.g = cg;
            quad.q.v[0].color.b = cb;
            quad.q.v[0].color.a = w->ramp[ring];
            quad.q.v[1].color.r = cr;
            quad.q.v[1].color.g = cg;
            quad.q.v[1].color.b = cb;
            quad.q.v[1].color.a = w->ramp[ring];
            quad.q.v[2].color.r = cr;
            quad.q.v[2].color.g = cg;
            quad.q.v[2].color.b = cb;
            quad.q.v[2].color.a = w->ramp[ring + 1];
            quad.q.v[3].color.r = cr;
            quad.q.v[3].color.g = cg;
            quad.q.v[3].color.b = cb;
            quad.q.v[3].color.a = w->ramp[ring + 1];
            for (i = 0; i < 32; i++) {
                pts[0] = dead.pos;
                pts[1] = dead.pos;
                pts[2] = dead.pos;
                pts[3] = dead.pos;
                pts[0].x += w->tc[ring - 1][i];
                pts[0].y += w->td[ring - 1][i];
                pts[1].x += w->tc[ring - 1][i + 1];
                pts[1].y += w->td[ring - 1][i + 1];
                pts[2].x += w->tc[ring][i + 1];
                pts[2].y += w->td[ring][i + 1];
                pts[3].x += w->tc[ring][i];
                pts[3].y += w->td[ring][i];
                fx_quad_screen_uv(&quad.q, pts, 1.0f);
                quad.q.v[0].pos = dead.pos;
                quad.q.v[1].pos = dead.pos;
                quad.q.v[2].pos = dead.pos;
                quad.q.v[3].pos = dead.pos;
                quad.q.v[0].pos.x += w->ta[ring - 1][i];
                quad.q.v[0].pos.y += w->tb[ring - 1][i];
                quad.q.v[1].pos.x += w->ta[ring - 1][i + 1];
                quad.q.v[1].pos.y += w->tb[ring - 1][i + 1];
                quad.q.v[2].pos.x += w->ta[ring][i + 1];
                quad.q.v[2].pos.y += w->tb[ring][i + 1];
                quad.q.v[3].pos.x += w->ta[ring][i];
                quad.q.v[3].pos.y += w->tb[ring][i];
                gfx_submit(&quad.q.hdr, ot, 0);
            }
        }
    }
}

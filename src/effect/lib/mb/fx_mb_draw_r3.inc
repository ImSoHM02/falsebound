/* Retargeted from fx_mb_draw (same code at other offsets and constants). */
/*
 * Draws the shell of the motes burst (FxMbWork): 16 rings of 32 segments round the projected origin (`s->org`) as
 * textured quads. Ring 0 is a fan: 16 quads of two segments each (the origin and points i, i + 1, i + 2 of the ring);
 * ring r > 0 joins ring r - 1 and ring r, one quad per segment. The positions come from the tables
 * of fx_mb_place (ta/tb: the polygon, tc/td: the texture window source through fx_quad_screen_uv), the vertex
 * alphas from the ramp (ring r: ramp[r] on the inner side and ramp[r + 1] on the outer).
 */
typedef struct FxMbWork_fxmbdrawr3 {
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
} FxMbWork_fxmbdrawr3;

typedef struct FxMbScratch_fxmbdrawr3 {
    /* 0x000 */ u8 pad0[0x1344];
    /* 0x1344 */ Vec org;
} FxMbScratch_fxmbdrawr3;

static void fx_mb_draw_r3(void* unused, FxMbWork_fxmbdrawr3* w, FxMbScratch_fxmbdrawr3* s)
{
    f32 depth;
    GfxPrim dead;
    FxProjSlot tmp;
    Vec pts[4];
    FxQuadT q;
    GfxOT* ot;
    s32 r;
    s32 i;
    u8 cr;
    u8 cg;
    u8 cb;

    ot = fn_800A1998();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    if (w->mode == 0) {
        fx_quad_texture(&q.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        fx_quad_texture(&q.q, w->tex[1], 2, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    }
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    math_world_to_view(&s->org, w->view, &tmp.pos, &depth);
    for (r = 0; r < 16; r++) {
        cr = w->shell_col[0];
        cg = w->shell_col[1];
        cb = w->shell_col[2];
        if (r == 0) {
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->ramp[r];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->ramp[r + 1];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->ramp[r + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->ramp[r + 1];
            for (i = 0; i < 32; i += 2) {
                pts[1] = tmp.pos;
                pts[2] = tmp.pos;
                pts[3] = tmp.pos;
                pts[0] = tmp.pos;
                pts[1].x += w->tc[r][i];
                pts[1].y += w->td[r][i];
                pts[2].x += w->tc[r][i + 1];
                pts[2].y += w->td[r][i + 1];
                pts[3].x += w->tc[r][i + 2];
                pts[3].y += w->td[r][i + 2];
                fx_quad_screen_uv(&q.q, pts, 1.0f);
                q.q.v[0].pos = tmp.pos;
                q.q.v[1].pos = tmp.pos;
                q.q.v[2].pos = tmp.pos;
                q.q.v[3].pos = tmp.pos;
                q.q.v[1].pos.x += w->ta[r][i];
                q.q.v[1].pos.y += w->tb[r][i];
                q.q.v[2].pos.x += w->ta[r][i + 1];
                q.q.v[2].pos.y += w->tb[r][i + 1];
                q.q.v[3].pos.x += w->ta[r][i + 2];
                q.q.v[3].pos.y += w->tb[r][i + 2];
                gfx_submit(&q.q.hdr, ot, 0);
            }
        } else {
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->ramp[r];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->ramp[r];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->ramp[r + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->ramp[r + 1];
            for (i = 0; i < 32; i++) {
                pts[0] = tmp.pos;
                pts[1] = tmp.pos;
                pts[2] = tmp.pos;
                pts[3] = tmp.pos;
                pts[0].x += w->tc[r - 1][i];
                pts[0].y += w->td[r - 1][i];
                pts[1].x += w->tc[r - 1][i + 1];
                pts[1].y += w->td[r - 1][i + 1];
                pts[2].x += w->tc[r][i + 1];
                pts[2].y += w->td[r][i + 1];
                pts[3].x += w->tc[r][i];
                pts[3].y += w->td[r][i];
                fx_quad_screen_uv(&q.q, pts, 1.0f);
                q.q.v[0].pos = tmp.pos;
                q.q.v[1].pos = tmp.pos;
                q.q.v[2].pos = tmp.pos;
                q.q.v[3].pos = tmp.pos;
                q.q.v[0].pos.x += w->ta[r - 1][i];
                q.q.v[0].pos.y += w->tb[r - 1][i];
                q.q.v[1].pos.x += w->ta[r - 1][i + 1];
                q.q.v[1].pos.y += w->tb[r - 1][i + 1];
                q.q.v[2].pos.x += w->ta[r][i + 1];
                q.q.v[2].pos.y += w->tb[r][i + 1];
                q.q.v[3].pos.x += w->ta[r][i];
                q.q.v[3].pos.y += w->tb[r][i];
                gfx_submit(&q.q.hdr, ot, 0);
            }
        }
    }
}

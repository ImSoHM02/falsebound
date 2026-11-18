/*
 * Draws the shell of the motes burst (FxMzWork): 8 rings of 16 segments round the projected origin (`s->org`) as
 * textured quads. Ring 0 is a fan: 8 quads of two segments each (the origin and points i, i + 1, i + 2 of the ring);
 * ring r > 0 joins ring r - 1 and ring r, one quad per segment. The positions come from the tables
 * of fx_mb_place (ta/tb: the polygon, tc/td: the texture window source through fx_quad_screen_uv), the vertex
 * alphas from the ramp (ring r: ramp[r] on the inner side and ramp[r + 1] on the outer).
 */
static void fx_mz_draw(void* unused, FxMzWork* w, FxMzScratch* s)
{
    f32 depth;
    Vec pts[4];
    FxPrim1 dead;
    FxQuadT q;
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
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    if (w->mode == 0) {
        fx_quad_texture(&q.q, w->tex[1], 2, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    } else {
        fx_quad_texture(&q.q, w->tex[1], 2, 0, 1, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    }
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    math_world_to_view(&s->org, w->view, &dead.pos, &depth);
    for (ring = 0; ring < 8; ring++) {
        cr = w->shell_col[0];
        cg = w->shell_col[1];
        cb = w->shell_col[2];
        if (ring == 0) {
            cr = w->shell_col[0];
            cg = w->shell_col[1];
            cb = w->shell_col[2];
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->ramp[ring];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->ramp[ring + 1];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->ramp[ring + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->ramp[ring + 1];
            for (j = 0; j < 16; j += 2) {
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
                fx_quad_screen_uv(&q.q, pts, 1.0f);
                q.q.v[0].pos = dead.pos;
                q.q.v[1].pos = dead.pos;
                q.q.v[2].pos = dead.pos;
                q.q.v[3].pos = dead.pos;
                q.q.v[1].pos.x += w->ta[ring][j];
                q.q.v[1].pos.y += w->tb[ring][j];
                q.q.v[2].pos.x += w->ta[ring][j + 1];
                q.q.v[2].pos.y += w->tb[ring][j + 1];
                q.q.v[3].pos.x += w->ta[ring][j + 2];
                q.q.v[3].pos.y += w->tb[ring][j + 2];
                gfx_submit(&q.q.hdr, ot, 0);
            }
        } else {
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = w->ramp[ring];
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = w->ramp[ring];
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = w->ramp[ring + 1];
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = w->ramp[ring + 1];
            for (i = 0; i < 16; i++) {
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
                fx_quad_screen_uv(&q.q, pts, 1.0f);
                q.q.v[0].pos = dead.pos;
                q.q.v[1].pos = dead.pos;
                q.q.v[2].pos = dead.pos;
                q.q.v[3].pos = dead.pos;
                q.q.v[0].pos.x += w->ta[ring - 1][i];
                q.q.v[0].pos.y += w->tb[ring - 1][i];
                q.q.v[1].pos.x += w->ta[ring - 1][i + 1];
                q.q.v[1].pos.y += w->tb[ring - 1][i + 1];
                q.q.v[2].pos.x += w->ta[ring][i + 1];
                q.q.v[2].pos.y += w->tb[ring][i + 1];
                q.q.v[3].pos.x += w->ta[ring][i];
                q.q.v[3].pos.y += w->tb[ring][i];
                gfx_submit(&q.q.hdr, ot, 0);
            }
        }
    }
}

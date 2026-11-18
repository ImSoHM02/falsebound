/*
 * Draws the trail sprites of the volley family (placed by fx_volley_trail_place) as turned squares of tex[1], each
 * projected with its shot's aim matrix; a shot's sprites share a base angle (i * 0x1850 + (i % 3) * 0x850) that turns
 * by spin_t per frame. A sprite is drawn only while its progress is strictly between 0 and 0x4000, sorted by depth
 * minus its size. The projection goes through the vertex of a one-vertex prim that is set up and never drawn.
 */
static void fx_volley_trail_draw(FxWaveCtl* ctl, FxVolleyWork* w, FxVolleyScratch* sc)
{
    FxQuad1C q;
    FxPrim1 dead;
    Vec pt_view;
    f32 depth;
    GfxOT* ot;
    s32 n;
    s32 i;
    s32 j;
    s32 turn;
    s32 spin;
    f32 pt_size;
    f32 depth_bias;
    f32 off_a;
    f32 off_b;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    n = w->count;
    spin = w->spin_t * w->frame;
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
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
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < n; i++) {
        for (j = 0; j < 32; j++) {
            if (w->prog_t[i][j] > 0 && w->prog_t[i][j] < 0x4000) {
                depth_bias = sc->size_t[i][j];
                cr = w->col_t[0];
                cg = w->col_t[1];
                cb = w->col_t[2];
                ca = sc->alpha_t[i][j];
                q.color.r = cr;
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                turn = i * 0x1850 + (i % 3) * 0x850 + spin;
                math_world_to_view(&sc->pos_t[i][j], w->mtx[i], &dead.pos, &depth);
                pt_view = dead.pos;
                pt_size = sc->size_t[i][j];
                off_a = pt_size * math_sin(turn - 0x2000);
                off_b = pt_size * math_sin(turn + 0x2000);
                q.v[0].pos = pt_view;
                q.v[1].pos = pt_view;
                q.v[2].pos = pt_view;
                q.v[3].pos = pt_view;
                q.v[0].pos.x = q.v[0].pos.x + off_a;
                q.v[0].pos.y = q.v[0].pos.y + off_b;
                q.v[1].pos.x = q.v[1].pos.x - off_b;
                q.v[1].pos.y = q.v[1].pos.y + off_a;
                q.v[2].pos.x = q.v[2].pos.x - off_a;
                q.v[2].pos.y = q.v[2].pos.y - off_b;
                q.v[3].pos.x = q.v[3].pos.x + off_b;
                q.v[3].pos.y = q.v[3].pos.y - off_a;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - depth_bias)));
            }
        }
    }
}

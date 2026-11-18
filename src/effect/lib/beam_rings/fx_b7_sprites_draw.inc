/*
 * Draws the sprites of part B of the b007 family (fx_spray_b_draw10 for five groups of ten clusters of five) while
 * their group's progress is inside (0, 0x4000): a square of the stored glow size turned by an angle that runs with the
 * frame, the cluster and the sprite, in colour A with the group's first alpha. Every third sprite of a cluster whose
 * second alpha is not zero also gets a larger square (1.2 times the size) in colour B scaled by that alpha, drawn with
 * the second blend mode.
 */
static void fx_b7_sprites_draw(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    FxQuad1C q;
    FxQuad1C q2;
    GfxPrim dead;
    FxProjSlot proj;
    Vec pt_world;
    Vec pt_view;
    Vec pt_view2;
    f32 pt_depth[2];
    GfxOT* ot;
    s32 i;
    s32 j;
    s32 k;
    s32 pt_seed;
    s32 ang;
    s32 spin;
    s32 n;
    f32 off_a;
    f32 off_b;
    f32 pt_size;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 glow_r;
    u8 glow_g;
    u8 glow_b;

    ot = gfx_get_ot();
    spin = w->frame * w->spin_b;
    n = 7;
    dead.flags = GFX_PRIM_POINTS;
    dead.count_m1 = 0;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.count_m1 = 3;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex[0], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 5; i++) {
        if (w->prog_a[i] > 0 && w->prog_a[i] < 0x4000) {
            cr = w->col_a[0];
            cg = w->col_a[1];
            cb = w->col_a[2];
            ca = s->alpha1[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            glow_g = FX_DIV(w->col_b[1] * s->alpha2[i], w->col_b[3]);
            glow_b = FX_DIV(w->col_b[2] * s->alpha2[i], w->col_b[3]);
            glow_r = FX_DIV(w->col_b[0] * s->alpha2[i], w->col_b[3]);
            q2.color.a = s->alpha2[i];
            q2.color.g = glow_g;
            q2.color.b = glow_b;
            q2.color.r = glow_r;
            for (j = 0; j < 10; j++, n++) {
                for (k = 0, pt_seed = n; k < 5; k++, pt_seed++) {
                    ang = spin + (pt_seed * 0x6856 + n * 0x5368);
                    pt_world = s->pts[i][j][k];
                    math_world_to_view(&pt_world, ctl->view, &proj.pos, &pt_depth[0]);
                    pt_view = proj.pos;
                    pt_size = s->size[i][j][k];
                    off_a = pt_size * math_sin(ang - 0x2000);
                    off_b = pt_size * math_sin(ang + 0x2000);
                    q.v[0].pos = pt_view;
                    q.v[1].pos = pt_view;
                    q.v[2].pos = pt_view;
                    q.v[3].pos = pt_view;
                    q.v[0].pos.x += off_a;
                    q.v[0].pos.y += off_b;
                    q.v[1].pos.x -= off_b;
                    q.v[1].pos.y += off_a;
                    q.v[2].pos.x -= off_a;
                    q.v[2].pos.y -= off_b;
                    q.v[3].pos.x += off_b;
                    q.v[3].pos.y -= off_a;
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * pt_depth[0]));
                    if (s->alpha2[i] != 0 && k % 3 == 0) {
                        pt_view2 = proj.pos;
                        off_a = 1.2f * pt_size * math_sin(ang - 0x2000);
                        off_b = 1.2f * pt_size * math_sin(ang + 0x2000);
                        q2.v[0].pos = pt_view2;
                        q2.v[1].pos = pt_view2;
                        q2.v[2].pos = pt_view2;
                        q2.v[3].pos = pt_view2;
                        q2.v[0].pos.x += off_a;
                        q2.v[0].pos.y += off_b;
                        q2.v[1].pos.x -= off_b;
                        q2.v[1].pos.y += off_a;
                        q2.v[2].pos.x -= off_a;
                        q2.v[2].pos.y -= off_b;
                        q2.v[3].pos.x += off_b;
                        q2.v[3].pos.y -= off_a;
                        gfx_submit(&q2.hdr, ot, (u32)(4.0f * pt_depth[0]));
                    }
                }
            }
        }
    }
}

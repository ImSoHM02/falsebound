/*
 * Draws the sprites of part B of the b007 family (fx_spray_b_draw10 for five groups of ten clusters of five) while
 * their group's progress is inside (0, 0x4000): a square of the stored glow size turned by an angle that runs with the
 * frame, the cluster and the sprite, in colour A with the group's first alpha; every third sprite of a cluster whose
 * second alpha is not zero also gets a larger square (1.2 times the size) in colour B scaled by that alpha, drawn with
 * the second blend mode.
 */
static void fx_b7_sprites_draw(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    FxQuad1C q;
    FxQuad1C q2;
    GfxPrim dead;
    FxProjSlot tmpx;
    Vec in;
    Vec c;
    Vec c2;
    f32 zr[2];
    GfxOT* ot;
    s32 i;
    s32 j;
    s32 k;
    s32 t;
    s32 ang;
    s32 ta;
    s32 tb;
    s32 tc;
    s32 n;
    f32 sn;
    f32 cs;
    f32 gs;
    u8 a2;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 r2;
    u8 g2;
    u8 b2;

    ot = gfx_get_ot();
    tc = w->frame * w->spin_b;
    ta = 0x2DA5A;
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x806;
    q.hdr.count_m1 = 3;
    q.hdr.tag = 0x70;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.count_m1 = 3;
    q2.hdr.tag = 0x70;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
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
    n = 7;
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
            a2 = s->alpha2[i];
            g2 = FX_DIV(w->col_b[1] * a2, w->col_b[3]);
            b2 = FX_DIV(w->col_b[2] * a2, w->col_b[3]);
            r2 = FX_DIV(w->col_b[0] * a2, w->col_b[3]);
            q2.color.a = a2;
            q2.color.g = g2;
            q2.color.b = b2;
            q2.color.r = r2;
            for (j = 0; j < 10; j++, n++, ta += 0x6856) {
                t = ta + n * 0x5368;
                for (k = 0; k < 5; k++) {
                    ang = tc + t;
                    in = s->pts[i][j][k];
                    math_world_to_view(&in, ctl->view, &tmpx.pos, &zr[0]);
                    c = tmpx.pos;
                    gs = s->size[i][j][k];
                    sn = gs * math_sin(ang - 0x2000);
                    cs = gs * math_sin(ang + 0x2000);
                    q.v[0].pos = c;
                    q.v[1].pos = c;
                    q.v[2].pos = c;
                    q.v[3].pos = c;
                    q.v[0].pos.x += sn;
                    q.v[0].pos.y += cs;
                    q.v[1].pos.x -= cs;
                    q.v[1].pos.y += sn;
                    q.v[2].pos.x -= sn;
                    q.v[2].pos.y -= cs;
                    q.v[3].pos.x += cs;
                    q.v[3].pos.y -= sn;
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
                    if (s->alpha2[i] != 0 && k % 3 == 0) {
                        c2 = tmpx.pos;
                        sn = 1.2f * gs * math_sin(ang - 0x2000);
                        cs = 1.2f * gs * math_sin(ang + 0x2000);
                        q2.v[0].pos = c2;
                        q2.v[1].pos = c2;
                        q2.v[2].pos = c2;
                        q2.v[3].pos = c2;
                        q2.v[0].pos.x += sn;
                        q2.v[0].pos.y += cs;
                        q2.v[1].pos.x -= cs;
                        q2.v[1].pos.y += sn;
                        q2.v[2].pos.x -= sn;
                        q2.v[2].pos.y -= cs;
                        q2.v[3].pos.x += cs;
                        q2.v[3].pos.y -= sn;
                        gfx_submit(&q2.hdr, ot, (u32)(4.0f * zr[0]));
                    }
                    t += 0x6856;
                }
            }
        }
    }
}

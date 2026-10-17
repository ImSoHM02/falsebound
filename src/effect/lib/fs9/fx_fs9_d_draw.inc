/*
 * Draws z009's target sparks D (fx_fs9_d_place): every spark whose progress is inside (0, 0x4000) as a square of
 * its size turned by n * 0x1850 + (n % 3) * 0x850 + d_spin * frame, the whole of tex[2], blend mode 1, colour d_col,
 * sorted by depth.
 */
static void fx_fs9_d_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
{
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec vp;
    f32 depth;
    GfxOT* ot;
    s32 base;
    s32 i;
    s32 j;
    s32 a;
    f32 sz;
    f32 su;
    f32 sv;

    ot = fn_800A1998();
    base = w->d_spin * w->frame;
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex[2], 0);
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
    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 80; j++) {
            if (w->d_prog[i][j] > 0 && w->d_prog[i][j] < 0x4000) {
                q.color.r = w->d_col[0];
                q.color.g = w->d_col[1];
                q.color.b = w->d_col[2];
                q.color.a = s->d_alpha[i][j];
                a = j * 0x1850 + ((j % 3) * 0x850 + base);
                math_world_to_view(&s->d_pos[i][j], ctl->view, &dead.pos, &depth);
                vp = dead.pos;
                sz = s->d_size[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = vp;
                q.v[1].pos = vp;
                q.v[2].pos = vp;
                q.v[3].pos = vp;
                q.v[0].pos.x = q.v[0].pos.x + su;
                q.v[0].pos.y = q.v[0].pos.y + sv;
                q.v[1].pos.x = q.v[1].pos.x - sv;
                q.v[1].pos.y = q.v[1].pos.y + su;
                q.v[2].pos.x = q.v[2].pos.x - su;
                q.v[2].pos.y = q.v[2].pos.y - sv;
                q.v[3].pos.x = q.v[3].pos.x + sv;
                q.v[3].pos.y = q.v[3].pos.y - su;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
            }
        }
    }
}

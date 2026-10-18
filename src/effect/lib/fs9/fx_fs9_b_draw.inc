/*
 * Draws z009's target sparks B (fx_fs9_b_place): every spark whose progress is inside (0, 0x4000) as a square of
 * its size turned by n * 0x1850 + (n % 3) * 0x850 + b_spin * frame, textured with a cell of the animated atlas (as
 * fx_fs9_c_draw, one cell width per spark; the prim starts with the b_atlas cell), tex[0], blend mode 1, colour
 * b_col, sorted by depth.
 */
static void fx_fs9_b_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
{
    FxQuad1C q;
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 depth;
    GfxOT* ot;
    s32 frame;
    s32 base;
    s32 i;
    s32 j;
    s32 k;
    s32 a;
    s16 cw;
    s16 tw;
    s16 th;
    s16 v0;
    s16 ch;
    s16 rem;
    s16 cell;
    f32 sz;
    f32 su;
    f32 sv;
    f32 fu0;
    f32 fu1;
    f32 fv0;
    f32 fv1;

    frame = w->frame;
    ot = fn_800A1998();
    cw = w->atlas[4];
    tw = w->atlas[0];
    th = w->atlas[1];
    v0 = w->atlas[3];
    ch = w->atlas[5];
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    rem = FX_MOD(cw * frame, tw);
    base = w->b_spin * frame;
    prim_set_mtx(&q.hdr, 1);
    fu0 = (f32)w->b_atlas[0] / w->b_tw;
    fu1 = (f32)(w->b_atlas[0] + w->b_atlas[2]) / w->b_tw;
    fv0 = (f32)w->b_atlas[1] / w->b_th;
    fv1 = (f32)(w->b_atlas[1] + w->b_atlas[3]) / w->b_th;
    prim_set_tex_keep_mode(&q.hdr, w->tex[0], 0);
    q.v[0].uv.u = fu0;
    q.v[0].uv.v = fv0;
    q.v[1].uv.u = fu1;
    q.v[1].uv.v = fv0;
    q.v[2].uv.u = fu1;
    q.v[2].uv.v = fv1;
    q.v[3].uv.u = fu0;
    q.v[3].uv.v = fv1;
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
        for (j = 0, k = 0; j < 80; j++, k += cw) {
            if (w->b_prog[i][j] > 0 && w->b_prog[i][j] < 0x4000) {
                cell = w->atlas[2] + FX_MOD(rem + k, tw);
                a = j * 0x1850 + ((j % 3) * 0x850 + base);
                fu0 = (f32)cell / (f32)tw;
                fv0 = (f32)v0 / (f32)th;
                q.v[0].uv.u = fu0;
                q.v[3].uv.u = fu0;
                q.v[0].uv.v = fv0;
                q.v[1].uv.v = fv0;
                fu1 = (f32)(cell + cw) / (f32)tw;
                fv1 = (f32)(v0 + ch) / (f32)th;
                q.v[1].uv.u = fu1;
                q.v[2].uv.u = fu1;
                q.v[2].uv.v = fv1;
                q.v[3].uv.v = fv1;
                q.color.r = w->b_col[0];
                q.color.g = w->b_col[1];
                q.color.b = w->b_col[2];
                q.color.a = s->b_alpha[i][j];
                math_world_to_view(&s->b_pos[i][j], ctl->view, &dead.pos, &depth);
                sz = s->b_size[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q.v[0].pos = dead.pos;
                q.v[1].pos = dead.pos;
                q.v[2].pos = dead.pos;
                q.v[3].pos = dead.pos;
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

/*
 * Draws z009's set C (fx_fs9_c_place): every flame whose progress is inside (0, 0x4000) as a square of its size
 * (turned by 1/8 of a turn) with a cell of the animated texture atlas (atlas[]: the cell column runs with the frame
 * and one cell width per row; tex[1], blend mode +0x2460 unless it is -1, colour c_col), then the second layer as
 * squares of tex[2] (blend mode 1, colour c2_col) turned by row * 0x6580 + (row % 5) * 0x6983; both sorted by the
 * depth less the square's size.
 */
static void fx_fs9_c_draw(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
{
    u8 cg;
    u8 cb;
    u8 ca;
    FxQuad1C q;
    FxQuad1C q2;
    FxPrim1 dead; /* the projected points go into its vertex */
    Vec vp;
    f32 depth;
    s32 i;
    s32 j;
    s32 a;
    s32 blend;
    s16 cw;
    s16 tw;
    s16 th;
    s16 v0;
    s16 ch;
    s16 rem;
    s16 cell;
    GfxOT* ot;
    f32 sz;
    f32 su;
    f32 sv;
    f32 fu0;
    f32 fu1;
    f32 fv0;
    f32 fv1;

    cw = w->atlas[4];
    tw = w->atlas[0];
    th = w->atlas[1];
    v0 = w->atlas[3];
    ch = w->atlas[5];
    rem = FX_MOD(cw * w->frame, w->atlas[0]);
    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = 0x806;
    q.hdr.tag = 0x70;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9D9D9D9DBull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = 0x806;
    q2.hdr.tag = 0x70;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = 0x9D9D9D9DBull;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    blend = w->blend;
    prim_set_tex_keep_mode(&q.hdr, w->tex[1], 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    if (blend != -1) {
        prim_set_blend_mode(&q.hdr, blend);
    }
    prim_set_tex_keep_mode(&q2.hdr, w->tex[2], 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 10; j++) {
            if (w->c_prog[i][j] > 0 && w->c_prog[i][j] < 0x4000) {
                cell = w->atlas[2] + FX_MOD(rem + i * cw, tw);
                fu0 = (f32)cell / (f32)tw;
                fv0 = (f32)v0 / (f32)th;
                fu1 = (f32)(cell + cw) / (f32)tw;
                fv1 = (f32)(v0 + ch) / (f32)th;
                q.v[0].uv.u = fu0;
                q.v[0].uv.v = fv0;
                q.v[1].uv.v = fv0;
                q.v[3].uv.u = fu0;
                q.v[1].uv.u = fu1;
                q.v[2].uv.u = fu1;
                q.v[2].uv.v = fv1;
                q.v[3].uv.v = fv1;
                cg = w->c_col[1];
                cb = w->c_col[2];
                ca = s->c_alpha[i][j];
                q.color.r = w->c_col[0];
                q.color.g = cg;
                q.color.b = cb;
                q.color.a = ca;
                math_world_to_view(&s->c_pos[i][j], ctl->view, &dead.pos, &depth);
                vp = dead.pos;
                sz = s->c_size[i][j];
                su = sz * fn_800A99F4(-0x2000);
                sv = sz * fn_800A99F4(0x2000);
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
                gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - s->c_size[i][j])));
            }
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 10; j++) {
            if (w->c_prog[i][j] > 0 && w->c_prog[i][j] < 0x4000) {
                a = i * 0x6580 + (i % 5) * 0x6983;
                cg = w->c2_col[1];
                cb = w->c2_col[2];
                ca = s->c2_alpha[i][j];
                q2.color.r = w->c2_col[0];
                q2.color.g = cg;
                q2.color.b = cb;
                q2.color.a = ca;
                math_world_to_view(&s->c2_pos[i][j], ctl->view, &dead.pos, &depth);
                vp = dead.pos;
                sz = s->c2_size[i][j];
                su = sz * fn_800A99F4(a - 0x2000);
                sv = sz * fn_800A99F4(a + 0x2000);
                q2.v[0].pos = vp;
                q2.v[1].pos = vp;
                q2.v[2].pos = vp;
                q2.v[3].pos = vp;
                q2.v[0].pos.x = q2.v[0].pos.x + su;
                q2.v[0].pos.y = q2.v[0].pos.y + sv;
                q2.v[1].pos.x = q2.v[1].pos.x - sv;
                q2.v[1].pos.y = q2.v[1].pos.y + su;
                q2.v[2].pos.x = q2.v[2].pos.x - su;
                q2.v[2].pos.y = q2.v[2].pos.y - sv;
                q2.v[3].pos.x = q2.v[3].pos.x + sv;
                q2.v[3].pos.y = q2.v[3].pos.y - su;
                gfx_submit(&q2.hdr, ot, (u32)(4.0f * (depth - s->c2_size[i][j])));
            }
        }
    }
}

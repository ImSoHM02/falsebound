/*
 * Draws the 32 strands of the b008 family's closing effect: every strand is 9 points (eight textured strips), the
 * strip widths taper to zero at both ends (width wd in between), the strand colour is the work colour with the
 * strand's own alpha, the texture runs 32 texels down each strip.
 */
typedef struct FxStrands32DrawWork {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ GameTexBuf* tex;
    /* 0x00C */ u8 padc[0x644 - 0xC];
    /* 0x644 */ Mtx view;
    /* 0x674 */ u8 pad674[0x79C - 0x674];
    /* 0x79C */ f32 wd;
    /* 0x7A0 */ u8 col[3];
} FxStrands32DrawWork;

static void fx_strands32_draw(void* unused, FxStrands32DrawWork* w, FxStrands32Scratch* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    f32 zr[2];
    Vec vp;
    Vec pc;
    FxProjSlot tmpx;
    Vec cur;
    Vec out[4];
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;

    ot = fn_800A1998();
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
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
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
    for (i = 0; i < 32; i++) {
        q.color.r = w->col[0];
        q.color.g = w->col[1];
        q.color.b = w->col[2];
        q.color.a = s->alpha[i];
        for (k = 0; k < 8; k++) {
            q.v[0].uv.u = 0.0f;
            q.v[1].uv.u = 1.0f;
            q.v[2].uv.u = 1.0f;
            q.v[3].uv.u = 0.0f;
            u0 = (f32)(k * 0x20) * 0.0078125f;
            u1 = (f32)(k * 0x20 + 0x20) * 0.0078125f;
            q.v[0].uv.v = u0;
            q.v[1].uv.v = u0;
            q.v[2].uv.v = u1;
            q.v[3].uv.v = u1;
            math_world_to_view(&s->pts[i][k], w->view, &tmpx.pos, &zr[0]);
            pc = tmpx.pos;
            math_world_to_view(&s->pts[i][k + 1], w->view, &tmpx.pos, &zr[1]);
            cur = tmpx.pos;
            if (k == 0) {
                fx_strip_quad(out, pc, cur, zr, 0.0f, w->wd);
            } else if (k + 1 == 8) {
                fx_strip_quad(out, pc, cur, zr, w->wd, 0.0f);
            } else {
                fx_strip_quad(out, pc, cur, zr, w->wd, w->wd);
            }
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}

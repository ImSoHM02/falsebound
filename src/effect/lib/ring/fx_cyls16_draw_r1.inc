/* Retargeted from fx_cyls16_draw (same code at other offsets and constants). */
/*
 * Draws the 16 cylinders of fx_cyls16_place: each of the 8 sides is a textured quad between two columns (bottom
 * and top point), the texture spread once round the cylinder (u in eighths, v from 0 to 0.95), all four vertices in
 * the work colour with the cylinder's alpha.
 */
typedef struct FxCyls16DrawWork_fxcyls16drawr1 {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ GameTexBuf* tex;
    /* 0x010 */ u8 pad10[0x438];
    /* 0x448 */ u8 col[3];
} FxCyls16DrawWork_fxcyls16drawr1;

typedef struct FxCyls16Scratch_fxcyls16drawr1 {
    /* 0x000 */ u8 pad0[0x4F58];
    /* 0x4F58 */ Vec pts[10][9][2];
    /* 0x57C8 */ u8 alpha[10];
} FxCyls16Scratch_fxcyls16drawr1;

static void fx_cyls16_draw_r1(FxOrbView* view3d, FxCyls16DrawWork_fxcyls16drawr1* w, FxCyls16Scratch_fxcyls16drawr1* s)
{
    FxQuadT q;
    Vec pts[4];
    f32 depth[2];
    s32 i;
    s32 j;
    GfxOT* ot;
    f32 u1;
    f32 u;

    ot = fn_800A1998();
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 10; i++) {
        q.q.v[0].color.r = w->col[0];
        q.q.v[0].color.g = w->col[1];
        q.q.v[0].color.b = w->col[2];
        q.q.v[0].color.a = s->alpha[i];
        q.q.v[1].color.r = w->col[0];
        q.q.v[1].color.g = w->col[1];
        q.q.v[1].color.b = w->col[2];
        q.q.v[1].color.a = s->alpha[i];
        q.q.v[2].color.r = w->col[0];
        q.q.v[2].color.g = w->col[1];
        q.q.v[2].color.b = w->col[2];
        q.q.v[2].color.a = s->alpha[i];
        q.q.v[3].color.r = w->col[0];
        q.q.v[3].color.g = w->col[1];
        q.q.v[3].color.b = w->col[2];
        q.q.v[3].color.a = s->alpha[i];
        for (j = 0; j < 8; j++) {
            u = (f32)j / 8.0f;
            u1 = u;
            u1 += 0.125f;
            q.q.v[0].uv.u = u;
            q.q.v[0].uv.v = 0.0f;
            q.q.v[1].uv.u = u1;
            q.q.v[1].uv.v = 0.0f;
            q.q.v[2].uv.u = u1;
            q.q.v[2].uv.v = 0.95f;
            q.q.v[3].uv.u = u;
            q.q.v[3].uv.v = 0.95f;
            pts[0] = s->pts[i][j][0];
            pts[1] = s->pts[i][j + 1][0];
            pts[2] = s->pts[i][j + 1][1];
            pts[3] = s->pts[i][j][1];
            math_prim_to_view(pts, view3d->view, &q.q.hdr, depth);
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * depth[0]));
        }
    }
}

/* Same code as fx_fnline_draw, with other field offsets and constants. */
/*
 * Draws the guide line of a funnel (fx_funnel_line placed the nine points): the points are moved to view space,
 * and every segment is drawn as four bands (fx_ribbon_quads; width `width`, 1.05-fold factor flicker_scale on odd
 * frames, outer band factor edge_scale) in two colours. The depth of a segment is the depth of its first point (no
 * larger-of-two test, unlike fx_fnline_draw).
 */
typedef struct FxFnlineDrawN1Work {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ s32 frame;
    /* 0x054 */ u8 pad54[0x8];
    /* 0x05C */ f32 flicker_scale;
    /* 0x060 */ u8 pad60[0xA0];
    /* 0x100 */ f32 width;
    /* 0x104 */ f32 edge_scale;
    /* 0x108 */ u8 pad108[0xC];
    /* 0x114 */ u8 core_color[4];
    /* 0x118 */ u8 edge_color[4];
} FxFnlineDrawN1Work;

typedef struct FxFnlineDrawN1Scratch {
    /* 0x000 */ u8 pad0[0x1338];
    /* 0x1338 */ Vec pt[9];
} FxFnlineDrawN1Scratch;

static void fx_fnline_draw_n1(FxWaveHost230* host, FxFnlineDrawN1Work* w, FxFnlineDrawN1Scratch* s)
{
    FxQuadCP q;
    FxLineOut out;
    f32 depth[9]; /* the loop fills 8; depth[8] is read uninitialised for the last segment (as in the original) */
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec end_a;
    Vec end_b;
    f32 width;
    s32 i;
    s32 m;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 8; i++) {
        math_world_to_view(&s->pt[i], host->view, &dead.pos, &depth[i]);
    }
#ifdef TARGET_PC
    depth[8] = depth[7]; /* PC: the console reads stack garbage here (only a sort key of the last segment) */
#endif
    for (i = 0; i < 8; i++) {
        width = w->width;
        if (w->frame % 2 != 0) {
            width *= w->flicker_scale;
        }
        seg_depth[0] = depth[i];
        seg_depth[1] = depth[i + 1];
        end_b = s->pt[i + 1];
        end_a = s->pt[i];
        fx_ribbon_quads(out.v, &end_a, &end_b, seg_depth, width, width, w->edge_scale);
        for (m = 0; m < 4; m++) {
            switch (m) {
            case 0:
            case 1:
                q.v[0].color.r = w->edge_color[0];
                q.v[0].color.g = w->edge_color[1];
                q.v[0].color.b = w->edge_color[2];
                q.v[0].color.a = w->edge_color[3];
                q.v[1].color.r = w->core_color[0];
                q.v[1].color.g = w->core_color[1];
                q.v[1].color.b = w->core_color[2];
                q.v[1].color.a = w->core_color[3];
                q.v[2].color.r = w->core_color[0];
                q.v[2].color.g = w->core_color[1];
                q.v[2].color.b = w->core_color[2];
                q.v[2].color.a = w->core_color[3];
                q.v[3].color.r = w->edge_color[0];
                q.v[3].color.g = w->edge_color[1];
                q.v[3].color.b = w->edge_color[2];
                q.v[3].color.a = w->edge_color[3];
                break;
            case 2:
            case 3:
                q.v[0].color.r = 0;
                q.v[0].color.g = 0;
                q.v[0].color.b = 0;
                q.v[0].color.a = 0;
                q.v[1].color.r = w->edge_color[0];
                q.v[1].color.g = w->edge_color[1];
                q.v[1].color.b = w->edge_color[2];
                q.v[1].color.a = w->edge_color[3];
                q.v[2].color.r = w->edge_color[0];
                q.v[2].color.g = w->edge_color[1];
                q.v[2].color.b = w->edge_color[2];
                q.v[2].color.a = w->edge_color[3];
                q.v[3].color.r = 0;
                q.v[3].color.g = 0;
                q.v[3].color.b = 0;
                q.v[3].color.a = 0;
                break;
            }
            q.v[0].pos = out.v[m * 4];
            q.v[1].pos = out.v[m * 4 + 1];
            q.v[2].pos = out.v[m * 4 + 2];
            q.v[3].pos = out.v[m * 4 + 3];
            gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}

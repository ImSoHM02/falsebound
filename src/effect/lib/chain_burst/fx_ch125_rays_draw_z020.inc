/* Same code as fx_ch125_rays_draw, with other field offsets and constants. */
/*
 * Draws the rays of b125's second part (fn_127_5AD4; fx_helix64b_draw_r4 on the sphere scratch of fx_sphere32_place):
 * while the sphere runs (sphere_prog > 0), one textured strip from the projected sphere origin to each of its 32
 * points, widths size_a/size_b (1.2 times on odd frames), in the colour ray_col with the sphere's alpha at the origin
 * and 0 at the point. The texture's middle row (v = 0.5) is used. A plain quad prim is set up but never drawn.
 */
typedef struct FxCh125RaysDrawZ020Work {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ GameTexBuf* tex[5];
    /* 0x05C */ u8 pad5C[0xE8];
    /* 0x144 */ s32 frame;
    /* 0x148 */ u8 pad148[0x39A4];
    /* 0x3AEC */ s32 sphere_prog;
    /* 0x3AF0 */ u8 pad3AF0[0x2C];
    /* 0x3B1C */ u8 ray_col[3];
} FxCh125RaysDrawZ020Work;

typedef struct FxCh125RaysDrawZ020Scratch {
    /* 0x0000 */ u8 pad0[0x1B44];
    /* 0x1B44 */ Vec sph_org;
    /* 0x1B50 */ Vec sph_pts[32];
    /* 0x1CD0 */ u8 pad1CD0[0x4];
    /* 0x1CD4 */ u8 sph_alpha;
    /* 0x1CD5 */ u8 pad1CD5[0x3];
    /* 0x1CD8 */ f32 size_a;
    /* 0x1CDC */ f32 size_b;
} FxCh125RaysDrawZ020Scratch;

static void fx_ch125_rays_draw_z020(FxWaveCtl* host, FxCh125RaysDrawZ020Work* w, FxCh125RaysDrawZ020Scratch* s)
{
    FxQuadT q;
    FxQuadCP plain;
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 seg_depth[2];
    Vec seg_view[2];
    f32 width_a;
    f32 width_b;
    GfxOT* ot;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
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
    plain.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    plain.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    plain.hdr.count_m1 = 3;
    plain.hdr.tex_layers = 0;
    plain.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    plain.hdr.next = NULL;
    prim_set_mtx(&plain.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex[0], 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.5f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.5f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 0.5f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 0.5f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_blend_mode(&plain.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    if (w->sphere_prog > 0) {
        width_a = s->size_a;
        width_b = s->size_b;
        if (w->frame % 2 != 0) {
            width_a *= 1.2f;
            width_b *= 1.2f;
        }
        math_world_to_view(&s->sph_org, host->view, &dead.pos, &seg_depth[0]);
        seg_view[0] = dead.pos;
        for (k = 0; k < 32; k++) {
            cr = w->ray_col[0];
            cg = w->ray_col[1];
            cb = w->ray_col[2];
            ca = s->sph_alpha;
            q.q.v[0].color.r = cr;
            q.q.v[0].color.g = cg;
            q.q.v[0].color.b = cb;
            q.q.v[0].color.a = ca;
            q.q.v[1].color.r = cr;
            q.q.v[1].color.g = cg;
            q.q.v[1].color.b = cb;
            q.q.v[1].color.a = ca;
            q.q.v[2].color.r = cr;
            q.q.v[2].color.g = cg;
            q.q.v[2].color.b = cb;
            q.q.v[2].color.a = 0;
            q.q.v[3].color.r = cr;
            q.q.v[3].color.g = cg;
            q.q.v[3].color.b = cb;
            q.q.v[3].color.a = 0;
            math_world_to_view(&s->sph_pts[k], host->view, &dead.pos, &seg_depth[1]);
            seg_view[1] = dead.pos;
            fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width_a, width_b);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
        }
    }
}

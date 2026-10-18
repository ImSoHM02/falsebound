/* Retargeted from fx_ch125_rays_draw (same code at other offsets and constants). */
/*
 * Draws the rays of b125's second part (fn_127_5AD4; fx_helix64b_draw_r4 on the sphere scratch of fx_sphere32_place):
 * while the sphere runs (sphere_prog > 0), one textured strip from the projected sphere origin to each of its 32
 * points, widths size_a/size_b (1.2 times on odd frames), in the colour ray_col with the sphere's alpha at the origin
 * and 0 at the point; the texture's middle row (v = 0.5) is used. A plain quad prim is set up but never drawn.
 */
typedef struct FxCh125Work_fxch125raysdrawz020 {
    /* 0x000 */ u8 pad0[0x48];
    /* 0x048 */ GameTexBuf* tex[5];
    /* 0x05C */ u8 pad5C[0xE8];
    /* 0x144 */ s32 frame;
    /* 0x148 */ u8 pad148[0x39A4];
    /* 0x3AEC */ s32 sphere_prog;
    /* 0x3AF0 */ u8 pad3AF0[0x2C];
    /* 0x3B1C */ u8 ray_col[3];
} FxCh125Work_fxch125raysdrawz020;

typedef struct FxCh125Scratch_fxch125raysdrawz020 {
    /* 0x0000 */ u8 pad0[0x1B44];
    /* 0x1B44 */ Vec sph_org;
    /* 0x1B50 */ Vec sph_pts[32];
    /* 0x1CD0 */ u8 pad1CD0[0x4];
    /* 0x1CD4 */ u8 sph_alpha;
    /* 0x1CD5 */ u8 pad1CD5[0x3];
    /* 0x1CD8 */ f32 size_a;
    /* 0x1CDC */ f32 size_b;
} FxCh125Scratch_fxch125raysdrawz020;

static void fx_ch125_rays_draw_z020(FxWaveCtl* host, FxCh125Work_fxch125raysdrawz020* w, FxCh125Scratch_fxch125raysdrawz020* s)
{
    FxQuadT q;
    FxQuadCP p3;
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 zr[2];
    Vec vp;
    Vec pc;
    Vec cur;
    Vec a;
    Vec b;
    Vec out[4];
    f32 wa;
    f32 wb;
    s32 k;
    GfxOT* ot;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    ot = fn_800A1998();
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = 0x886;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = 0x78;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = 0x9DB9DB9DB9DBull;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    p3.hdr.flags = 0x86;
    p3.hdr.tag = 0x58;
    p3.hdr.count_m1 = 3;
    p3.hdr.tex_layers = 0;
    p3.hdr.vtx_prog = 0x9B9B9B9Bull;
    p3.hdr.next = NULL;
    prim_set_mtx(&p3.hdr, 1);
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
    prim_set_blend_mode(&p3.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    if (w->sphere_prog > 0) {
        wa = s->size_a;
        wb = s->size_b;
        if (w->frame % 2 != 0) {
            wa *= 1.2f;
            wb *= 1.2f;
        }
        math_world_to_view(&s->sph_org, host->view, &dead.pos, &zr[0]);
        vp = dead.pos;
        pc = vp;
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
            math_world_to_view(&s->sph_pts[k], host->view, &dead.pos, &zr[1]);
            cur = dead.pos;
            b = dead.pos;
            a = vp;
            fx_strip_quad(out, a, b, zr, wa, wb);
            q.q.v[0].pos = out[0];
            q.q.v[1].pos = out[1];
            q.q.v[2].pos = out[2];
            q.q.v[3].pos = out[3];
            gfx_submit(&q.q.hdr, ot, (u32)(4.0f * zr[0]));
        }
    }
}

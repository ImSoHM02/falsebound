/* z110's copy of fx_orbit64e_draw_slf: 32 streams of 7 points (six strips each) at the z110 offsets. */
typedef struct FxOrbitWork_z110 {
    /* 0x000 */ GameTexBuf* tex[3];
    /* 0x00C */ u8 padc[0x3C - 0xC];
    /* 0x03C */ Vec path[6];
    /* 0x084 */ u8 pad84[0x2B0 - 0x84];
    /* 0x2B0 */ f32 width;
    /* 0x2B4 */ u8 col[4];
} FxOrbitWork_z110;

typedef struct FxOrbitScratch_z110 {
    /* 0x000 */ u8 pad0[0x84];
    /* 0x084 */ Vec pts[32][7];
    /* 0xB04 */ f32 size[32][7];
    /* 0xE84 */ u8 alpha[32];
} FxOrbitScratch_z110;

static void fx_orbit64e_draw_z110(FxOrb64Ctl* host, FxOrbitWork_z110* w, FxOrbitScratch_z110* s)
{
    FxQuad1C q;
    GfxPrim dead;
    GfxOT* ot;
    f32 zr[2];
    Vec vp;
    FxProjSlot tmpx;
    Vec out[4];
    f32 u0;
    f32 u1;
    s32 i;
    s32 k;
    s32 t;
    s16 off;
    Vec pv[2];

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
    for (i = 0; i < 32; i++) {
        for (t = 0; t < host->nb; t++) {
            q.color.r = w->col[0];
            q.color.g = w->col[1];
            q.color.b = w->col[2];
            q.color.a = s->alpha[i];
            off = 0;
            for (k = 0; k < 6; k++) {
                PSVECAdd(&w->path[t], &s->pts[i][k], &pv[0]);
                PSVECAdd(&w->path[t], &s->pts[i][k + 1], &pv[1]);
                q.v[0].uv.u = 0.0f;
                q.v[1].uv.u = 1.0f;
                q.v[2].uv.u = 1.0f;
                q.v[3].uv.u = 0.0f;
                u0 = (f32)off * 0.0078125f;
                u1 = (f32)(off + 0x20) * 0.0078125f;
                q.v[0].uv.v = u0;
                q.v[1].uv.v = u0;
                q.v[2].uv.v = u1;
                q.v[3].uv.v = u1;
                math_world_to_view(&pv[0], host->view, &tmpx.pos, &zr[0]);
                pv[0] = tmpx.pos;
                math_world_to_view(&pv[1], host->view, &tmpx.pos, &zr[1]);
                pv[1] = tmpx.pos;
                fx_strip_quad(out, pv[0], pv[1], zr, w->width, w->width);
                q.v[0].pos = out[0];
                q.v[1].pos = out[1];
                q.v[2].pos = out[2];
                q.v[3].pos = out[3];
                gfx_submit(&q.hdr, ot, (u32)(4.0f * zr[0]));
                off += 0x20;
            }
        }
    }
}

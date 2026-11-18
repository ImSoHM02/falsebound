/*
 * Draws the three rings of fx_rings3_place (z030 family): for every point whose progress is inside (0, 0x4000) each
 * ring draws one textured square at the point's view-space position, turned by an angle that depends on the point's
 * number (rings 0 and 1 add their own spin), of the ring's own colour and alpha. The third ring skips points with
 * alpha 0 and scales its colour by the alpha over the ring's maximum, like the second layer of fx_orbs3_draw.
 */
typedef struct FxRings3DrawCfg {
    /* 0x00 */ f32 amp;
    /* 0x04 */ f32 base;
    /* 0x08 */ f32 spin;
    /* 0x0C */ f32 amp2;
    /* 0x10 */ f32 base2;
    /* 0x14 */ u8 col[4];
    /* 0x18 */ u8 pad18[4];
} FxRings3DrawCfg;

typedef struct FxRings3DrawWork {
    /* 0x000 */ u8 pad0[8];
    /* 0x008 */ GameTexBuf* tex0;
    /* 0x00C */ GameTexBuf* tex1;
    /* 0x010 */ u8 pad10[0x154 - 0x10];
    /* 0x154 */ s32 prog[16];
    /* 0x194 */ u8 pad194[0x1D8 - 0x194];
    /* 0x1D8 */ FxRings3DrawCfg cfg[3];
} FxRings3DrawWork;

typedef struct FxRings3DrawOut {
    /* 0x000 */ Vec pos[16];
    /* 0x0C0 */ f32 scale[16];
    /* 0x100 */ u8 alpha[16];
} FxRings3DrawOut;

typedef struct FxRings3DrawScratch {
    /* 0x000 */ u8 pad0[0x128];
    /* 0x128 */ FxRings3DrawOut out[3];
} FxRings3DrawScratch;

static void fx_rings3_draw(FxOrbView* view3d, FxRings3DrawWork* w, FxRings3DrawScratch* s)
{
    FxQuad1C q;
    FxQuad1C q2;
    FxQuad1C q3;
    FxProjSlot vpx;
    GfxPrim dead;
    Vec pos_a;
    Vec pos_b;
    Vec pos_c;
    f32 depth;
    s32 i;
    s32 j = 7;
    s32 turn;
    s32 ang;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 cr;
    f32 pt_size;
    f32 off_a;
    f32 off_b;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    q2.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q2.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q2.hdr.count_m1 = 3;
    q2.hdr.tex_layers = 0;
    q2.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q2.hdr.next = NULL;
    prim_set_mtx(&q2.hdr, 1);
    q3.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q3.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q3.hdr.count_m1 = 3;
    q3.hdr.tex_layers = 0;
    q3.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q3.hdr.next = NULL;
    prim_set_mtx(&q3.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex0, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_tex_keep_mode(&q2.hdr, w->tex1, 0);
    q2.v[0].uv.u = 0.0f;
    q2.v[0].uv.v = 0.0f;
    q2.v[1].uv.u = 1.0f;
    q2.v[1].uv.v = 0.0f;
    q2.v[2].uv.u = 1.0f;
    q2.v[2].uv.v = 1.0f;
    q2.v[3].uv.u = 0.0f;
    q2.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q2.hdr, 1);
    prim_set_tex_keep_mode(&q3.hdr, w->tex0, 0);
    q3.v[0].uv.u = 0.0f;
    q3.v[0].uv.v = 0.0f;
    q3.v[1].uv.u = 1.0f;
    q3.v[1].uv.v = 0.0f;
    q3.v[2].uv.u = 1.0f;
    q3.v[2].uv.v = 1.0f;
    q3.v[3].uv.u = 0.0f;
    q3.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q3.hdr, 2);
    prim_set_flag_bits(&q.hdr, 0x40000);
    prim_set_flag_bits(&q2.hdr, 0x40000);
    prim_set_flag_bits(&q3.hdr, 0x40000);
    for (i = 0; i < 16; i++) {
        if (w->prog[i] > 0 && w->prog[i] < 0x4000) {
            turn = j * 0x9580 + j % 5 * 0x1383;
            cr = w->cfg[0].col[0];
            cg = w->cfg[0].col[1];
            cb = w->cfg[0].col[2];
            ca = s->out[0].alpha[i];
            q.color.r = cr;
            q.color.g = cg;
            q.color.b = cb;
            q.color.a = ca;
            math_world_to_view(&s->out[0].pos[i], view3d->view, &vpx.pos, &depth);
            pos_a = vpx.pos;
            ang = (s32)((f32)turn + w->cfg[0].spin);
            pt_size = s->out[0].scale[i];
            off_a = pt_size * math_sin(ang - 0x2000);
            off_b = pt_size * math_sin(ang + 0x2000);
            q.v[0].pos = pos_a;
            q.v[1].pos = pos_a;
            q.v[2].pos = pos_a;
            q.v[3].pos = pos_a;
            q.v[0].pos.x = q.v[0].pos.x + off_a;
            q.v[0].pos.y = q.v[0].pos.y + off_b;
            q.v[1].pos.x = q.v[1].pos.x - off_b;
            q.v[1].pos.y = q.v[1].pos.y + off_a;
            q.v[2].pos.x = q.v[2].pos.x - off_a;
            q.v[2].pos.y = q.v[2].pos.y - off_b;
            q.v[3].pos.x = q.v[3].pos.x + off_b;
            q.v[3].pos.y = q.v[3].pos.y - off_a;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));

            cr = w->cfg[1].col[0];
            cg = w->cfg[1].col[1];
            cb = w->cfg[1].col[2];
            ca = s->out[1].alpha[i];
            q2.color.r = cr;
            q2.color.g = cg;
            q2.color.b = cb;
            q2.color.a = ca;
            math_world_to_view(&s->out[1].pos[i], view3d->view, &vpx.pos, &depth);
            pos_b = vpx.pos;
            ang = (s32)((f32)turn + w->cfg[1].spin);
            pt_size = s->out[1].scale[i];
            off_a = pt_size * math_sin(ang - 0x2000);
            off_b = pt_size * math_sin(ang + 0x2000);
            q2.v[0].pos = pos_b;
            q2.v[1].pos = pos_b;
            q2.v[2].pos = pos_b;
            q2.v[3].pos = pos_b;
            q2.v[0].pos.x = q2.v[0].pos.x + off_a;
            q2.v[0].pos.y = q2.v[0].pos.y + off_b;
            q2.v[1].pos.x = q2.v[1].pos.x - off_b;
            q2.v[1].pos.y = q2.v[1].pos.y + off_a;
            q2.v[2].pos.x = q2.v[2].pos.x - off_a;
            q2.v[2].pos.y = q2.v[2].pos.y - off_b;
            q2.v[3].pos.x = q2.v[3].pos.x + off_b;
            q2.v[3].pos.y = q2.v[3].pos.y - off_a;
            gfx_submit(&q2.hdr, ot, (u32)(4.0f * depth));

            ca = s->out[2].alpha[i];
            if (ca != 0) {
                cr = FX_DIV(w->cfg[2].col[0] * s->out[2].alpha[i], w->cfg[2].col[3]);
                cg = FX_DIV(w->cfg[2].col[1] * s->out[2].alpha[i], w->cfg[2].col[3]);
                cb = FX_DIV(w->cfg[2].col[2] * s->out[2].alpha[i], w->cfg[2].col[3]);
                q3.color.a = ca;
                q3.color.r = cr;
                q3.color.g = cg;
                q3.color.b = cb;
                math_world_to_view(&s->out[2].pos[i], view3d->view, &vpx.pos, &depth);
                pos_c = vpx.pos;
                pt_size = s->out[2].scale[i];
                off_a = pt_size * math_sin(turn - 0x2000);
                off_b = pt_size * math_sin(turn + 0x2000);
                q3.v[0].pos = pos_c;
                q3.v[1].pos = pos_c;
                q3.v[2].pos = pos_c;
                q3.v[3].pos = pos_c;
                q3.v[0].pos.x = q3.v[0].pos.x + off_a;
                q3.v[0].pos.y = q3.v[0].pos.y + off_b;
                q3.v[1].pos.x = q3.v[1].pos.x - off_b;
                q3.v[1].pos.y = q3.v[1].pos.y + off_a;
                q3.v[2].pos.x = q3.v[2].pos.x - off_a;
                q3.v[2].pos.y = q3.v[2].pos.y - off_b;
                q3.v[3].pos.x = q3.v[3].pos.x + off_b;
                q3.v[3].pos.y = q3.v[3].pos.y - off_a;
                gfx_submit(&q3.hdr, ot, (u32)(4.0f * depth));
            }
        }
        j++;
    }
}

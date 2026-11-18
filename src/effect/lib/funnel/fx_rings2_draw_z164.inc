/*
 * fx_rings2_draw for the work layout of the Ra path funnel (z164, z182; view matrix at +0xA4), with the first
 * fan's depth bias 10 instead of 0.
 */
typedef struct FxRings2DrawWork_z164 {
    /* 0x000 */ u8 pad0[0xA4];
    /* 0x0A4 */ Mtx view;
    /* 0x0D4 */ u8 padD4[0x104 - 0xD4];
    /* 0x104 */ f32 k[2][2];
    /* 0x114 */ u8 centre_color[3];
    /* 0x117 */ u8 pad117;
    /* 0x118 */ u8 rim_color[3];
} FxRings2DrawWork_z164;
static void fx_rings2_draw_z164(void* unused, FxRings2DrawWork_z164* w, FxFnRingsScratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    f32 bias;
    s32 j;
    s32 m;
    s32 i;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.flags = GFX_PRIM_POINTS;
    dead.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (j = 0; j < 2; j++) {
        math_world_to_view(&s->stage[j], w->view, &vpx.pos, &depth);
        if (j == 0) {
            bias = 10.0f;
        } else {
            bias = 3.0f * w->k[j][1];
        }
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->centre_color[0];
                q.v[0].color.g = w->centre_color[1];
                q.v[0].color.b = w->centre_color[2];
                q.v[0].color.a = s->alpha[0][j];
                q.v[1].color.r = w->rim_color[0];
                q.v[1].color.g = w->rim_color[1];
                q.v[1].color.b = w->rim_color[2];
                q.v[1].color.a = s->alpha[1][j];
                q.v[2].color.r = w->rim_color[0];
                q.v[2].color.g = w->rim_color[1];
                q.v[2].color.b = w->rim_color[2];
                q.v[2].color.a = s->alpha[1][j];
                q.v[3].color.r = w->rim_color[0];
                q.v[3].color.g = w->rim_color[1];
                q.v[3].color.b = w->rim_color[2];
                q.v[3].color.a = s->alpha[1][j];
                for (i = 0; i < 16; i += 2) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[1].pos.x += s->sin_tab[j][0][i];
                    q.v[1].pos.y += s->cos_tab[j][0][i];
                    q.v[2].pos.x += s->sin_tab[j][0][i + 1];
                    q.v[2].pos.y += s->cos_tab[j][0][i + 1];
                    q.v[3].pos.x += s->sin_tab[j][0][i + 2];
                    q.v[3].pos.y += s->cos_tab[j][0][i + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            } else {
                q.v[0].color.r = w->rim_color[0];
                q.v[0].color.g = w->rim_color[1];
                q.v[0].color.b = w->rim_color[2];
                q.v[0].color.a = s->alpha[1][j];
                q.v[1].color.r = w->rim_color[0];
                q.v[1].color.g = w->rim_color[1];
                q.v[1].color.b = w->rim_color[2];
                q.v[1].color.a = s->alpha[1][j];
                q.v[2].color.r = w->rim_color[0];
                q.v[2].color.g = w->rim_color[1];
                q.v[2].color.b = w->rim_color[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->rim_color[0];
                q.v[3].color.g = w->rim_color[1];
                q.v[3].color.b = w->rim_color[2];
                q.v[3].color.a = 0;
                for (i = 0; i < 16; i++) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[0].pos.x += s->sin_tab[j][0][i];
                    q.v[0].pos.y += s->cos_tab[j][0][i];
                    q.v[1].pos.x += s->sin_tab[j][0][i + 1];
                    q.v[1].pos.y += s->cos_tab[j][0][i + 1];
                    q.v[2].pos.x += s->sin_tab[j][1][i + 1];
                    q.v[2].pos.y += s->cos_tab[j][1][i + 1];
                    q.v[3].pos.x += s->sin_tab[j][1][i];
                    q.v[3].pos.y += s->cos_tab[j][1][i];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            }
        }
    }
}

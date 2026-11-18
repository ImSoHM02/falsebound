/* Same code as fx_fnfl_rings_draw, with other field offsets and constants. */
/*
 * Draws the two fans of the funnel-and-flare effect's rings (fx_funnel_rings2_r2 placed the tables) with the view
 * matrix kept in the work area (+0x14). As fx_rings2_draw (b000's funnel) but only the first fan is drawn while
 * the effect still moves along its path (idx + 1 < npts from stage 5), and the second fan's depth is reduced by
 * its second radius itself (not three times it).
 */
typedef struct FxFnflRingsDrawN1Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Mtx view;
    /* 0x044 */ u8 pad44[0x4];
    /* 0x048 */ s32 stage;
    /* 0x04C */ u8 pad4C[0x98];
    /* 0x0E4 */ s32 idx;
    /* 0x0E8 */ s32 npts;
    /* 0x0EC */ u8 padEC[0x44];
    /* 0x130 */ f32 k[2][2];
    /* 0x140 */ u8 centre_color[4];
    /* 0x144 */ u8 rim_color[4];
} FxFnflRingsDrawN1Work;

typedef struct FxFnflRingsDrawN1Scratch {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ Vec stage[2];
    /* 0x034 */ f32 sin_tab[2][2][17];
    /* 0x144 */ f32 cos_tab[2][2][17];
    /* 0x254 */ u8 alpha[2][2];
} FxFnflRingsDrawN1Scratch;

static void fx_fnfl_rings_draw_n1(void* unused, FxFnflRingsDrawN1Work* w, FxFnflRingsDrawN1Scratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    s32 cnt;
    s32 j;
    s32 m;
    s32 i;
    GfxOT* ot;
    s32 bias;

    cnt = 2;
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
    if (w->idx + 1 < w->npts && w->stage >= 5) {
        cnt = 1;
    }
    for (j = 0; j < cnt; j++) {
        math_world_to_view(&s->stage[j], w->view, &vpx.pos, &depth);
        if (j == 0) {
            bias = 0;
        } else {
            bias = (s32)w->k[j][1] * 2;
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
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - (f32)bias)));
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
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - (f32)bias)));
                }
            }
        }
    }
}

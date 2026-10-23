/* Retargeted from fx_fnfl_rings_draw (same code at other offsets and constants). */
/*
 * Draws the two fans of the funnel-and-flare effect's rings (fx_funnel_rings2_r2 placed the tables) with the view
 * matrix kept in the work area (+0x14); as fx_rings2_draw (b000's funnel) but only the first fan is drawn while
 * the effect still moves along its path (idx + 1 < npts from stage 5), and the second fan's depth is reduced by
 * its second radius itself (not three times it).
 */
typedef struct FxFnFlWork_fxfnflringsdrawn1 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Mtx view;
    /* 0x044 */ u8 pad44[0x4];
    /* 0x048 */ s32 stage;
    /* 0x04C */ u8 pad4C[0x98];
    /* 0x0E4 */ s32 idx;
    /* 0x0E8 */ s32 npts;
    /* 0x0EC */ u8 padEC[0x44];
    /* 0x130 */ f32 k[2][2];
    /* 0x140 */ u8 ca[4];
    /* 0x144 */ u8 cb[4];
} FxFnFlWork_fxfnflringsdrawn1;

typedef struct FxFnFlRingsScratch_fxfnflringsdrawn1 {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ Vec stage[2];
    /* 0x034 */ f32 sin_tab[2][2][17];
    /* 0x144 */ f32 cos_tab[2][2][17];
    /* 0x254 */ u8 alpha[2][2];
} FxFnFlRingsScratch_fxfnflringsdrawn1;

static void fx_fnfl_rings_draw_n1(void* unused, FxFnFlWork_fxfnflringsdrawn1* w, FxFnFlRingsScratch_fxfnflringsdrawn1* s)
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
    ot = fn_800A1998();
    dead.flags = 0;
    dead.tag = 0x28;
    dead.count_m1 = 0;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    prim_set_mtx(&dead, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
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
                q.v[0].color.r = w->ca[0];
                q.v[0].color.g = w->ca[1];
                q.v[0].color.b = w->ca[2];
                q.v[0].color.a = s->alpha[0][j];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = s->alpha[1][j];
                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = s->alpha[1][j];
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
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
                q.v[0].color.r = w->cb[0];
                q.v[0].color.g = w->cb[1];
                q.v[0].color.b = w->cb[2];
                q.v[0].color.a = s->alpha[1][j];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = s->alpha[1][j];
                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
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

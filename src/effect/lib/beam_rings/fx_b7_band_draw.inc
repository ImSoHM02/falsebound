/*
 * Draws the bands of part A of the b007 family round each band origin while its progress is inside (0, 0x4000): four
 * passes of 32 quads. The first two join the innermost row to rows 1 and 2 (inner corners in colour bc0, outer in bc1),
 * the last two join rows 1 and 2 to rows 3 and 4 in colour bc1 fading to alpha 0.
 */
static void fx_b7_band_draw(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    s32 e;
    s32 j;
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
    for (e = 0; e < 10; e++) {
        if (w->prog3[e] > 0 && w->prog3[e] < 0x4000) {
            math_world_to_view(&w->org3[e], ctl->view, &vpx.pos, &depth);
            for (j = 0; j < 4; j++) {
                if (j < 2) {
                    q.v[0].color.r = w->bc0.c[0];
                    q.v[0].color.g = w->bc0.c[1];
                    q.v[0].color.b = w->bc0.c[2];
                    q.v[0].color.a = s->balpha[0][e];
                    q.v[1].color.r = w->bc0.c[0];
                    q.v[1].color.g = w->bc0.c[1];
                    q.v[1].color.b = w->bc0.c[2];
                    q.v[1].color.a = s->balpha[0][e];
                    q.v[2].color.r = w->bc1.c[0];
                    q.v[2].color.g = w->bc1.c[1];
                    q.v[2].color.b = w->bc1.c[2];
                    q.v[2].color.a = s->balpha[1][e];
                    q.v[3].color.r = w->bc1.c[0];
                    q.v[3].color.g = w->bc1.c[1];
                    q.v[3].color.b = w->bc1.c[2];
                    q.v[3].color.a = s->balpha[1][e];
                    for (i = 0; i < 32; i++) {
                        q.v[0].pos = vpx.pos;
                        q.v[1].pos = vpx.pos;
                        q.v[2].pos = vpx.pos;
                        q.v[3].pos = vpx.pos;
                        q.v[0].pos.x += s->bsn[e][0][i];
                        q.v[0].pos.y += s->bcs[e][0][i];
                        q.v[1].pos.x += s->bsn[e][0][i + 1];
                        q.v[1].pos.y += s->bcs[e][0][i + 1];
                        q.v[2].pos.x += s->bsn[e][j + 1][i + 1];
                        q.v[2].pos.y += s->bcs[e][j + 1][i + 1];
                        q.v[3].pos.x += s->bsn[e][j + 1][i];
                        q.v[3].pos.y += s->bcs[e][j + 1][i];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
                    }
                } else {
                    q.v[0].color.r = w->bc1.c[0];
                    q.v[0].color.g = w->bc1.c[1];
                    q.v[0].color.b = w->bc1.c[2];
                    q.v[0].color.a = s->balpha[1][e];
                    q.v[1].color.r = w->bc1.c[0];
                    q.v[1].color.g = w->bc1.c[1];
                    q.v[1].color.b = w->bc1.c[2];
                    q.v[1].color.a = s->balpha[1][e];
                    q.v[2].color.r = w->bc1.c[0];
                    q.v[2].color.g = w->bc1.c[1];
                    q.v[2].color.b = w->bc1.c[2];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->bc1.c[0];
                    q.v[3].color.g = w->bc1.c[1];
                    q.v[3].color.b = w->bc1.c[2];
                    q.v[3].color.a = 0;
                    for (i = 0; i < 32; i++) {
                        q.v[0].pos = vpx.pos;
                        q.v[1].pos = vpx.pos;
                        q.v[2].pos = vpx.pos;
                        q.v[3].pos = vpx.pos;
                        q.v[0].pos.x += s->bsn[e][j - 1][i];
                        q.v[0].pos.y += s->bcs[e][j - 1][i];
                        q.v[1].pos.x += s->bsn[e][j - 1][i + 1];
                        q.v[1].pos.y += s->bcs[e][j - 1][i + 1];
                        q.v[2].pos.x += s->bsn[e][j + 1][i + 1];
                        q.v[2].pos.y += s->bcs[e][j + 1][i + 1];
                        q.v[3].pos.x += s->bsn[e][j + 1][i];
                        q.v[3].pos.y += s->bcs[e][j + 1][i];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth));
                    }
                }
            }
        }
    }
}

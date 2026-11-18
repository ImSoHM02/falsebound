/*
 * fx_discs10_draw_slf for the 12 discs of effect z271: every disc whose progress is inside (0, 0x4000) is drawn once
 * around every target point (the disc offsets are relative), circles of 12 segments.
 */
static void fx_discs12_draw_slf271(FxOrb64Ctl* host, FxSlf271DiscsWork* w, FxSlf271DiscsScratch* s)
{
    FxQuadCP q;
    FxPrim1 dead;
    f32 depth[2];
    f32 bias;
    s32 j;
    s32 m;
    s32 i;
    s32 tgt;
    Vec disc_ctr;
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
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (j = 0; j < 12; j++) {
        if (w->prog[j] > 0 && w->prog[j] < 0x4000) {
        for (tgt = 0; tgt < host->nb; tgt++) {
        PSVECAdd(&w->path[tgt], &w->org[j], &disc_ctr);
        math_world_to_view(&disc_ctr, host->view, &dead.pos, depth);
        bias = 2.0f * s->zr[j];
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->col_a[0];
                q.v[0].color.g = w->col_a[1];
                q.v[0].color.b = w->col_a[2];
                q.v[0].color.a = s->alpha_a[j];
                q.v[1].color.r = w->col_b[0];
                q.v[1].color.g = w->col_b[1];
                q.v[1].color.b = w->col_b[2];
                q.v[1].color.a = s->alpha_b[j];
                q.v[2].color.r = w->col_b[0];
                q.v[2].color.g = w->col_b[1];
                q.v[2].color.b = w->col_b[2];
                q.v[2].color.a = s->alpha_b[j];
                q.v[3].color.r = w->col_b[0];
                q.v[3].color.g = w->col_b[1];
                q.v[3].color.b = w->col_b[2];
                q.v[3].color.a = s->alpha_b[j];
                for (i = 0; i < 12; i += 2) {
                    q.v[0].pos = dead.pos;
                    q.v[1].pos = dead.pos;
                    q.v[2].pos = dead.pos;
                    q.v[3].pos = dead.pos;
                    q.v[1].pos.x += s->sin_t[j][0][i];
                    q.v[1].pos.y += s->cos_t[j][0][i];
                    q.v[2].pos.x += s->sin_t[j][0][i + 1];
                    q.v[2].pos.y += s->cos_t[j][0][i + 1];
                    q.v[3].pos.x += s->sin_t[j][0][i + 2];
                    q.v[3].pos.y += s->cos_t[j][0][i + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth[0] - bias)));
                }
            } else {
                q.v[0].color.r = w->col_b[0];
                q.v[0].color.g = w->col_b[1];
                q.v[0].color.b = w->col_b[2];
                q.v[0].color.a = s->alpha_b[j];
                q.v[1].color.r = w->col_b[0];
                q.v[1].color.g = w->col_b[1];
                q.v[1].color.b = w->col_b[2];
                q.v[1].color.a = s->alpha_b[j];
                q.v[2].color.r = w->col_b[0];
                q.v[2].color.g = w->col_b[1];
                q.v[2].color.b = w->col_b[2];
                q.v[2].color.a = 0;
                q.v[3].color.r = w->col_b[0];
                q.v[3].color.g = w->col_b[1];
                q.v[3].color.b = w->col_b[2];
                q.v[3].color.a = 0;
                for (i = 0; i < 12; i++) {
                    q.v[0].pos = dead.pos;
                    q.v[1].pos = dead.pos;
                    q.v[2].pos = dead.pos;
                    q.v[3].pos = dead.pos;
                    q.v[0].pos.x += s->sin_t[j][0][i];
                    q.v[0].pos.y += s->cos_t[j][0][i];
                    q.v[1].pos.x += s->sin_t[j][0][i + 1];
                    q.v[1].pos.y += s->cos_t[j][0][i + 1];
                    q.v[2].pos.x += s->sin_t[j][1][i + 1];
                    q.v[2].pos.y += s->cos_t[j][1][i + 1];
                    q.v[3].pos.x += s->sin_t[j][1][i];
                    q.v[3].pos.y += s->cos_t[j][1][i];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth[0] - bias)));
                }
            }
        }
    }
        }
    }
}

/*
 * Draws the 16 small discs of fx_discs16_place: each disc origin is moved to view space; the first circle is
 * drawn as eight quads (the origin in colour A, the rim in colour B), the ring between the two circles as
 * sixteen quads (colour B inside, nothing outside); the colours carry the disc's own alphas. The depth is
 * reduced by twice the second circle's radius.
 */
typedef struct FxDiscs16DrawWork {
    /* 0x000 */ u8 pad0[0x4AC];
    /* 0x4AC */ Vec org[16];
    /* 0x56C */ u8 pad56c[0x63C - 0x56C];
    /* 0x63C */ u8 ca[3];
    /* 0x63F */ u8 pad63f;
    /* 0x640 */ u8 cb[3];
} FxDiscs16DrawWork;

static void fx_discs16_draw(FxWaveHost230* host, FxDiscs16DrawWork* w, FxDiscs16Scratch* s)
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
    for (j = 0; j < 16; j++) {
        math_world_to_view(&w->org[j], host->view, &vpx.pos, &depth);
        bias = 2.0f * s->zr[j];
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                q.v[0].color.r = w->ca[0];
                q.v[0].color.g = w->ca[1];
                q.v[0].color.b = w->ca[2];
                q.v[0].color.a = s->alpha_a[j];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = s->alpha_b[j];
                q.v[2].color.r = w->cb[0];
                q.v[2].color.g = w->cb[1];
                q.v[2].color.b = w->cb[2];
                q.v[2].color.a = s->alpha_b[j];
                q.v[3].color.r = w->cb[0];
                q.v[3].color.g = w->cb[1];
                q.v[3].color.b = w->cb[2];
                q.v[3].color.a = s->alpha_b[j];
                for (i = 0; i < 16; i += 2) {
                    q.v[0].pos = vpx.pos;
                    q.v[1].pos = vpx.pos;
                    q.v[2].pos = vpx.pos;
                    q.v[3].pos = vpx.pos;
                    q.v[1].pos.x += s->sin_t[j][0][i];
                    q.v[1].pos.y += s->cos_t[j][0][i];
                    q.v[2].pos.x += s->sin_t[j][0][i + 1];
                    q.v[2].pos.y += s->cos_t[j][0][i + 1];
                    q.v[3].pos.x += s->sin_t[j][0][i + 2];
                    q.v[3].pos.y += s->cos_t[j][0][i + 2];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            } else {
                q.v[0].color.r = w->cb[0];
                q.v[0].color.g = w->cb[1];
                q.v[0].color.b = w->cb[2];
                q.v[0].color.a = s->alpha_b[j];
                q.v[1].color.r = w->cb[0];
                q.v[1].color.g = w->cb[1];
                q.v[1].color.b = w->cb[2];
                q.v[1].color.a = s->alpha_b[j];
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
                    q.v[0].pos.x += s->sin_t[j][0][i];
                    q.v[0].pos.y += s->cos_t[j][0][i];
                    q.v[1].pos.x += s->sin_t[j][0][i + 1];
                    q.v[1].pos.y += s->cos_t[j][0][i + 1];
                    q.v[2].pos.x += s->sin_t[j][1][i + 1];
                    q.v[2].pos.y += s->cos_t[j][1][i + 1];
                    q.v[3].pos.x += s->sin_t[j][1][i];
                    q.v[3].pos.y += s->cos_t[j][1][i];
                    gfx_submit(&q.hdr, ot, (u32)(4.0f * (depth - bias)));
                }
            }
        }
    }
}

/* Retargeted from fx_disc_draw_r1 (same code at other offsets and constants). */
/* Retargeted from fx_disc_draw (same code at other offsets and constants). */
/*
 * Draws the glowing disc of the b027 family: a fan of eight quads from the projected centre to a circle of 16
 * corners (colour A in the centre, colour B at the rim) and a ring of sixteen quads from that circle to a
 * second one (colour B fading to transparent). The circles are the scratch's two 17-point tables (x offsets
 * then y offsets); the sort depth is 0. `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxDiscDrawWork_fxdiscdrawr1_fxdiscdrawn1 {
    /* 0x000 */ u8 pad0[0x9C];
    /* 0x09C */ Mtx view;
    /* 0x0CC */ u8 padCC[0xDC - 0xCC];
    /* 0x0DC */ Vec pos;
    /* 0x0E8 */ u8 padE8[0x100 - 0xE8];
    /* 0x100 */ u8 ca[4];
    /* 0x104 */ u8 cb[4];
} FxDiscDrawWork_fxdiscdrawr1_fxdiscdrawn1;

typedef struct FxDiscDrawScratch_fxdiscdrawr1_fxdiscdrawn1 {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ f32 tx[2][13];
    /* 0x07C */ f32 ty[2][13];
} FxDiscDrawScratch_fxdiscdrawr1_fxdiscdrawn1;

static void fx_disc_draw_n1(void* unused, FxDiscDrawWork_fxdiscdrawr1_fxdiscdrawn1* w, FxDiscDrawScratch_fxdiscdrawr1_fxdiscdrawn1* s)
{
    GfxOT* ot;
    FxQuadCP q;
    FxProjSlot vpx;
    struct {
        GfxPrim hdr;
        u32 pad;
    } p2;
    f32 depth;
    s32 k;
    s32 m;

    ot = fn_800A1998();
    p2.hdr.flags = 0;
    p2.hdr.tag = 0x28;
    p2.hdr.count_m1 = 0;
    p2.hdr.tex_layers = 0;
    p2.hdr.vtx_prog = 0x9B;
    p2.hdr.next = NULL;
    prim_set_mtx(&p2.hdr, 1);
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    math_world_to_view(&w->pos, w->view, &vpx.pos, &depth);
    for (k = 0; k < 2; k++) {
        if (k == 0) {
            q.v[0].color.r = w->ca[0];
            q.v[0].color.g = w->ca[1];
            q.v[0].color.b = w->ca[2];
            q.v[0].color.a = w->ca[3];
            q.v[1].color.r = w->cb[0];
            q.v[1].color.g = w->cb[1];
            q.v[1].color.b = w->cb[2];
            q.v[1].color.a = w->cb[3];
            q.v[2].color.r = w->cb[0];
            q.v[2].color.g = w->cb[1];
            q.v[2].color.b = w->cb[2];
            q.v[2].color.a = w->cb[3];
            q.v[3].color.r = w->cb[0];
            q.v[3].color.g = w->cb[1];
            q.v[3].color.b = w->cb[2];
            q.v[3].color.a = w->cb[3];
            for (m = 0; m < 12; m += 2) {
                q.v[0].pos = vpx.pos;
                q.v[1].pos = vpx.pos;
                q.v[2].pos = vpx.pos;
                q.v[3].pos = vpx.pos;
                q.v[1].pos.x = q.v[1].pos.x + s->tx[0][m];
                q.v[1].pos.y = q.v[1].pos.y + s->ty[0][m];
                q.v[2].pos.x = q.v[2].pos.x + s->tx[0][m + 1];
                q.v[2].pos.y = q.v[2].pos.y + s->ty[0][m + 1];
                q.v[3].pos.x = q.v[3].pos.x + s->tx[0][m + 2];
                q.v[3].pos.y = q.v[3].pos.y + s->ty[0][m + 2];
                gfx_submit(&q.hdr, ot, 0);
            }
        } else {
            q.v[0].color.r = w->cb[0];
            q.v[0].color.g = w->cb[1];
            q.v[0].color.b = w->cb[2];
            q.v[0].color.a = w->cb[3];
            q.v[1].color.r = w->cb[0];
            q.v[1].color.g = w->cb[1];
            q.v[1].color.b = w->cb[2];
            q.v[1].color.a = w->cb[3];
            q.v[2].color.r = w->cb[0];
            q.v[2].color.g = w->cb[1];
            q.v[2].color.b = w->cb[2];
            q.v[2].color.a = 0;
            q.v[3].color.r = w->cb[0];
            q.v[3].color.g = w->cb[1];
            q.v[3].color.b = w->cb[2];
            q.v[3].color.a = 0;
            for (m = 0; m < 12; m++) {
                q.v[0].pos = vpx.pos;
                q.v[1].pos = vpx.pos;
                q.v[2].pos = vpx.pos;
                q.v[3].pos = vpx.pos;
                q.v[0].pos.x = q.v[0].pos.x + s->tx[0][m];
                q.v[0].pos.y = q.v[0].pos.y + s->ty[0][m];
                q.v[1].pos.x = q.v[1].pos.x + s->tx[0][m + 1];
                q.v[1].pos.y = q.v[1].pos.y + s->ty[0][m + 1];
                q.v[2].pos.x = q.v[2].pos.x + s->tx[1][m + 1];
                q.v[2].pos.y = q.v[2].pos.y + s->ty[1][m + 1];
                q.v[3].pos.x = q.v[3].pos.x + s->tx[1][m];
                q.v[3].pos.y = q.v[3].pos.y + s->ty[1][m];
                gfx_submit(&q.hdr, ot, 0);
            }
        }
    }
}

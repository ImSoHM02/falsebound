/* Retargeted from fx_chain_draw (same code at other offsets and constants). */
/*
 * Draws the chain effect (placed by fx_chain_place): every point of a chain that is growing (progress inside
 * (0, 0x4000), the first point up to 0x8000) is a flat disc facing the camera, made of two layers of coloured
 * triangle fans round the projected point. Layer 0 is a fan of eight quads from the centre to a circle of the
 * point's first width, layer 1 a ring of sixteen quads between that circle and one of the second width. The
 * circles have 16 corners and are turned by 0x800 on odd frames. The colours come from the work area's colour
 * table (centre, middle, rim) with the per-point alpha values; depth is sorted by the point's depth minus its
 * second width (truncated). `view3d` supplies the view matrix (+0x230).
 */
typedef struct FxChainWork_fxchaindrawr2 {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s32 step;
    /* 0x020 */ u8 pad20[0x4];
    /* 0x024 */ s32 count;
    /* 0x028 */ u8 pad28[0x11C];
    /* 0x144 */ s32 prog[4][8];
    /* 0x1C4 */ u8 pad1C4[0x110];
    /* 0x2D4 */ u8 rgb[3][3];
} FxChainWork_fxchaindrawr2;

typedef struct FxChainScratch_fxchaindrawr2 {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ Vec pts[4][8]; /* (the place bodies, fx_chain_place_r4 and fx_kuri_chain_place, write them here) */
    /* 0x1A0 */ u8 pad1A0[0x180];
    /* 0x320 */ f32 size[4][8][2];
    /* 0x420 */ u8 pad420[0x100];
    /* 0x520 */ u8 col[4][8][3];
} FxChainScratch_fxchaindrawr2;

static void fx_chain_draw_r2(FxOrbView* view3d, FxChainWork_fxchaindrawr2* w, FxChainScratch_fxchaindrawr2* s)
{
    GfxOT* ot;
    f32 tx[2][17];
    f32 ty[2][17];
    FxQuadCP q;
    FxProjSlot vpx;
    struct {
        GfxPrim hdr;
        u32 pad;
    } p2;
    f32 depth;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 lim;
    s32 ang0;
    s32 ang;
    f32 wd;
    f32 dk;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;

    n = w->count;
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
    ang0 = w->step % 2 != 0 ? 0x800 : 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            lim = 0x4000;
            if (j == 0) {
                lim = 0x8000;
            }
            if (w->prog[i][j] > 0 && w->prog[i][j] < lim) {
                dk = (f32)(s32)s->size[i][j][1];
                for (k = 0; k < 2; k++) {
                    for (m = 0; m <= 16; m++) {
                        ang = ang0 + (m << 16) / 16;
                        tx[k][m] = s->size[i][j][k] * fn_800A99F4(ang);
                        ty[k][m] = s->size[i][j][k] * fn_800A99F4(ang + 0x4000);
                    }
                }
                math_world_to_view(&s->pts[i][j], view3d->view, &vpx.pos, &depth);
                for (k = 0; k < 2; k++) {
                    if (k == 0) {
                        wd = 4.0f;
                        q.v[0].color.r = w->rgb[0][k];
                        q.v[0].color.g = w->rgb[1][k];
                        q.v[0].color.b = w->rgb[2][k];
                        q.v[0].color.a = s->col[i][j][0];
                        cr = w->rgb[0][k + 1];
                        q.v[1].color.r = cr;
                        cg = w->rgb[1][k + 1];
                        q.v[1].color.g = cg;
                        cb = w->rgb[2][k + 1];
                        q.v[1].color.b = cb;
                        ca = s->col[i][j][1];
                        q.v[1].color.a = ca;
                        q.v[2].color.r = cr;
                        q.v[2].color.g = cg;
                        q.v[2].color.b = cb;
                        q.v[2].color.a = ca;
                        q.v[3].color.r = cr;
                        q.v[3].color.g = cg;
                        q.v[3].color.b = cb;
                        q.v[3].color.a = ca;
                        for (m = 0; m < 8; m += 2) {
                            q.v[0].pos = vpx.pos;
                            q.v[1].pos = vpx.pos;
                            q.v[2].pos = vpx.pos;
                            q.v[3].pos = vpx.pos;
                            q.v[1].pos.x = q.v[1].pos.x + tx[0][m];
                            q.v[1].pos.y = q.v[1].pos.y + ty[0][m];
                            q.v[2].pos.x = q.v[2].pos.x + tx[0][m + 1];
                            q.v[2].pos.y = q.v[2].pos.y + ty[0][m + 1];
                            q.v[3].pos.x = q.v[3].pos.x + tx[0][m + 2];
                            q.v[3].pos.y = q.v[3].pos.y + ty[0][m + 2];
                            gfx_submit(&q.hdr, ot, (u32)(wd * (depth - dk)));
                        }
                    } else {
                        wd = 4.0f;
                        /* layer k reads colours k and k + 1: the ring uses the middle colour inside and the rim colour outside */
                        cr = w->rgb[0][k];
                        q.v[0].color.r = cr;
                        cg = w->rgb[1][k];
                        q.v[0].color.g = cg;
                        cb = w->rgb[2][k];
                        q.v[0].color.b = cb;
                        ca = s->col[i][j][0];
                        q.v[0].color.a = ca;
                        q.v[1].color.r = cr;
                        q.v[1].color.g = cg;
                        q.v[1].color.b = cb;
                        q.v[1].color.a = ca;
                        cr = w->rgb[0][k + 1];
                        q.v[2].color.r = cr;
                        cg = w->rgb[1][k + 1];
                        q.v[2].color.g = cg;
                        cb = w->rgb[2][k + 1];
                        q.v[2].color.b = cb;
                        ca = s->col[i][j][1];
                        q.v[2].color.a = ca;
                        q.v[3].color.r = cr;
                        q.v[3].color.g = cg;
                        q.v[3].color.b = cb;
                        q.v[3].color.a = ca;
                        for (m = 0; m < 8; m++) {
                            q.v[0].pos = vpx.pos;
                            q.v[1].pos = vpx.pos;
                            q.v[2].pos = vpx.pos;
                            q.v[3].pos = vpx.pos;
                            q.v[0].pos.x = q.v[0].pos.x + tx[0][m];
                            q.v[0].pos.y = q.v[0].pos.y + ty[0][m];
                            q.v[1].pos.x = q.v[1].pos.x + tx[0][m + 1];
                            q.v[1].pos.y = q.v[1].pos.y + ty[0][m + 1];
                            q.v[2].pos.x = q.v[2].pos.x + tx[1][m + 1];
                            q.v[2].pos.y = q.v[2].pos.y + ty[1][m + 1];
                            q.v[3].pos.x = q.v[3].pos.x + tx[1][m];
                            q.v[3].pos.y = q.v[3].pos.y + ty[1][m];
                            gfx_submit(&q.hdr, ot, (u32)(wd * (depth - dk)));
                        }
                    }
                }
            }
        }
    }
}

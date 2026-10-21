/* Retargeted from fx_surge_pulses_draw (same code at other offsets and constants). */
/*
 * Draws the four pulses of the surge effects (advanced by fx_pulses4_step) while they travel: pulse i at progress p
 * (limit lim = plap + 0x4000) is a two-piece strip along its segment from the point at p / lim back to the points
 * plap / 8 and plap behind it: the head piece widens from 0 to pw0 and goes from (0, 0xFF, 0) to (0x20, 0xFF,
 * 0x40), the tail piece narrows from pw0 to pw1 and fades out to green; both are sorted by the head's depth
 * (z151's colours; the b123 family's are blue).
 */
typedef struct FxSurgeWork_fxsurgepulsesdrawr1 {
    /* 0x000 */ u8 pad0[0x27A8];
    /* 0x27A8 */ s16 pprog[4];
    /* 0x27B0 */ Vec pstart[4];
    /* 0x27E0 */ Vec pend[4];
    /* 0x2810 */ u8 pad2810[0x4];
    /* 0x2814 */ f32 pw0;
    /* 0x2818 */ f32 pw1;
    /* 0x281C */ u8 pad281C[0x6];
    /* 0x2822 */ s16 plap;
} FxSurgeWork_fxsurgepulsesdrawr1;

static void fx_surge_pulses_draw_r1(FxWaveHost230* host, FxSurgeWork_fxsurgepulsesdrawr1* w, FxSurgeScratch* s)
{
    GfxOT* ot;
    FxQuadCP q;
    Vec out[4];
    Vec pt[3];
    FxPrim1 dead;
    f32 z[4];
    Vec d;
    s32 p;
    s32 p1;
    s32 p2;
    s32 lim;
    s32 i;

    ot = fn_800A1998();
    lim = w->plap + 0x4000;
    q.hdr.flags = 0x86;
    q.hdr.tag = 0x58;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = 0x9B9B9B9Bull;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    dead.hdr.flags = 0;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = 0x28;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = 0x9B;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    for (i = 0; i < 4; i++) {
        p = w->pprog[i];
        if (p <= 0) {
            p = 0;
        } else if (lim <= p) {
            p = lim;
        }
        p1 = p - w->plap / 8;
        if (p1 < 0) {
            p1 = 0;
        }
        p2 = p - w->plap;
        if (p2 < 0) {
            p2 = 0;
        }
        if (p > 0 && p < lim) {
            PSVECSubtract(&w->pend[i], &w->pstart[i], &d);
            pt[0].x = (d.x * (f32)p) / (f32)lim;
            pt[0].y = (d.y * (f32)p) / (f32)lim;
            pt[0].z = (d.z * (f32)p) / (f32)lim;
            pt[1].x = (d.x * (f32)p1) / (f32)lim;
            pt[1].y = (d.y * (f32)p1) / (f32)lim;
            pt[1].z = (d.z * (f32)p1) / (f32)lim;
            pt[2].x = (d.x * (f32)p2) / (f32)lim;
            pt[2].y = (d.y * (f32)p2) / (f32)lim;
            pt[2].z = (d.z * (f32)p2) / (f32)lim;
            PSVECAdd(&w->pstart[i], &pt[0], &pt[0]);
            PSVECAdd(&w->pstart[i], &pt[1], &pt[1]);
            PSVECAdd(&w->pstart[i], &pt[2], &pt[2]);
            math_world_to_view(&pt[0], host->view, &dead.pos, &z[0]);
            pt[0] = dead.pos;
            math_world_to_view(&pt[1], host->view, &dead.pos, &z[1]);
            pt[1] = dead.pos;
            math_world_to_view(&pt[2], host->view, &dead.pos, &z[2]);
            pt[2] = dead.pos;
            fx_strip_quad(out, pt[0], pt[1], &z[0], 0.0f, w->pw0);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            q.v[0].color.r = 0;
            q.v[0].color.g = 0xFF;
            q.v[0].color.b = 0;
            q.v[0].color.a = 0x80;
            q.v[1].color.r = 0;
            q.v[1].color.g = 0xFF;
            q.v[1].color.b = 0;
            q.v[1].color.a = 0x80;
            q.v[2].color.r = 0x20;
            q.v[2].color.g = 0xFF;
            q.v[2].color.b = 0x40;
            q.v[2].color.a = 0x80;
            q.v[3].color.r = 0x20;
            q.v[3].color.g = 0xFF;
            q.v[3].color.b = 0x40;
            q.v[3].color.a = 0x80;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * z[0]));
            fx_strip_quad(out, pt[1], pt[2], &z[1], w->pw0, w->pw1);
            q.v[0].pos = out[0];
            q.v[1].pos = out[1];
            q.v[2].pos = out[2];
            q.v[3].pos = out[3];
            q.v[0].color.r = 0x20;
            q.v[0].color.g = 0xFF;
            q.v[0].color.b = 0x40;
            q.v[0].color.a = 0x80;
            q.v[1].color.r = 0x20;
            q.v[1].color.g = 0xFF;
            q.v[1].color.b = 0x40;
            q.v[1].color.a = 0x80;
            q.v[2].color.r = 0;
            q.v[2].color.g = 0xFF;
            q.v[2].color.b = 0;
            q.v[2].color.a = 0;
            q.v[3].color.r = 0;
            q.v[3].color.g = 0xFF;
            q.v[3].color.b = 0;
            q.v[3].color.a = 0;
            gfx_submit(&q.hdr, ot, (u32)(4.0f * z[0]));
        }
    }
}

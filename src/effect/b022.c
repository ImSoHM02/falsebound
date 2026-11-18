/* Effect module b022 (effect/effect.h, docs/effect-lib.md). Each @text line is the function at that .text offset. */
#include <effect/effect.h>
#include <effect/lib/fxlib.h>

#include "effect/lib/pool_prefix.inc"
#include "effect/lib/rite/fx_b022_init_dead.inc"


/*
 * The six-pillar effect of b022 (bodies local to the module): nine stacked rings rising along the line from the
 * source, six columns of 33 points (the first straight up the line, the other five twisting round it), a pair of
 * discs at both ends of each column, a lattice of six rows, six rings of sparkles at the far end and six helices
 * round the column bases. Each part takes its colour from a six-entry table (one entry per column). B022Fx is the
 * work area (+0x30C of the controller, 0x238 bytes; the trail work area follows it), B022Scratch the per-frame
 * scratch of fx_b022_update (the views of fx_rite_u_draw_r1 and fx_lattice5_draw_r2 end inside it).
 */
typedef struct B022Fx {
    /* 0x000 */ GameTexBuf* tex0;
    /* 0x004 */ GameTexBuf* tex;
    /* 0x008 */ GameTexBuf* tex2;
    /* 0x00C */ u8 padc[0x14 - 0xC];
    /* 0x014 */ Vec src;
    /* 0x020 */ s32 frame;
    /* 0x024 */ s32 stage;          /* 1, 4, 5; 0xFFFD..0xFFFF: closing in three steps; 0x10000: done */
    /* 0x028 */ s32 autop;
    /* 0x02C */ s32 fade_c;         /* 0x4000 down to 0 in the last closing step */
    /* 0x030 */ s32 rate_c;
    /* 0x034 */ s32 fade_a;         /* first closing step: helix width */
    /* 0x038 */ s32 rate_a;
    /* 0x03C */ s32 fade_b;         /* second closing step: the rings and columns retract to the target */
    /* 0x040 */ s32 rate_b;
    /* 0x044 */ s32 prog_u;
    /* 0x048 */ s32 rate_u;
    /* 0x04C */ f32 rmax_u;
    /* 0x050 */ s16 su;
    /* 0x052 */ s16 sv;
    /* 0x054 */ s16 tw;
    /* 0x056 */ s16 th;
    /* 0x058 */ s16 du;
    /* 0x05A */ s16 dv;
    /* 0x05C */ u8 cu1[4];
    /* 0x060 */ u8 cu2[4];
    /* 0x064 */ s32 prog_c[6];      /* column growth */
    /* 0x07C */ s32 rate_c6;
    /* 0x080 */ f32 wl;             /* column line width */
    /* 0x084 */ f32 kl;
    /* 0x088 */ s16 s88[6];
    /* 0x094 */ f32 rad_c;          /* radius of the twisting columns */
    /* 0x098 */ f32 spin_c;
    /* 0x09C */ u8 cc[8][6];        /* column colours: A rgba, B rgba rows, one entry per column */
    /* 0x0CC */ f32 ra_d;           /* disc radii */
    /* 0x0D0 */ f32 rb_d;
    /* 0x0D4 */ u8 cd[8][6];        /* disc colours: A rgba, B rgba */
    /* 0x104 */ s32 ph_d;
    /* 0x108 */ f32 amp_d;
    /* 0x10C */ f32 kd[6];          /* size of the second disc of each column */
    /* 0x124 */ s32 prog_d;
    /* 0x128 */ s32 rate_d;
    /* 0x12C */ f32 k0_l;
    /* 0x130 */ f32 k1_l;
    /* 0x134 */ u8 cl[7][6];        /* lattice colours: A rgb, B rgb, alpha */
    /* 0x15E */ u8 pad15e[2];
    /* 0x160 */ s32 ph_l;
    /* 0x164 */ s32 prog_l[6];
    /* 0x17C */ s32 rate_l;
    /* 0x180 */ s32 prog_r[6];      /* sparkle rings, 0..0x6000 then wrapping (or stopping while closing) */
    /* 0x198 */ s32 rate_r;
    /* 0x19C */ f32 r0_r;
    /* 0x1A0 */ f32 r1_r;
    /* 0x1A4 */ f32 w0_r;
    /* 0x1A8 */ f32 w1_r;
    /* 0x1AC */ s16 s1ac[6];
    /* 0x1B8 */ u8 cr[3][6];
    /* 0x1CA */ u8 ar;
    /* 0x1CB */ u8 pad1cb;
    /* 0x1CC */ s32 prog_h[6];      /* helices */
    /* 0x1E4 */ s32 rate_h;
    /* 0x1E8 */ s16 flag_h[6];
    /* 0x1F4 */ s32 spin_h;
    /* 0x1F8 */ f32 rad_h;
    /* 0x1FC */ f32 wa_h;
    /* 0x200 */ f32 wb_h;
    /* 0x204 */ s16 s204[6];
    /* 0x210 */ u8 ch[3][6];
    /* 0x222 */ u8 ah;
    /* 0x223 */ u8 ch2[3][6];
    /* 0x235 */ u8 pad235[3];
} B022Fx;

typedef struct B022Scratch {
    /* 0x0000 */ Vec src;
    /* 0x000C */ Vec dst;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ f32 len;
    /* 0x0028 */ u8 pad28[0x34 - 0x28];
    /* 0x0034 */ Vec org_l[6];
    /* 0x007C */ f32 sin_l[6][2][25];
    /* 0x052C */ f32 cos_l[6][2][25];
    /* 0x09DC */ u8 alpha_l[6];
    /* 0x09E2 */ u8 pad9e2[2];
    /* 0x09E4 */ Vec org_h[6];
    /* 0x0A2C */ Vec helix[6][64];
    /* 0x1C2C */ s32 live_h[6];
    /* 0x1C44 */ u8 alpha_h[6];
    /* 0x1C4A */ u8 pad1c4a[2];
    /* 0x1C4C */ Vec ring_u[9][17];
    /* 0x2378 */ Vec col[6][33];
    /* 0x2CC0 */ Vec ends[6][2];
    /* 0x2D50 */ f32 sin_d[6][2][2][25];
    /* 0x36B0 */ f32 cos_d[6][2][2][25];
    /* 0x4010 */ f32 rad_d[6][2][2];
    /* 0x4070 */ Vec ring_r[6][24];
    /* 0x4730 */ u8 alpha_r[6];
    /* 0x4736 */ u8 pad4736[2];
    /* 0x4738 */ f32 w_r[6];
} B022Scratch;

struct FxRiteUDrawR1Work;
struct FxRiteUDrawR1Scratch;
struct FxLattice5DrawR2Host;
struct FxLattice5DrawR2Work;
struct FxLattice5DrawR2Scratch;
static void fx_rite_u_draw_r1(FxWaveHost* host, struct FxRiteUDrawR1Work* w, struct FxRiteUDrawR1Scratch* s);
static void fx_lattice5_draw_r2(struct FxLattice5DrawR2Host* host, struct FxLattice5DrawR2Work* w,
                                struct FxLattice5DrawR2Scratch* s);
static void fx_b022_u_place(void* unused, B022Fx* w, B022Scratch* s);
static void fx_b022_column_place(void* unused, B022Fx* w, B022Scratch* s);
static void fx_b022_column_draw(FxWaveCtl* ctl, B022Fx* w, B022Scratch* s);
static void fx_b022_disc_place(void* unused, B022Fx* w, B022Scratch* s);
static void fx_b022_disc_draw(FxWaveCtl* ctl, B022Fx* w, B022Scratch* s);
static void fx_b022_ring_place(void* unused, B022Fx* w, B022Scratch* s);
static void fx_b022_ring_draw(FxWaveCtl* ctl, B022Fx* w, B022Scratch* s);
static void fx_b022_helix_place(void* unused, B022Fx* w, B022Scratch* s);
static void fx_b022_helix_draw(FxWaveCtl* ctl, B022Fx* w, B022Scratch* s);
static void fx_b022_lattice_place(void* unused, B022Fx* w, B022Scratch* s);



#include "effect/lib/line/fx_line_quads.inc" /* @text 0xD4C */
#include "effect/lib/billboard/fx_strip_quad.inc" /* @text 0x1150 */
/* @text 0x13B0 */
/*
 * One frame: the effect follows the source until the second closing step, the
 * transform is built from the end points as in the rite, the parts are placed and drawn, and the state advances:
 * the discs grow until stage 4 (then take their second size), stage 1 grows the helices and the lattice, stage 4
 * the rings (to stage 5) and the columns, stage 5 runs the sparkle rings; 0xFFFD narrows the helices, 0xFFFE
 * retracts the rings and columns, 0xFFFF shrinks the discs and ends once every sparkle ring has stopped.
 */
static void fx_b022_update(FxWaveCtl* ctl, s32 unused, B022Fx* w)
{
    B022Scratch sc;
    B022Scratch* sc_ptr = &sc;
    Vec beam_b;
    Vec beam_a;
    s32 done;
    s32 i;
    s32 j;
    s32 n;

    done = 0;
    if (w->stage < FX_STAGE_CLOSE) {
        w->src = ctl->src;
        ctl->pos = ctl->src;
    }
    sc_ptr->src = ctl->pos;
    sc_ptr->dst = ctl->dst;
    PSVECSubtract(&sc_ptr->dst, &sc_ptr->src, &sc_ptr->dir);
    sc_ptr->len = PSVECMag(&sc_ptr->dir);
    beam_a = sc_ptr->src;
    beam_b = sc_ptr->dst;
    fx_beam_aim(ctl, &beam_a, &beam_b);
    fx_beam_mtx(ctl);
    fx_b022_u_place(ctl, w, &sc);
    fx_b022_column_place(ctl, w, &sc);
    fx_b022_disc_place(ctl, w, &sc);
    fx_b022_lattice_place(ctl, w, &sc);
    fx_b022_ring_place(ctl, w, &sc);
    fx_b022_helix_place(ctl, w, &sc);
    fx_rite_u_draw_r1((FxWaveHost*)ctl, (struct FxRiteUDrawR1Work*)w, (struct FxRiteUDrawR1Scratch*)&sc);
    fx_b022_column_draw(ctl, w, &sc);
    fx_b022_disc_draw(ctl, w, &sc);
    fx_lattice5_draw_r2((struct FxLattice5DrawR2Host*)ctl, (struct FxLattice5DrawR2Work*)w,
                        (struct FxLattice5DrawR2Scratch*)&sc);
    fx_b022_ring_draw(ctl, w, &sc);
    fx_b022_helix_draw(ctl, w, &sc);
    if (w->stage >= 0) {
        if (w->stage < 4) {
            w->prog_d += w->rate_d;
            if (w->prog_d >= 0x4000) {
                w->prog_d = 0x4000;
            }
        } else {
            if (w->stage < 5) {
                for (i = 0; i < 6; i++) {
                    w->kd[i] = 1.0f;
                }
            } else {
                for (i = 0; i < 6; i++) {
                    w->kd[i] = 2.0f;
                }
            }
            for (i = 0; i < 6; i++) {
                /* the row's four radii as one run (the target's loop steps by 2 and unrolls by 2) */
                f32* row_rad = sc_ptr->rad_d[i][0];
                for (j = 0; j < 4; j += 2) {
                    row_rad[j] = w->ra_d;
                    row_rad[j + 1] = w->rb_d;
                }
            }
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 6; i++) {
            w->prog_h[i] += w->rate_h;
            if (w->prog_h[i] > 0x4000) {
                w->prog_h[i] = 0x4000;
                w->flag_h[i] = 1;
            }
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 6; i++) {
            w->prog_l[i] += w->rate_l;
            if (w->prog_l[i] >= 0x4000) {
                w->prog_l[i] = 0x4000;
            }
        }
    }
    if (w->stage >= 4) {
        w->prog_u += w->rate_u;
        if (w->prog_u >= 0x4000) {
            w->prog_u = 0x4000;
            if (w->stage < 5) {
                w->stage = 5;
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 6; i++) {
            w->prog_c[i] += w->rate_c6;
            if (w->prog_c[i] >= 0x4000) {
                w->prog_c[i] = 0x4000;
            }
        }
    }
    if (w->stage >= 5) {
        ctl->running = 1;
        n = 0;
        for (i = 0; i < 6; i++) {
            w->prog_r[i] += w->rate_r;
            if (w->prog_r[i] >= 0x6000) {
                if (FX_STAGE_END <= w->stage) {
                    w->prog_r[i] = 0x6000;
                    n++;
                } else {
                    w->prog_r[i] -= 0x6000;
                }
            }
        }
        if (n == 6) {
            done = 1;
        }
    }
    if (w->stage == FX_STAGE_CLOSE_EARLY) {
        w->fade_a -= w->rate_a;
        if (w->fade_a <= 0) {
            w->fade_a = 0;
            w->stage++;
        }
    } else if (w->stage == FX_STAGE_CLOSE) {
        w->fade_b -= w->rate_b;
        if (w->fade_b <= 0) {
            w->fade_b = 0;
            w->stage++;
        }
    } else if (FX_STAGE_END <= w->stage) {
        w->fade_c -= w->rate_c;
        if (w->fade_c <= 0) {
            w->fade_c = 0;
            ctl->running = 0;
            if (done != 0) {
                w->stage = FX_STAGE_DONE;
            }
        }
    }
    w->frame++;
}

/* @text 0x1D60 */
/*
 * Places the nine stacked rings: 17 points of radius rmax_u per ring, the stack
 * starting where the second closing step has pulled it (len * (0x4000 - fade_b) / 16384) and reaching up to the
 * target with the ring progress.
 */
static void fx_b022_u_place(void* unused, B022Fx* w, B022Scratch* s)
{
    s32 progress;
    s32 j;
    s32 k;
    s32 angle;
    f32 ring_y;
    f32 radius;
    f32 height;
    f32 base_y;

    base_y = (s->len * (f32)(0x4000 - w->fade_b)) / 16384.0f;
    progress = w->prog_u;
    if (progress > 0x4000) {
        progress = 0x4000;
    }
    if (progress < 0) {
        progress = 0;
    }
    radius = w->rmax_u;
    height = ((f32)progress * (s->len - base_y)) / 16384.0f;
    for (j = 0; j <= 8; j++) {
        ring_y = base_y + height * (f32)j / 8.0f;
        for (k = 0; k <= 16; k++) {
            angle = (k * 0x10000) / 16;
            s->ring_u[j][k].x = radius * math_sin(angle);
            s->ring_u[j][k].y = ring_y;
            s->ring_u[j][k].z = radius * math_sin(angle + 0x4000);
        }
    }
}

#include "effect/lib/rite/fx_rite_u_draw_r1.inc" /* @text 0x1F10 */
/* @text 0x24A4 */
/*
 * Places the six columns: 33 points each from the retract point up to the
 * column's progress. Column 0 runs straight along the line, the others on a circle of radius rad_c, starting at
 * one fifth of a turn apart (turning with spin_c per frame) and twisting by +-1.25 turns over their length
 * (alternating) as they retract.
 */
static void fx_b022_column_place(void* unused, B022Fx* w, B022Scratch* s)
{
    s32 i;
    s32 k;
    s32 progress;
    s32 retract;
    s32 start_angle;
    s32 angle;
    s32 step;
    s32 base;
    f32 base_y;
    f32 height;
    f32 pt_y;

    base = (s32)(w->spin_c * (f32)w->frame);
    base_y = (s->len * (f32)(0x4000 - w->fade_b)) / 16384.0f;
    for (i = 0; i < 6; i++) {
        progress = w->prog_c[i];
        retract = progress - (0x4000 - w->fade_b);
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        height = ((f32)progress * (s->len - base_y)) / 16384.0f;
        if (i != 0) {
            start_angle = base + ((i - 1) << 16) / 5;
        } else {
            start_angle = 0;
        }
        if (i % 2 != 0) {
            step = (retract * 0x14000) / 16384;
        } else {
            step = (retract * -0x14000) / 16384;
        }
        for (k = 0; k <= 32; k++) {
            angle = start_angle + k * step / 32;
            pt_y = height * (f32)k / 32.0f;
            if (i == 0) {
                s->col[i][k].x = 0.0f;
                s->col[i][k].y = base_y + pt_y;
                s->col[i][k].z = 0.0f;
            } else {
                s->col[i][k].x = w->rad_c * math_sin(angle);
                s->col[i][k].y = base_y + pt_y;
                s->col[i][k].z = w->rad_c * math_sin(angle + 0x4000);
            }
        }
    }
}

/* @text 0x2720 */
/*
 * Draws the six columns: the 33 points of each column are moved to view space
 * and every segment is drawn as four bands (fx_line_quads): the inner two from colour B to colour A, the outer two
 * from colour B to nothing. The first and the last segment fade out at their open end. Each band quad joins the end
 * of the previous segment to the end of this one.
 */
static void fx_b022_column_draw(FxWaveCtl* ctl, B022Fx* w, B022Scratch* s)
{
    f32 depth[33];
    FxLineOut cur;
    FxLineOut prev;
    GfxPrim dead;
    f32 seg_depth[2];
    FxProjSlot tmpx;
    FxQuadCP q;
    s32 i;
    s32 m;
    s32 k;
    GfxOT* ot;
    u8 r0, g0, b0, a0, r1, g1, b1, a1;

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
    for (i = 0; i < 6; i++) {
        for (k = 0; k <= 32; k++) {
            math_world_to_view(&s->col[i][k], ctl->full, &tmpx.pos, &depth[k]);
            s->col[i][k] = tmpx.pos;
        }
        r0 = w->cc[0][i];
        g0 = w->cc[1][i];
        b0 = w->cc[2][i];
        a0 = w->cc[3][i];
        r1 = w->cc[4][i];
        g1 = w->cc[5][i];
        b1 = w->cc[6][i];
        a1 = w->cc[7][i];
        for (m = 0; m < 4; m++) {
            for (k = 0; k < 32; k++) {
                if (k == 0) {
                    switch (m) {
                    case 0:
                    case 1:
                        q.v[0].color.r = r1;
                        q.v[0].color.g = g1;
                        q.v[0].color.b = b1;
                        q.v[0].color.a = 0;
                        q.v[1].color.r = r0;
                        q.v[1].color.g = g0;
                        q.v[1].color.b = b0;
                        q.v[1].color.a = 0;
                        q.v[2].color.r = r0;
                        q.v[2].color.g = g0;
                        q.v[2].color.b = b0;
                        q.v[2].color.a = a0;
                        q.v[3].color.r = r1;
                        q.v[3].color.g = g1;
                        q.v[3].color.b = b1;
                        q.v[3].color.a = a1;
                        break;
                    case 2:
                    case 3:
                        q.v[0].color.r = 0;
                        q.v[0].color.g = 0;
                        q.v[0].color.b = 0;
                        q.v[0].color.a = 0;
                        q.v[1].color.r = r1;
                        q.v[1].color.g = g1;
                        q.v[1].color.b = b1;
                        q.v[1].color.a = 0;
                        q.v[2].color.r = r1;
                        q.v[2].color.g = g1;
                        q.v[2].color.b = b1;
                        q.v[2].color.a = a1;
                        q.v[3].color.r = 0;
                        q.v[3].color.g = 0;
                        q.v[3].color.b = 0;
                        q.v[3].color.a = 0;
                        break;
                    }
                } else if (k + 1 == 32) {
                    switch (m) {
                    case 0:
                    case 1:
                        q.v[0].color.r = r1;
                        q.v[0].color.g = g1;
                        q.v[0].color.b = b1;
                        q.v[0].color.a = a1;
                        q.v[1].color.r = r0;
                        q.v[1].color.g = g0;
                        q.v[1].color.b = b0;
                        q.v[1].color.a = a0;
                        q.v[2].color.r = r0;
                        q.v[2].color.g = g0;
                        q.v[2].color.b = b0;
                        q.v[2].color.a = 0;
                        q.v[3].color.r = r1;
                        q.v[3].color.g = g1;
                        q.v[3].color.b = b1;
                        q.v[3].color.a = 0;
                        break;
                    case 2:
                    case 3:
                        q.v[0].color.r = 0;
                        q.v[0].color.g = 0;
                        q.v[0].color.b = 0;
                        q.v[0].color.a = 0;
                        q.v[1].color.r = r1;
                        q.v[1].color.g = g1;
                        q.v[1].color.b = b1;
                        q.v[1].color.a = a1;
                        q.v[2].color.r = r1;
                        q.v[2].color.g = g1;
                        q.v[2].color.b = b1;
                        q.v[2].color.a = 0;
                        q.v[3].color.r = 0;
                        q.v[3].color.g = 0;
                        q.v[3].color.b = 0;
                        q.v[3].color.a = 0;
                        break;
                    }
                } else {
                    switch (m) {
                    case 0:
                    case 1:
                        q.v[0].color.r = r1;
                        q.v[0].color.g = g1;
                        q.v[0].color.b = b1;
                        q.v[0].color.a = a1;
                        q.v[1].color.r = r0;
                        q.v[1].color.g = g0;
                        q.v[1].color.b = b0;
                        q.v[1].color.a = a0;
                        q.v[2].color.r = r0;
                        q.v[2].color.g = g0;
                        q.v[2].color.b = b0;
                        q.v[2].color.a = a0;
                        q.v[3].color.r = r1;
                        q.v[3].color.g = g1;
                        q.v[3].color.b = b1;
                        q.v[3].color.a = a1;
                        break;
                    case 2:
                    case 3:
                        q.v[0].color.r = 0;
                        q.v[0].color.g = 0;
                        q.v[0].color.b = 0;
                        q.v[0].color.a = 0;
                        q.v[1].color.r = r1;
                        q.v[1].color.g = g1;
                        q.v[1].color.b = b1;
                        q.v[1].color.a = a1;
                        q.v[2].color.r = r1;
                        q.v[2].color.g = g1;
                        q.v[2].color.b = b1;
                        q.v[2].color.a = a1;
                        q.v[3].color.r = 0;
                        q.v[3].color.g = 0;
                        q.v[3].color.b = 0;
                        q.v[3].color.a = 0;
                        break;
                    }
                }
                seg_depth[0] = depth[k];
                seg_depth[1] = depth[k + 1];
                fx_line_quads(cur.v, s->col[i][k], s->col[i][k + 1], seg_depth, w->wl, w->wl, w->kl);
                if (k == 0) {
                    q.v[0].pos = cur.v[m * 4];
                    q.v[1].pos = cur.v[m * 4 + 1];
                    q.v[2].pos = cur.v[m * 4 + 2];
                    q.v[3].pos = cur.v[m * 4 + 3];
                } else {
                    q.v[0].pos = prev.v[m * 4 + 3];
                    q.v[1].pos = prev.v[m * 4 + 2];
                    q.v[2].pos = cur.v[m * 4 + 2];
                    q.v[3].pos = cur.v[m * 4 + 3];
                }
                prev = cur;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}

/* @text 0x2CA8 */
/*
 * Places the discs at both ends of every column: two circles of 25 points per
 * disc, their radii ra_d/rb_d (the second disc times kd[i]) scaled by the disc progress and the last closing step
 * (times amp_d and turned by ph_d on odd frames).
 */
static void fx_b022_disc_place(void* unused, B022Fx* w, B022Scratch* s)
{
    s32 frame_no;
    s32 progress;
    s32 i;
    s32 j;
    s32 m;
    s32 k;
    s32 angle;
    s32 off;
    f32 amp;
    f32 radius;

    frame_no = w->frame;
    off = 0;
    amp = 1.0f;
    progress = (w->prog_d * w->fade_c) / 16384;
    if (frame_no % 2 != 0) {
        off = w->ph_d;
        amp = w->amp_d;
    }
    for (i = 0; i < 6; i++) {
        s->rad_d[i][0][0] = (w->ra_d * (f32)progress) / 16384.0f;
        s->rad_d[i][0][1] = (w->rb_d * (f32)progress) / 16384.0f;
        s->rad_d[i][1][0] = ((f32)progress * (w->ra_d * w->kd[i])) / 16384.0f;
        s->rad_d[i][1][1] = ((f32)progress * (w->rb_d * w->kd[i])) / 16384.0f;
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            if (j == 0) {
                s->ends[i][j] = s->col[i][0];
            } else {
                s->ends[i][j] = s->col[i][32];
            }
            for (m = 0; m < 2; m++) {
                radius = s->rad_d[i][j][m] * amp;
                for (k = 0; k <= 24; k++) {
                    angle = off + (k * 0x10000) / 24;
                    s->sin_d[i][j][m][k] = radius * math_sin(angle);
                    s->cos_d[i][j][m][k] = radius * math_sin(angle + 0x4000);
                }
            }
        }
    }
}

/* @text 0x2F18 */
/*
 * Draws the discs: each disc centre is moved to view space. The inner circle is
 * drawn as twelve fan quads (colour A at the centre, colour B at the rim), the ring between the circles as 24
 * quads (colour B inside, nothing outside). The discs at the far end are biased by 1 in depth.
 */
static void fx_b022_disc_draw(FxWaveCtl* ctl, B022Fx* w, B022Scratch* s)
{
    FxQuadCP q;
    GfxPrim dead;
    FxProjSlot vpx;
    f32 depth;
    s32 i;
    s32 j;
    s32 m;
    s32 k;
    GfxOT* ot;
    u32 bias;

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
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            math_world_to_view(&s->ends[i][j], ctl->full, &vpx.pos, &depth);
            bias = j != 0;
            for (m = 0; m < 2; m++) {
                if (m == 0) {
                    q.v[0].color.r = w->cd[0][i];
                    q.v[0].color.g = w->cd[1][i];
                    q.v[0].color.b = w->cd[2][i];
                    q.v[0].color.a = w->cd[3][i];
                    q.v[1].color.r = w->cd[4][i];
                    q.v[1].color.g = w->cd[5][i];
                    q.v[1].color.b = w->cd[6][i];
                    q.v[1].color.a = w->cd[7][i];
                    q.v[2].color.r = w->cd[4][i];
                    q.v[2].color.g = w->cd[5][i];
                    q.v[2].color.b = w->cd[6][i];
                    q.v[2].color.a = w->cd[7][i];
                    q.v[3].color.r = w->cd[4][i];
                    q.v[3].color.g = w->cd[5][i];
                    q.v[3].color.b = w->cd[6][i];
                    q.v[3].color.a = w->cd[7][i];
                    for (k = 0; k < 24; k += 2) {
                        q.v[0].pos = vpx.pos;
                        q.v[1].pos = vpx.pos;
                        q.v[2].pos = vpx.pos;
                        q.v[3].pos = vpx.pos;
                        q.v[1].pos.x += s->sin_d[i][j][0][k];
                        q.v[1].pos.y += s->cos_d[i][j][0][k];
                        q.v[2].pos.x += s->sin_d[i][j][0][k + 1];
                        q.v[2].pos.y += s->cos_d[i][j][0][k + 1];
                        q.v[3].pos.x += s->sin_d[i][j][0][k + 2];
                        q.v[3].pos.y += s->cos_d[i][j][0][k + 2];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                    }
                } else {
                    q.v[0].color.r = w->cd[4][i];
                    q.v[0].color.g = w->cd[5][i];
                    q.v[0].color.b = w->cd[6][i];
                    q.v[0].color.a = w->cd[7][i];
                    q.v[1].color.r = w->cd[4][i];
                    q.v[1].color.g = w->cd[5][i];
                    q.v[1].color.b = w->cd[6][i];
                    q.v[1].color.a = w->cd[7][i];
                    q.v[2].color.r = w->cd[4][i];
                    q.v[2].color.g = w->cd[5][i];
                    q.v[2].color.b = w->cd[6][i];
                    q.v[2].color.a = 0;
                    q.v[3].color.r = w->cd[4][i];
                    q.v[3].color.g = w->cd[5][i];
                    q.v[3].color.b = w->cd[6][i];
                    q.v[3].color.a = 0;
                    for (k = 0; k < 24; k++) {
                        q.v[0].pos = vpx.pos;
                        q.v[1].pos = vpx.pos;
                        q.v[2].pos = vpx.pos;
                        q.v[3].pos = vpx.pos;
                        q.v[0].pos.x += s->sin_d[i][j][0][k];
                        q.v[0].pos.y += s->cos_d[i][j][0][k];
                        q.v[1].pos.x += s->sin_d[i][j][0][k + 1];
                        q.v[1].pos.y += s->cos_d[i][j][0][k + 1];
                        q.v[2].pos.x += s->sin_d[i][j][1][k + 1];
                        q.v[2].pos.y += s->cos_d[i][j][1][k + 1];
                        q.v[3].pos.x += s->sin_d[i][j][1][k];
                        q.v[3].pos.y += s->cos_d[i][j][1][k];
                        gfx_submit(&q.hdr, ot, (u32)(4.0f * depth) - bias);
                    }
                }
            }
        }
    }
}

/* @text 0x3374 */
/*
 * Places the six sparkle rings: ring i at the target end, 24 points on a
 * wobbling circle whose radius and height follow the ring's progress (0..0x6000). The sparkle size grows and the
 * alpha fades over the last third.
 */
static void fx_b022_ring_place(void* unused, B022Fx* w, B022Scratch* s)
{
    s32 i;
    s32 k;
    s32 start_angle;
    s32 angle;
    s32 progress;
    f32 radius;
    f32 pt_r;
    f32 height;
    f32 low_y;
    f32 rise;

    low_y = 0.3f * -w->r1_r;
    rise = 2.0f * w->r1_r;
    start_angle = 0;
    for (i = 0; i < 6; i++, start_angle += 0x863) {
        progress = w->prog_r[i];
        if (progress < 0) {
            progress = 0;
        } else if (progress > 0x6000) {
            progress = 0x6000;
        }
        height = low_y + (rise * (f32)progress) / 16384.0f;
        radius = w->r0_r + w->r1_r * math_sin(progress);
        for (k = 0; k < 24; k++) {
            pt_r = radius + 0.3f * w->r1_r * math_sin(k * 0x6356);
            angle = start_angle + (k * 0x10000) / 24;
            s->ring_r[i][k].x = pt_r * math_sin(angle);
            s->ring_r[i][k].y = s->len + height;
            s->ring_r[i][k].z = pt_r * math_sin(angle + 0x4000);
        }
        s->w_r[i] = w->w0_r + (w->w1_r * (f32)progress) / 24576.0f;
        if (progress < 0x4000) {
            s->alpha_r[i] = w->ar;
        } else {
            s->alpha_r[i] = (w->ar * (0x6000 - progress)) / 8192;
        }
    }
}
#include "effect/lib/trail/fx_trail_init_lib.inc"

/* @text 0x35D8 */
/*
 * Draws the sparkle rings while their progress is in (0, 0x6000): every point is
 * a turned textured square of size w_r[i], coloured from the ring colour table at entry (5 i + 7 k) % 6.
 */
static void fx_b022_ring_draw(FxWaveCtl* ctl, B022Fx* w, B022Scratch* s)
{
    FxQuad1C q;
    FxPrim1 dead; /* the projected point goes into its vertex */
    f32 depth[2]; /* the pairs of the strip draws (fx_b022_helix_draw); only [0] is used here */
    Vec view_pos[2];
    s32 i;
    s32 k;
    s32 col_idx;
    s32 angle;
    f32 size;
    f32 corner_dx;
    f32 corner_dy;
    GfxOT* ot;

    ot = gfx_get_ot();
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.count_m1 = 0;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_QUADS;
    q.hdr.tag = GFX_PRIM_SIZE_ONE_COLOR_UV_POS_X4;
    q.hdr.count_m1 = 3;
    q.hdr.tex_layers = 0;
    q.hdr.vtx_prog = GFX_VTX_PROG_ONE_COLOR_UV_POS_X4;
    q.hdr.next = NULL;
    prim_set_mtx(&q.hdr, 1);
    prim_set_tex_keep_mode(&q.hdr, w->tex, 0);
    q.v[0].uv.u = 0.0f;
    q.v[0].uv.v = 0.0f;
    q.v[1].uv.u = 1.0f;
    q.v[1].uv.v = 0.0f;
    q.v[2].uv.u = 1.0f;
    q.v[2].uv.v = 1.0f;
    q.v[3].uv.u = 0.0f;
    q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.hdr, 1);
    prim_set_flag_bits(&q.hdr, 0x40000);
    for (i = 0; i < 6; i++) {
        if (w->prog_r[i] > 0 && w->prog_r[i] < 0x6000) {
            for (k = 0; k < 24; k++) {
                col_idx = (i * 5 + k * 7) % 6;
                angle = i * 0x4327 + k * 0x3563;
                q.color.r = w->cr[0][col_idx];
                q.color.g = w->cr[1][col_idx];
                q.color.b = w->cr[2][col_idx];
                q.color.a = s->alpha_r[i];
                math_world_to_view(&s->ring_r[i][k], ctl->full, &dead.pos, &depth[0]);
                view_pos[0] = dead.pos;
                size = s->w_r[i];
                corner_dx = size * math_sin(angle - 0x2000);
                corner_dy = size * math_sin(angle + 0x2000);
                q.v[0].pos = view_pos[0];
                q.v[1].pos = view_pos[0];
                q.v[2].pos = view_pos[0];
                q.v[3].pos = view_pos[0];
                q.v[0].pos.x += corner_dx;
                q.v[0].pos.y += corner_dy;
                q.v[1].pos.x -= corner_dy;
                q.v[1].pos.y += corner_dx;
                q.v[2].pos.x -= corner_dx;
                q.v[2].pos.y -= corner_dy;
                q.v[3].pos.x += corner_dy;
                q.v[3].pos.y -= corner_dx;
                gfx_submit(&q.hdr, ot, (u32)(4.0f * depth[0]));
            }
        }
    }
}

/* @text 0x3908 */
/*
 * Places the six helices: helix i (64 points) round the base of column i, its
 * radius rad_h times the helix progress, both angles turning with spin_h per frame. The first angle's sine goes to
 * z and the circle of the second lies in x/y. A helix whose progress is below
 * 0 is marked not to be drawn. The original never sets the mark otherwise, so the draw reads whatever the stack
 * held there (on PC the mark is set to 1 first).
 */
static void fx_b022_helix_place(void* unused, B022Fx* w, B022Scratch* s)
{
    s32 i;
    s32 base;
    s32 k;
    s32 progress;
    f32 helix_rad;
    f32 pt_z;
    f32 pt_xy;
    f32 radius;

    base = w->spin_h * w->frame;
    helix_rad = w->rad_h;
    for (i = 0; i < 6; i++) {
#ifdef TARGET_PC
        s->live_h[i] = 1;
#endif
        progress = w->prog_h[i];
        if (progress < 0) {
            progress = 0;
            s->live_h[i] = 0;
        }
        s->org_h[i] = s->ends[i][0];
        for (k = 0; k < 64; k++) {
            radius = (helix_rad * (f32)progress) / 16384.0f;
            pt_z = radius * math_sin(base + k * 0x6385);
            pt_xy = radius * math_sin(base + k * 0x6385 + 0x4000);
            s->helix[i][k].x = pt_xy * math_sin(base + k * 0x9364);
            s->helix[i][k].y = pt_xy * math_sin(base + k * 0x9364 + 0x4000);
            s->helix[i][k].z = pt_z;
            PSVECAdd(&s->org_h[i], &s->helix[i][k], &s->helix[i][k]);
        }
        s->alpha_h[i] = w->ah;
    }
}

/* @text 0x3ACC */
/*
 * Draws the helices: every point becomes a textured strip from the helix origin
 * to the point (fx_strip_quad, widths wa_h/wb_h times the first closing step), colour A (with the helix alpha) at
 * the origin, colour B (alpha 0) at the point.
 */
static void fx_b022_helix_draw(FxWaveCtl* ctl, B022Fx* w, B022Scratch* s)
{
    FxQuadT q;
    f32 seg_depth[2];
    Vec seg_view[2];
    Vec out[4];
    FxPrim1 dead; /* the projected points go into its vertex */
    f32 width_a;
    f32 width_b;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 ca;
    u8 tail_r;
    u8 tail_g;
    u8 tail_b;
    GfxOT* ot;
    s32 k;
    s32 i;

    ot = gfx_get_ot();
    width_a = (w->wa_h * (f32)w->fade_a) / 16384.0f;
    width_b = (w->wb_h * (f32)w->fade_a) / 16384.0f;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    q.q.hdr.flags = GFX_PRIM_TEXTURED | GFX_PRIM_VTX_COLOR | GFX_PRIM_QUADS;
    q.q.hdr.count_m1 = 3;
    q.q.hdr.tag = GFX_PRIM_SIZE_COLOR_UV_POS_X4;
    q.q.hdr.tex_layers = 0;
    q.q.hdr.vtx_prog = GFX_VTX_PROG_COLOR_UV_POS_X4;
    q.q.hdr.next = NULL;
    prim_set_mtx(&q.q.hdr, 1);
    prim_set_tex_keep_mode(&q.q.hdr, w->tex2, 0);
    q.q.v[0].uv.u = 0.0f;
    q.q.v[0].uv.v = 0.0f;
    q.q.v[1].uv.u = 1.0f;
    q.q.v[1].uv.v = 0.0f;
    q.q.v[2].uv.u = 1.0f;
    q.q.v[2].uv.v = 1.0f;
    q.q.v[3].uv.u = 0.0f;
    q.q.v[3].uv.v = 1.0f;
    prim_set_blend_mode(&q.q.hdr, 1);
    prim_set_flag_bits(&q.q.hdr, 0x40000);
    for (i = 0; i < 6; i++) {
        if (s->live_h[i] != 0) {
            math_world_to_view(&s->org_h[i], ctl->full, &dead.pos, &seg_depth[0]);
            seg_view[0] = dead.pos;
            for (k = 0; k < 64; k++) {
                cr = w->ch[0][i];
                cg = w->ch[1][i];
                cb = w->ch[2][i];
                ca = s->alpha_h[i];
                tail_r = w->ch2[0][i];
                tail_g = w->ch2[1][i];
                tail_b = w->ch2[2][i];
                q.q.v[0].color.r = cr;
                q.q.v[0].color.g = cg;
                q.q.v[0].color.b = cb;
                q.q.v[0].color.a = ca;
                q.q.v[1].color.r = cr;
                q.q.v[1].color.g = cg;
                q.q.v[1].color.b = cb;
                q.q.v[1].color.a = ca;
                q.q.v[2].color.r = tail_r;
                q.q.v[2].color.g = tail_g;
                q.q.v[2].color.b = tail_b;
                q.q.v[2].color.a = 0;
                q.q.v[3].color.r = tail_r;
                q.q.v[3].color.g = tail_g;
                q.q.v[3].color.b = tail_b;
                q.q.v[3].color.a = 0;
                math_world_to_view(&s->helix[i][k], ctl->full, &dead.pos, &seg_depth[1]);
                seg_view[1] = dead.pos;
                fx_strip_quad(out, seg_view[0], seg_view[1], seg_depth, width_a, width_b);
                q.q.v[0].pos = out[0];
                q.q.v[1].pos = out[1];
                q.q.v[2].pos = out[2];
                q.q.v[3].pos = out[3];
                gfx_submit(&q.q.hdr, ot, (u32)(4.0f * seg_depth[0]));
            }
        }
    }
}

/* @text 0x3E68 */
/*
 * Places the lattice: six row origins on a circle of radius rad_c round the
 * source, then for each of the 25 angles (turned by ph_l on odd frames) the two radii of every row from its
 * progress and a fading alpha (full below 0x2000, then down to 0 at 0x4000).
 */
static void fx_b022_lattice_place(void* unused, B022Fx* w, B022Scratch* s)
{
    s32 c;
    s32 base;
    s32 i;
    s32 r;
    s32 angle;
    s32 progress;
    f32 sin_a;
    f32 cos_a;
    f32 band_r;
    f32 base_r;
    f32 r_out;
    f32 r_in;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    if (w->frame % 2 != 0) {
        base = w->ph_l;
    } else {
        base = 0;
    }
    for (i = 0; i < 6; i++) {
        angle = (i * 0x10000) / 6;
        s->org_l[i].x = w->rad_c * math_sin(angle);
        s->org_l[i].y = 0.0f;
        s->org_l[i].z = w->rad_c * math_sin(angle + 0x4000);
    }
    for (c = 0; c <= 24; c++) {
        angle = base + (c << 16) / 24;
        sin_a = math_sin(angle);
        cos_a = math_sin(angle + 0x4000);
        for (r = 0; r < 6; r++) {
            progress = w->prog_l[r];
            band_r = w->k1_l * (f32)progress / 16384.0f;
            base_r = w->k0_l * (f32)progress / 16384.0f;
            if (progress < 0x2000) {
                s->alpha_l[r] = w->cl[6][r];
            } else {
                s->alpha_l[r] = w->cl[6][r] * (0x2000 - (progress - 0x2000)) / 8192;
            }
            r_out = base_r + zero * band_r;
            r_in = base_r + one * band_r;
            s->sin_l[r][0][c] = sin_a * r_out;
            s->cos_l[r][0][c] = cos_a * r_out;
            s->sin_l[r][1][c] = sin_a * r_in;
            s->cos_l[r][1][c] = cos_a * r_in;
        }
    }
}

#include "effect/lib/funnel/fx_lattice5_draw_r2.inc" /* @text 0x40B4 */
#include "effect/lib/trail/fx_trails_step.inc" /* @text 0x43E0 */
#include "effect/lib/trail/fx_trails_place.inc" /* @text 0x4578 */
#include "effect/lib/trail/fx_trails_draw.inc" /* @text 0x4734 */
/* The entry points are compiled into .init (docs/effect-lib.md, "Entry points in .init"). */
#ifdef __MWERKS__
#pragma section code_type ".init"
#endif
#include "effect/lib/common/prolog_empty.inc" /* @text 0x0 */
#include "effect/lib/common/epilog_light3.inc" /* @text 0x4 */
static s32 fx_b022_init(FxWaveCtl* ctl, s32 unused, B022Fx* w);
static s32 fx_trail_init_b022(void* unused0, s32 unused1, FxTrailWork* w);
/* @text 0x30 _unresolved (size 0x358) */

/* The controller of b022: the wave controller, the effect at +0x30C and the trail work area after it. */
typedef struct B022Ctl {
    /* 0x000 */ FxWaveCtl ctl;
    /* 0x30C */ B022Fx fx;
} B022Ctl;

/*
 * The effect function: starts the effect and the trails, then every frame finds the two end points, steps the
 * trails and the effect, stops the trails at frame 0x1E, opens the effect at 0x28 (stages 1 and 4) and starts the
 * closing at 0x46. It reports the end at frame 0x12C at the latest.
 */
s32 _unresolved(B022Ctl* w, s32 cmd)
{
    /* Unused (no code): their initialiser templates are the 0x00FF00FF block that ends the pool before this function's
     * own literals (docs/effect-lib.md, "The pool-prefix family's tail"). */
    GXColor col = { 0x00, 0xFF, 0x00, 0xFF };
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec up = { 0.0f, 0.1f, 0.0f };
    B022Fx* part = &w->fx;
    FxTrailWork* trails = (FxTrailWork*)(part + 1);
    Vec dir;
    s32 tgt_model;
    s32 src_model;
    s32 ret;

    if (cmd >= 0) {
        fx_b022_init(&w->ctl, cmd, part);
        fx_trail_init_b022(w, cmd, trails);
        w->ctl.done = 0;
        w->ctl.frame = 0;
        w->ctl.t = 0;
        w->ctl.scale.x = 1.0f;
        w->ctl.scale.y = 1.0f;
        w->ctl.scale.z = 1.0f;
        w->ctl.rx = 0;
        w->ctl.ry = 0;
        w->ctl.rz = 0;
        fx_set_target_joints(0x39, 1);
        return 0;
    }
    w->ctl.running = 0;
    cam_copy_view_mtx(w->ctl.view);
    cam_get_billboard_mtx(w->ctl.base);
    tgt_model = effect_get_arg_c();
    src_model = effect_get_arg_b();
    battle_model_attach_pos(tgt_model, 0, &w->ctl.src);
    battle_model_attach_pos(src_model, 0, &w->ctl.p2);
    PSVECSubtract(&w->ctl.p2, &w->ctl.src, &w->ctl.dir);
    if (w->ctl.frame == 0) {
        w->ctl.mid0 = w->ctl.src;
        w->ctl.dst = w->ctl.p2;
        w->ctl.dir0 = w->ctl.dir;
    }
    dir = w->ctl.dir;
    w->ctl.dirs.x = dir.x * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.y = dir.y * (f32)w->ctl.t / 65536.0f;
    w->ctl.dirs.z = dir.z * (f32)w->ctl.t / 65536.0f;
    if (trails->mode < 0x10000) {
        fx_trails_step((FxTrailHost*)w, cmd, trails);
    }
    if (w->ctl.done >= 0) {
        fx_b022_update(&w->ctl, cmd, part);
    }
    if (w->ctl.frame >= 0x1E && trails->mode < 0xFFFF) {
        trails->mode = 0xFFFF;
    }
    if (w->ctl.frame >= 0x28 && part->stage < 1) {
        part->stage = 1;
    }
    if (w->ctl.frame >= 0x28 && part->stage < 4) {
        part->stage = 4;
    }
    if (w->ctl.frame >= 0x46 && part->stage < FX_STAGE_CLOSE_EARLY) {
        part->stage = FX_STAGE_CLOSE_EARLY;
    }
    if (part->stage == FX_STAGE_DONE) {
        w->ctl.done = FX_STAGE_DONE;
    }
    w->ctl.frame++;
    w->ctl.frame = w->ctl.frame % 0x1000000;
    if (w->ctl.frame >= 0x12C) {
        return EFFECT_RESULT_DONE;
    }
    if (w->ctl.running != 0) {
        return EFFECT_RESULT_HIT_HOLD;
    }
    ret = EFFECT_RESULT_DONE;
    if (w->ctl.done != FX_STAGE_DONE) {
        ret = 0;
    }
    return ret;
}


/* @text 0x388 fx_trail_init_b022 (size 0x1F8) */

#define FXTI_NAME fx_trail_init_b022
#define FXTI_SPREAD 0x5000
#define FXTI_BASE 0x200
#define FXTI_SPEED 0x28
#define FXTI_RADIUS 24.0f
#define FXTI_WIDTH 0.8f
#define FXTI_K32C 0.3f
#define FXTI_STEP 0x400
#define FXTI_COL_A0 0x40
#define FXTI_COL_A1 0x60
#define FXTI_COL_A2 0x80
#define FXTI_COL_B0 0x40
#define FXTI_COL_B1 0x60
#define FXTI_COL_B2 0x80
#include "effect/lib/trail/fx_trail_init_b022.inc"

/* @text 0x580 */
/*
 * Start state: loads three textures (5 when one is missing, else 0), resets the
 * controller's scale and fills the work area: rates, sizes and the six-entry colour tables of every part.
 */
static s32 fx_b022_init(FxWaveCtl* ctl, s32 unused, B022Fx* w)
{
    s32 ret;
    s32 i;
    s32 k;
    s32 m;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 r1;
    u8 g1;
    u8 b1;

    w->tex0 = (GameTexBuf*)asset_get_image(4, 0, 0x31);
    w->tex = (GameTexBuf*)asset_get_image(4, 0, 0x12);
    w->tex2 = (GameTexBuf*)asset_get_image(4, 0, 0x25);
    if (w->tex0 != NULL && w->tex != NULL && w->tex2 != NULL) {
        ret = 0;
    } else {
        ret = EFFECT_RESULT_DONE;
    }
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    w->frame = 0;
    w->stage = 0;
    w->autop = 0;
    w->fade_a = 0x4000;
    w->rate_a = 0x800;
    w->fade_b = 0x4000;
    w->rate_b = 0x800;
    w->fade_c = 0x4000;
    w->rate_c = 0x600;
    w->prog_u = 0;
    w->rate_u = 0x800;
    w->rmax_u = 2.0f;
    w->su = 1;
    w->sv = 0x10;
    w->tw = 0x80;
    w->th = 0x80;
    w->du = (w->tw / 16) * 2;
    w->dv = (w->th / 8) * 2;
    w->cu1[0] = 0x30;
    w->cu1[1] = 0x30;
    w->cu1[2] = 0x80;
    w->cu1[3] = 0x80;
    w->cu2[0] = 0x30;
    w->cu2[1] = 0x30;
    w->cu2[2] = 0x80;
    w->cu2[3] = 0x80;
    for (i = 0; i < 6; i++) {
        w->prog_c[i] = 0;
        switch (i) {
        case 0:
            r0 = 0x70; g0 = 0x70; b0 = 0x80; r1 = 0; g1 = 0; b1 = 0x80;
            break;
        case 1:
            r0 = 0x70; g0 = 0x80; b0 = 0x70; r1 = 0; g1 = 0x80; b1 = 0x20;
            break;
        case 2:
            r0 = 0x80; g0 = 0x70; b0 = 0x70; r1 = 0x80; g1 = 0x20; b1 = 0;
            break;
        case 3:
            r0 = 0x80; g0 = 0x80; b0 = 0x70; r1 = 0x80; g1 = 0x80; b1 = 0;
            break;
        case 4:
            r0 = 0x70; g0 = 0x70; b0 = 0x80; r1 = 0; g1 = 0x40; b1 = 0x80;
            break;
        default:
            r0 = 0x80; g0 = 0x70; b0 = 0x80; r1 = 0x80; g1 = 0x20; b1 = 0x80;
            break;
        }
        w->cc[0][i] = r0;
        w->cc[1][i] = g0;
        w->cc[2][i] = b0;
        w->cc[3][i] = 0x80;
        w->cc[4][i] = r1;
        w->cc[5][i] = g1;
        w->cc[6][i] = b1;
        w->cc[7][i] = 0x80;
    }
    w->rate_c6 = w->rate_u;
    w->wl = 0.5f;
    w->kl = 4.0f;
    w->rad_c = 6.0f;
    w->spin_c = 2048.0f;
    w->s88[0] = 1;
    w->s88[1] = 0x10;
    w->s88[2] = 0x80;
    w->s88[3] = 0x80;
    w->s88[4] = 0;
    w->s88[5] = 0;
    for (i = 0; i < 6; i++) {
        switch (i) {
        case 0:
            r0 = 0xE0; g0 = 0xE0; b0 = 0xFF; r1 = 0; g1 = 0x20; b1 = 0x80;
            break;
        case 1:
            r0 = 0xE0; g0 = 0xFF; b0 = 0xE0; r1 = 0; g1 = 0x80; b1 = 0x20;
            break;
        case 2:
            r0 = 0xFF; g0 = 0xE0; b0 = 0xE0; r1 = 0x80; g1 = 0x20; b1 = 0;
            break;
        case 3:
            r0 = 0xFF; g0 = 0xFF; b0 = 0xE0; r1 = 0x80; g1 = 0x80; b1 = 0;
            break;
        case 4:
            r0 = 0x70; g0 = 0x70; b0 = 0x80; r1 = 0; g1 = 0x40; b1 = 0x80;
            break;
        default:
            r0 = 0xFF; g0 = 0xE0; b0 = 0xFF; r1 = 0x80; g1 = 0x20; b1 = 0x80;
            break;
        }
        w->cd[0][i] = r0;
        w->cd[1][i] = g0;
        w->cd[2][i] = b0;
        w->cd[3][i] = 0x80;
        w->cd[4][i] = r1;
        w->cd[5][i] = g1;
        w->cd[6][i] = b1;
        w->cd[7][i] = 0x60;
        w->kd[i] = 0.0f;
    }
    w->ra_d = 5.0f;
    w->rb_d = 12.0f;
    w->ph_d = 0x555;
    w->amp_d = 1.05f;
    w->prog_d = 0;
    w->rate_d = 0x100;
    w->prog_r[0] = 0;
    w->prog_r[1] = -0x1000;
    w->prog_r[2] = -0x2000;
    w->prog_r[3] = -0x3000;
    w->prog_r[4] = -0x4000;
    w->prog_r[5] = -0x5000;
    w->rate_r = 0x400;
    w->r0_r = 2.0f;
    w->r1_r = 16.0f;
    w->w0_r = 4.0f;
    w->w1_r = 8.0f;
    w->s1ac[0] = 0x80;
    w->s1ac[1] = 0x40;
    w->s1ac[2] = 0;
    w->s1ac[3] = 0;
    w->s1ac[4] = 0x20;
    w->s1ac[5] = 0x40;
    for (k = 0; k < 6; k++) {
        switch (k) {
        case 0:
            r0 = 0x20; g0 = 0x40; b0 = 0xFF;
            break;
        case 1:
            r0 = 0x20; g0 = 0xFF; b0 = 0x40;
            break;
        case 2:
            r0 = 0xFF; g0 = 0x40; b0 = 0x20;
            break;
        case 3:
            r0 = 0xFF; g0 = 0xFF; b0 = 0x40;
            break;
        case 4:
            r0 = 0x70; g0 = 0x70; b0 = 0x80;
            break;
        default:
            r0 = 0xFF; g0 = 0x40; b0 = 0xFF;
            break;
        }
        w->cr[0][k] = r0;
        w->cr[1][k] = g0;
        w->cr[2][k] = b0;
        w->ar = 0x80;
    }
    for (m = 0; m < 6; m++) {
        w->prog_h[m] = 0;
        w->flag_h[m] = 0;
        switch (m) {
        case 0:
            r0 = 0x70; g0 = 0x70; b0 = 0x80; r1 = 0; g1 = 0x20; b1 = 0x80;
            break;
        case 1:
            r0 = 0x70; g0 = 0x80; b0 = 0x70; r1 = 0; g1 = 0x80; b1 = 0x20;
            break;
        case 2:
            r0 = 0x80; g0 = 0x70; b0 = 0x70; r1 = 0x80; g1 = 0x20; b1 = 0;
            break;
        case 3:
            r0 = 0x80; g0 = 0x80; b0 = 0x70; r1 = 0x80; g1 = 0x80; b1 = 0;
            break;
        case 4:
            r0 = 0x70; g0 = 0x70; b0 = 0x80; r1 = 0; g1 = 0x40; b1 = 0x80;
            break;
        default:
            r0 = 0x80; g0 = 0x70; b0 = 0x80; r1 = 0x80; g1 = 0x20; b1 = 0x80;
            break;
        }
        w->ch[0][m] = r0;
        w->ch[1][m] = g0;
        w->ch[2][m] = b0;
        w->ch2[0][m] = r1;
        w->ch2[1][m] = g1;
        w->ch2[2][m] = b1;
    }
    w->ah = 0xFF;
    w->rate_h = 0x800;
    w->spin_h = 0x150;
    w->rad_h = 24.0f;
    w->wa_h = 0.0f;
    w->wb_h = 1.0f;
    w->s204[0] = 0x80;
    w->s204[1] = 0x80;
    w->s204[2] = 0;
    w->s204[3] = 0;
    w->s204[4] = 0x20;
    w->s204[5] = 0x20;
    for (i = 0; i < 6; i++) {
        w->prog_l[i] = 0;
        switch (i) {
        case 0:
            r0 = 0x40; g0 = 0x40; b0 = 0x80; r1 = 0; g1 = 0x10; b1 = 0x80;
            break;
        case 1:
            r0 = 0x40; g0 = 0x80; b0 = 0x40; r1 = 0; g1 = 0x80; b1 = 0x10;
            break;
        case 2:
            r0 = 0x80; g0 = 0x40; b0 = 0x40; r1 = 0x80; g1 = 0x10; b1 = 0;
            break;
        case 3:
            r0 = 0x80; g0 = 0x80; b0 = 0x40; r1 = 0x80; g1 = 0x80; b1 = 0x10;
            break;
        case 4:
            r0 = 0x40; g0 = 0x40; b0 = 0x80; r1 = 0; g1 = 0x40; b1 = 0x80;
            break;
        default:
            r0 = 0x80; g0 = 0x40; b0 = 0x80; r1 = 0x80; g1 = 0x10; b1 = 0x80;
            break;
        }
        w->cl[0][i] = r0;
        w->cl[1][i] = g0;
        w->cl[2][i] = b0;
        w->cl[3][i] = r1;
        w->cl[4][i] = g1;
        w->cl[5][i] = b1;
        w->cl[6][i] = 0x80;
    }
    w->k0_l = 64.0f;
    w->k1_l = 10.0f;
    w->ph_l = 0x555;
    w->rate_l = 0x200;
    return ret;
}

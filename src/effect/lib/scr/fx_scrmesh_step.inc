/*
 * One frame of the b032 family's effect (b032, b034, b092, b170, b171): moves the end points to the host's (the
 * source only while the effect is open), aims the effect's transform along the line between them (the
 * beam's aim and matrix helpers) and keeps the matrix in the work area, places and draws the parts (orbit shell,
 * disc tables, wave pair, helix, the two swarms and the model shells, then the screen-space ribbon and the grid) on
 * a scratch area on the stack whose first words are the length of the line and a point along it (the trail head,
 * `fc` of the way), and advances the progress of every part: the 128 + 128 trail points (a point that passes
 * 0x4000 starts over and takes the head position or one of two end points), the ramps of the colours and the
 * 32 x 2 bands, the eight timed points of the finale. At stage 0xFFFF the effect closes. (The final test
 * `done == 2` can never be true, `done` is only ever 0 or 1: the original has it, and it is kept.)
 */
typedef struct FxScrMeshScratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ Vec head;
    /* 0x0010 */ u8 rest[0x3FB0 - 0x10];
} FxScrMeshScratch;

typedef struct FxScrMeshTop {
    /* 0x0000 */ u8 pad0[0x14];
    /* 0x0014 */ f32 prio;
    /* 0x0018 */ Vec src;
    /* 0x0024 */ Vec dst;
    /* 0x0030 */ Vec dir;
    /* 0x003C */ u8 pad3c[0x4];
    /* 0x0040 */ s32 tick;
    /* 0x0044 */ s32 stage;
    /* 0x0048 */ Vec ctr;
    /* 0x0054 */ u8 pad54[0x80 - 0x54];
    /* 0x0080 */ s32 a80;
    /* 0x0084 */ s32 r84;
    /* 0x0088 */ u8 pad88[0x90 - 0x88];
    /* 0x0090 */ s32 a90;
    /* 0x0094 */ s32 r94;
    /* 0x0098 */ s16 f98;
    /* 0x009A */ u8 pad9a[2];
    /* 0x009C */ s32 a9c;
    /* 0x00A0 */ u8 padA0[0xCC - 0xA0];
    /* 0x00CC */ Mtx mtx;
    /* 0x00FC */ s32 fc;
    /* 0x0100 */ s32 rfc;
    /* 0x0104 */ s32 a104;
    /* 0x0108 */ s32 r108;
    /* 0x010C */ u8 pad10c[0x2218 - 0x10C];
    /* 0x2218 */ s32 a2218;
    /* 0x221C */ s32 lim221c;
    /* 0x2220 */ s32 lim2220;
    /* 0x2224 */ u8 pad2224[0x2228 - 0x2224];
    /* 0x2228 */ s32 r2228;
    /* 0x222C */ s32 r222c;
    /* 0x2230 */ u8 pad2230[0x224C - 0x2230];
    /* 0x224C */ s32 pb[64];
    /* 0x234C */ s32 lapb[64];
    /* 0x244C */ s32 rate_b;
    /* 0x2450 */ u8 pad2450[0x25E4 - 0x2450];
    /* 0x25E4 */ Vec posd[8];
    /* 0x2644 */ u8 pad2644[0x2AF4 - 0x2644];
    /* 0x2AF4 */ s32 pd[8];
    /* 0x2B14 */ s32 rate_d;
    /* 0x2B18 */ u8 pad2b18[0x2B38 - 0x2B18];
    /* 0x2B38 */ Vec sel[2];
    /* 0x2B50 */ Vec posa[128];
    /* 0x3150 */ s32 pa[128];
    /* 0x3350 */ s16 lapa[128];
    /* 0x3450 */ u8 pad3450[0x3454 - 0x3450];
    /* 0x3454 */ s32 flag_a;
    /* 0x3458 */ s32 rate_a;
    /* 0x345C */ s32 step_a;
    /* 0x3460 */ u8 pad3460[0x34A8 - 0x3460];
    /* 0x34A8 */ Vec posc[128];
    /* 0x3AA8 */ s32 pc[128];
    /* 0x3CA8 */ s16 lapc[128];
    /* 0x3DA8 */ u8 pad3da8[0x3DAC - 0x3DA8];
    /* 0x3DAC */ s32 flag_c;
    /* 0x3DB0 */ s32 rate_c;
    /* 0x3DB4 */ s32 step_c;
} FxScrMeshTop;

struct FxOrbit64bWork;
struct FxOrbit64bScratch;
struct FxOrbit64bDrawWork;
struct FxDiscTabWork;
struct FxDiscTabScratch;
struct FxWavePairWork;
struct FxWavePairScratch;
struct FxHelix64Work;
struct FxHelix64Scratch;
struct FxHelix64DrawWork;
struct FxSwarm128Work;
struct FxSwarm128Scratch;
struct FxSwarm128DrawWork;
struct FxSwarm128bWork;
struct FxSwarm128bScratch;
struct FxModel8Work;
struct FxModel8Scratch;
struct FxModel8DrawWork;
struct FxSwarm128DrawWork_fxswarm128drawr3;
struct FxSwarm128Scratch_fxswarm128drawr3;
struct FxScrBandWork;
struct FxScrBandScratch;
struct FxScrGridWork;
struct FxScrGridScratch;
static void fx_orbit64b_place(void* unused, struct FxOrbit64bWork* w, struct FxOrbit64bScratch* s);
static void fx_disc_tables_place(void* unused, struct FxDiscTabWork* w, struct FxDiscTabScratch* s);
static void fx_wave_pair(void* unused, struct FxWavePairWork* w, struct FxWavePairScratch* s);
static void fx_helix64_place(void* unused, struct FxHelix64Work* w, struct FxHelix64Scratch* s);
static void fx_swarm128_place(void* unused, struct FxSwarm128Work* w, struct FxSwarm128Scratch* s);
static void fx_swarm128b_place(void* unused, struct FxSwarm128bWork* w, struct FxSwarm128bScratch* s);
static void fx_model8_mtx(FxWaveCtl* ctl, struct FxModel8Work* w, struct FxModel8Scratch* s);
static void fx_scrband_draw(FxWaveHost230* host, struct FxScrBandWork* w, struct FxScrBandScratch* s);
static void fx_helix64_draw(FxWaveHost230* host, struct FxHelix64DrawWork* w, struct FxHelix64Scratch* s);
static void fx_orbit64b_draw(FxWaveHost230* host, struct FxOrbit64bDrawWork* w, struct FxOrbit64bScratch* s);
static void fx_swarm128_draw(FxWaveHost230* host, struct FxSwarm128DrawWork* w, struct FxSwarm128Scratch* s);
static void fx_swarm128_draw_r3(FxWaveHost230* host, struct FxSwarm128DrawWork_fxswarm128drawr3* w,
                                struct FxSwarm128Scratch_fxswarm128drawr3* s);
static void fx_model8_draw(void* unused, struct FxModel8DrawWork* w, struct FxModel8Scratch* s);
static void fx_scrgrid_draw(void* unused, struct FxScrGridWork* w, struct FxScrGridScratch* s);

static void fx_scrmesh_step(FxWaveCtl* ctl, s32 unused, FxScrMeshTop* w)
{
    FxScrMeshScratch sc;
    Vec a;
    Vec b;
    GfxPrim dead;
    Vec vp;
    f32 d1;
    f32 d2;
    GfxOT* ot;
    s32 i;
    s32 fin;
    s32 done;

    ot = fn_800A1998();
    done = 0;
    w->ctr = ctl->src;
    w->dst = ctl->dst;
    if (w->stage < 0xFFFF) {
        w->src = ctl->src;
    }
    PSVECSubtract(&w->dst, &w->src, &w->dir);
    sc.len = PSVECMag(&w->dir);
    a = w->src;
    b = w->dst;
    fx_beam_aim(ctl, &a, &b);
    ctl->pos = w->src;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx);
    sc.head.x = w->src.x + w->dir.x * (f32)w->fc / 16384.0f;
    sc.head.y = w->src.y + w->dir.y * (f32)w->fc / 16384.0f;
    sc.head.z = w->src.z + w->dir.z * (f32)w->fc / 16384.0f;
    dead.flags = 0;
    dead.count_m1 = 0;
    dead.tag = 0x28;
    dead.tex_layers = 0;
    dead.vtx_prog = 0x9B;
    dead.next = NULL;
    fn_8009FAD4(&dead, 1);
    fn_800A2768(&w->src, ctl->view, &vp, &d1);
    fn_800A2768(&w->dst, ctl->view, &vp, &d2);
    if (d1 < d2) {
        w->prio = d1;
    } else {
        w->prio = 0.0f;
    }
    fn_800A0848(3, ot, -1);
    fx_orbit64b_place(ctl, (struct FxOrbit64bWork*)w, (struct FxOrbit64bScratch*)&sc);
    fx_disc_tables_place(ctl, (struct FxDiscTabWork*)w, (struct FxDiscTabScratch*)&sc);
    fx_wave_pair(ctl, (struct FxWavePairWork*)w, (struct FxWavePairScratch*)&sc);
    fx_helix64_place(ctl, (struct FxHelix64Work*)w, (struct FxHelix64Scratch*)&sc);
    fx_swarm128_place(ctl, (struct FxSwarm128Work*)w, (struct FxSwarm128Scratch*)&sc);
    fx_swarm128b_place(ctl, (struct FxSwarm128bWork*)w, (struct FxSwarm128bScratch*)&sc);
    fx_model8_mtx(ctl, (struct FxModel8Work*)w, (struct FxModel8Scratch*)&sc);
    fx_scrband_draw((FxWaveHost230*)ctl, (struct FxScrBandWork*)w, (struct FxScrBandScratch*)&sc);
    fx_helix64_draw((FxWaveHost230*)ctl, (struct FxHelix64DrawWork*)w, (struct FxHelix64Scratch*)&sc);
    fx_orbit64b_draw((FxWaveHost230*)ctl, (struct FxOrbit64bDrawWork*)w, (struct FxOrbit64bScratch*)&sc);
    fx_swarm128_draw((FxWaveHost230*)ctl, (struct FxSwarm128DrawWork*)w, (struct FxSwarm128Scratch*)&sc);
    fx_swarm128_draw_r3((FxWaveHost230*)ctl, (struct FxSwarm128DrawWork_fxswarm128drawr3*)w,
                        (struct FxSwarm128Scratch_fxswarm128drawr3*)&sc);
    fx_model8_draw(ctl, (struct FxModel8DrawWork*)w, (struct FxModel8Scratch*)&sc);
    fx_scrgrid_draw(ctl, (struct FxScrGridWork*)w, (struct FxScrGridScratch*)&sc);
    fn_800A0848(3, ot, (u32)(4.0f * w->prio));
    if (w->stage >= 0) {
        for (i = 0; i < 128; i++) {
            if (w->flag_a != 0 && w->pa[i] < 0) {
                w->pa[i] = 0x4000;
            } else {
                w->pa[i] = (w->step_a * w->tick + w->pa[i]) + w->rate_a;
            }
            if (w->pa[i] >= 0x4000) {
                if (w->flag_a == 0) {
                    w->pa[i] -= 0x4000;
                    w->posa[i] = w->sel[i % 2];
                    w->lapa[i] += 1;
                } else {
                    w->pa[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 0xFFFF) {
            w->a80 += w->r84;
            if (w->a80 >= 0x4000) {
                w->a80 = 0x4000;
            }
            if (w->stage >= 5) {
                w->a80 = 0x8000;
            }
        } else {
            w->a80 -= w->r84;
            if (w->a80 < 0) {
                w->a80 = 0;
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 5) {
            w->a2218 += w->r2228;
            if (w->lim221c <= w->a2218) {
                w->a2218 = w->lim221c;
            }
        } else {
            w->a2218 += w->r222c;
            if (w->lim2220 <= w->a2218) {
                w->a2218 = w->lim2220;
            }
        }
        if (w->stage >= 4) {
            w->fc += w->rfc;
            if (w->fc >= 0x4000) {
                w->fc = 0x4000;
                if (w->stage < 5) {
                    w->stage = 5;
                }
            }
        }
        if (w->stage < 0xFFFF) {
            w->a104 = 0x4000;
        } else {
            w->a104 -= w->r108;
            if (w->a104 <= 0) {
                w->a104 = 0;
            }
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 32; i++) {
            w->pb[i * 2] += w->rate_b;
            if (w->pb[i * 2] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->pb[i * 2] -= 0x4000;
                    w->lapb[i * 2] += 1;
                } else {
                    w->pb[i * 2] = 0x4000;
                }
            }
            w->pb[i * 2 + 1] += w->rate_b;
            if (w->pb[i * 2 + 1] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->pb[i * 2 + 1] -= 0x4000;
                    w->lapb[i * 2 + 1] += 1;
                } else {
                    w->pb[i * 2 + 1] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 128; i++) {
            if (w->flag_c != 0 && w->pc[i] < 0) {
                w->pc[i] = 0x4000;
            } else {
                w->pc[i] = (w->step_c * w->tick + w->pc[i]) + w->rate_c;
            }
            if (w->pc[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->pc[i] -= 0x4000;
                    w->posc[i] = sc.head;
                    if (w->stage >= 5) {
                        w->lapc[i] = 1;
                    }
                } else {
                    w->pc[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
            w->a90 += w->r94;
            if (w->a90 > 0x4000) {
                w->a90 = 0x4000;
                w->f98 = 1;
            }
        } else {
            w->a90 = 0x4000;
            w->a9c += w->r94 / 4;
            if (w->a9c >= 0x4000) {
                w->a9c = 0x4000;
            }
        }
    }
    fin = 0;
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
            ctl->running = 1;
        }
        for (i = 0; i < 4; i++) {
            w->pd[i * 2] += w->rate_d;
            if (w->pd[i * 2] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->pd[i * 2] -= 0x4000;
                    w->posd[i * 2] = ctl->p2;
                } else {
                    fin++;
                    w->pd[i * 2] = 0x4000;
                }
            }
            w->pd[i * 2 + 1] += w->rate_d;
            if (w->pd[i * 2 + 1] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->pd[i * 2 + 1] -= 0x4000;
                    w->posd[i * 2 + 1] = ctl->p2;
                } else {
                    fin++;
                    w->pd[i * 2 + 1] = 0x4000;
                }
            }
        }
        if (fin == 8) {
            done = 1;
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}

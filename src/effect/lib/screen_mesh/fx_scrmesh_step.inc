/*
 * One frame of the b032 family's effect (b032, b034, b092, b170, b171): moves the end points to the host's (the
 * source only while the effect is open), aims the effect's transform along the line between them (the
 * beam's aim and matrix helpers) and keeps the matrix in the work area, places and draws the parts (orbit shell,
 * disc tables, wave pair, helix, the two swarms and the model shells, then the screen-space ribbon and the grid) on
 * a scratch area on the stack whose first words are the length of the line and a point along it (the trail head,
 * `head_prog` of the way), and advances the progress of every part: the 128 + 128 trail points (a point that passes
 * 0x4000 starts over and takes the head position or one of two end points), the ramps of the colours and the
 * 32 x 2 bands, the eight timed points of the finale. At stage 0xFFFF the effect closes. (The final test
 * `done == 2` can never be true, `done` is only ever 0 or 1: the original has it, and it is kept.)
 */
typedef struct FxScrMeshScratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ Vec head;
    /* 0x0010 */ u8 rest[0x3FA0 - 0x10];
} FxScrMeshScratch;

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
struct FxSwarm128DrawR3Work;
struct FxSwarm128DrawR3Scratch;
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
static void fx_swarm128_draw_r3(FxWaveHost230* host, struct FxSwarm128DrawR3Work* w,
                                struct FxSwarm128DrawR3Scratch* s);
static void fx_model8_draw(void* unused, struct FxModel8DrawWork* w, struct FxModel8Scratch* s);
static void fx_scrgrid_draw(void* unused, struct FxScrGridWork* w, struct FxScrGridScratch* s);

static void fx_scrmesh_step(FxWaveCtl* ctl, s32 unused, FxScrMeshTop* w)
{
    FxScrMeshScratch scratch;
    Vec to;
    Vec from;
    FxPrim1 dead;
    f32 depth[2];
    GfxOT* ot;
    s32 i;
    s32 finished;
    s32 done;

    ot = gfx_get_ot();
    done = 0;
    w->ctr = ctl->src;
    w->dst = ctl->dst;
    if (w->stage < FX_STAGE_END) {
        w->src = ctl->src;
    }
    PSVECSubtract(&w->dst, &w->src, &w->dir);
    scratch.len = PSVECMag(&w->dir);
    from = w->src;
    to = w->dst;
    fx_beam_aim(ctl, &from, &to);
    ctl->pos = w->src;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx);
    scratch.head.x = w->src.x + w->dir.x * (f32)w->head_prog / 16384.0f;
    scratch.head.y = w->src.y + w->dir.y * (f32)w->head_prog / 16384.0f;
    scratch.head.z = w->src.z + w->dir.z * (f32)w->head_prog / 16384.0f;
    dead.hdr.flags = GFX_PRIM_POINTS;
    dead.hdr.count_m1 = 0;
    dead.hdr.tag = GFX_PRIM_SIZE_COLOR_POS_X1;
    dead.hdr.tex_layers = 0;
    dead.hdr.vtx_prog = GFX_VTX_PROG_COLOR_POS_X1;
    dead.hdr.next = NULL;
    prim_set_mtx(&dead.hdr, 1);
    math_world_to_view(&w->src, ctl->view, &dead.pos, &depth[0]);
    math_world_to_view(&w->dst, ctl->view, &dead.pos, &depth[1]);
    if (depth[0] < depth[1]) {
        w->prio = depth[0];
    } else {
        w->prio = 0.0f;
    }
    gfx_queue_tex_capture(3, ot, -1);
    fx_orbit64b_place(ctl, (struct FxOrbit64bWork*)w, (struct FxOrbit64bScratch*)&scratch);
    fx_disc_tables_place(ctl, (struct FxDiscTabWork*)w, (struct FxDiscTabScratch*)&scratch);
    fx_wave_pair(ctl, (struct FxWavePairWork*)w, (struct FxWavePairScratch*)&scratch);
    fx_helix64_place(ctl, (struct FxHelix64Work*)w, (struct FxHelix64Scratch*)&scratch);
    fx_swarm128_place(ctl, (struct FxSwarm128Work*)w, (struct FxSwarm128Scratch*)&scratch);
    fx_swarm128b_place(ctl, (struct FxSwarm128bWork*)w, (struct FxSwarm128bScratch*)&scratch);
    fx_model8_mtx(ctl, (struct FxModel8Work*)w, (struct FxModel8Scratch*)&scratch);
    fx_scrband_draw((FxWaveHost230*)ctl, (struct FxScrBandWork*)w, (struct FxScrBandScratch*)&scratch);
    fx_helix64_draw((FxWaveHost230*)ctl, (struct FxHelix64DrawWork*)w, (struct FxHelix64Scratch*)&scratch);
    fx_orbit64b_draw((FxWaveHost230*)ctl, (struct FxOrbit64bDrawWork*)w, (struct FxOrbit64bScratch*)&scratch);
    fx_swarm128_draw((FxWaveHost230*)ctl, (struct FxSwarm128DrawWork*)w, (struct FxSwarm128Scratch*)&scratch);
    fx_swarm128_draw_r3((FxWaveHost230*)ctl, (struct FxSwarm128DrawR3Work*)w,
                        (struct FxSwarm128DrawR3Scratch*)&scratch);
    fx_model8_draw(ctl, (struct FxModel8DrawWork*)w, (struct FxModel8Scratch*)&scratch);
    fx_scrgrid_draw(ctl, (struct FxScrGridWork*)w, (struct FxScrGridScratch*)&scratch);
    gfx_queue_tex_capture(3, ot, (u32)(4.0f * w->prio));
    if (w->stage >= 0) {
        for (i = 0; i < 128; i++) {
            if (w->flag_a != 0 && w->pa[i] < 0) {
                w->pa[i] = 0x4000;
            } else {
                w->pa[i] += w->step_a * w->tick + w->rate_a;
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
        if (w->stage < FX_STAGE_END) {
            w->ramp += w->ramp_rate;
            if (w->ramp >= 0x4000) {
                w->ramp = 0x4000;
            }
            if (w->stage >= 5) {
                w->ramp = 0x8000;
            }
        } else {
            w->ramp -= w->ramp_rate;
            if (w->ramp < 0) {
                w->ramp = 0;
            }
        }
    }
    if (w->stage >= 1) {
        if (w->stage < 5) {
            w->grow += w->grow_rate;
            if (w->grow_max <= w->grow) {
                w->grow = w->grow_max;
            }
        } else {
            w->grow += w->grow_rate2;
            if (w->grow_max2 <= w->grow) {
                w->grow = w->grow_max2;
            }
        }
        if (w->stage >= 4) {
            w->head_prog += w->head_rate;
            if (w->head_prog >= 0x4000) {
                w->head_prog = 0x4000;
                if (w->stage < 5) {
                    w->stage = 5;
                }
            }
        }
        if (w->stage < FX_STAGE_END) {
            w->fade = 0x4000;
        } else {
            w->fade -= w->fade_rate;
            if (w->fade <= 0) {
                w->fade = 0;
            }
        }
    }
    if (w->stage >= 1) {
        for (i = 0; i < 64; i++) {
            w->pb[i] += w->rate_b;
            if (w->pb[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->pb[i] -= 0x4000;
                    w->lapb[i] += 1;
                } else {
                    w->pb[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 4) {
        for (i = 0; i < 128; i++) {
            if (w->flag_c != 0 && w->pc[i] < 0) {
                w->pc[i] = 0x4000;
            } else {
                w->pc[i] += w->step_c * w->tick + w->rate_c;
            }
            if (w->pc[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->pc[i] -= 0x4000;
                    w->posc[i] = scratch.head;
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
        if (w->stage < FX_STAGE_END) {
            w->burst_prog += w->burst_rate;
            if (w->burst_prog > 0x4000) {
                w->burst_prog = 0x4000;
                w->burst_full = 1;
            }
        } else {
            w->burst_prog = 0x4000;
            w->burst_fade += w->burst_rate / 4;
            if (w->burst_fade >= 0x4000) {
                w->burst_fade = 0x4000;
            }
        }
    }
    finished = 0;
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END) {
            ctl->running = 1;
        }
        for (i = 0; i < 8; i++) {
            w->pd[i] += w->rate_d;
            if (w->pd[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->pd[i] -= 0x4000;
                    w->posd[i] = ctl->p2;
                } else {
                    finished++;
                    w->pd[i] = 0x4000;
                }
            }
        }
        if (finished == 8) {
            done = 1;
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}

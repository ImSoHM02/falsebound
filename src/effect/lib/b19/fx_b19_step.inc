/*
 * One frame of the b019 family's clock effect (b019, z010): sets up the transform of the effect twice from two point
 * pairs (the source and the destination, then the saved source and the destination again; the second matrix is kept
 * in the work area), places and draws the parts (clock, grid, orbit shell, flat rings, helix, halo, streams; the
 * scratch on the stack starts with the source, the destination, their difference and its length) and advances them:
 * the streams restart at the first target's attachment point until `stop` is set (their rate grows by `sacc` per
 * frame); from stage 1 the clock fades in (the grid's wave runs while it does) and, once broken up (mode 2), fades
 * out again while its parts drift; from stage 2 the time runs and the grid fades in, the flat rings grow (stage 2)
 * and shrink (stage 3 on); from stage 5 the orbit shell runs and the effect reports itself running; the halo grows
 * from stage 2 and the swarm fades in.
 */
struct FxB19GridWork;
struct FxB19GridScratch;
struct FxB19OrbitWork;
struct FxB19OrbitScratch;
struct FxRings2x2bWork;
struct FxRings2x2bScratch;
struct FxHelix64bWork_fxhelix64bplacer1;
struct FxHelix64bScratch_fxhelix64bplacer1;
struct FxHalo33Work_fxhalo33placer2;
struct FxHalo33Scratch_fxhalo33placer2;
struct FxSwarm128bWork_fxb19swarmplace;
struct FxSwarm128bScratch_fxb19swarmplace;
struct FxOrbit64cDrawWork_fxorbit64cdrawr1;
struct FxOrbit64cScratch_fxorbit64cdrawr1;
struct FxHalo33DrawWork_fxhalo33drawr1;
struct FxHalo33Scratch_fxhalo33drawr1;
struct FxB19RingsWork;
struct FxB19RingsScratch;
struct FxHelix64bDrawWork_fxhelix64bdrawr1;
struct FxHelix64bScratch_fxhelix64bdrawr1;
struct FxSwarm128DrawWork_fxswarm128drawr1;
struct FxSwarm128Scratch_fxswarm128drawr1;
static void fx_b19_grid_place(void* unused, struct FxB19GridWork* w, struct FxB19GridScratch* s);
static void fx_b19_orbit_place(void* unused, struct FxB19OrbitWork* w, struct FxB19OrbitScratch* s);
static void fx_rings2x2b_place(void* unused, struct FxRings2x2bWork* w, struct FxRings2x2bScratch* s);
static void fx_helix64b_place_r1(void* unused, struct FxHelix64bWork_fxhelix64bplacer1* w,
                                 struct FxHelix64bScratch_fxhelix64bplacer1* s);
static void fx_halo33_place_r2(void* unused, struct FxHalo33Work_fxhalo33placer2* w, struct FxHalo33Scratch_fxhalo33placer2* s);
static void fx_b19_swarm_place(void* unused, struct FxSwarm128bWork_fxb19swarmplace* w,
                               struct FxSwarm128bScratch_fxb19swarmplace* s);
static void fx_orbit64c_draw_r1(FxWaveHost230* host, struct FxOrbit64cDrawWork_fxorbit64cdrawr1* w,
                                struct FxOrbit64cScratch_fxorbit64cdrawr1* s);
static void fx_halo33_draw_r1(FxWaveHost230* host, struct FxHalo33DrawWork_fxhalo33drawr1* w, struct FxHalo33Scratch_fxhalo33drawr1* s);
static void fx_b19_rings_draw(FxWaveHost230* host, struct FxB19RingsWork* w, struct FxB19RingsScratch* s);
static void fx_helix64b_draw_r1(FxWaveHost230* host, struct FxHelix64bDrawWork_fxhelix64bdrawr1* w,
                                struct FxHelix64bScratch_fxhelix64bdrawr1* s);
static void fx_swarm128_draw_r1(FxWaveHost230* host, struct FxSwarm128DrawWork_fxswarm128drawr1* w,
                                struct FxSwarm128Scratch_fxswarm128drawr1* s);

static void fx_b19_step(FxWaveCtl* ctl, s32 unused, FxB19Work* w)
{
    FxB19Scratch sc;
    FxB19Scratch* sp = &sc;
    Vec b;
    Vec a;
    Vec b2;
    Vec a2;
    s32 i;
    s32 st;

    w->center = ctl->src;
    sc.src = ctl->src;
    sc.dst = ctl->dst;
    ctl->pos = sc.src;
    PSVECSubtract(&sp->dst, &sp->src, &sp->dir);
    sc.len = PSVECMag(&sp->dir);
    a = sc.src;
    b = sc.dst;
    fx_beam_aim(ctl, &a, &b);
    fx_beam_mtx(ctl);
    w->org.x = sp->dst.x;
    w->org.y = sp->dst.y;
    w->org.z = sp->dst.z;
    w->p.x = sc.src.x;
    w->p.y = sc.src.y;
    w->p.z = sc.src.z;
    ctl->pos = w->p;
    PSVECSubtract(&ctl->dst, &w->p, &w->d);
    w->dlen = PSVECMag(&w->d);
    a2 = w->p;
    b2 = ctl->dst;
    fx_beam_aim(ctl, &a2, &b2);
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx);
    fx_b19_clock_place(ctl, w, &sc);
    fx_b19_grid_place(ctl, (struct FxB19GridWork*)w, (struct FxB19GridScratch*)&sc);
    fx_b19_orbit_place(ctl, (struct FxB19OrbitWork*)w, (struct FxB19OrbitScratch*)&sc);
    fx_rings2x2b_place(ctl, (struct FxRings2x2bWork*)w, (struct FxRings2x2bScratch*)&sc);
    fx_helix64b_place_r1(ctl, (struct FxHelix64bWork_fxhelix64bplacer1*)w, (struct FxHelix64bScratch_fxhelix64bplacer1*)&sc);
    fx_halo33_place_r2(ctl, (struct FxHalo33Work_fxhalo33placer2*)w, (struct FxHalo33Scratch_fxhalo33placer2*)&sc);
    fx_b19_swarm_place(ctl, (struct FxSwarm128bWork_fxb19swarmplace*)w, (struct FxSwarm128bScratch_fxb19swarmplace*)&sc);
    fx_b19_hands_draw((FxWaveHost230*)ctl, w, &sc);
    fx_b19_grid_draw((FxWaveHost230*)ctl, w, &sc);
    fx_orbit64c_draw_r1((FxWaveHost230*)ctl, (struct FxOrbit64cDrawWork_fxorbit64cdrawr1*)w,
                        (struct FxOrbit64cScratch_fxorbit64cdrawr1*)&sc);
    fx_halo33_draw_r1((FxWaveHost230*)ctl, (struct FxHalo33DrawWork_fxhalo33drawr1*)w, (struct FxHalo33Scratch_fxhalo33drawr1*)&sc);
    fx_b19_rings_draw((FxWaveHost230*)ctl, (struct FxB19RingsWork*)w, (struct FxB19RingsScratch*)&sc);
    fx_helix64b_draw_r1((FxWaveHost230*)ctl, (struct FxHelix64bDrawWork_fxhelix64bdrawr1*)w,
                        (struct FxHelix64bScratch_fxhelix64bdrawr1*)&sc);
    fx_swarm128_draw_r1((FxWaveHost230*)ctl, (struct FxSwarm128DrawWork_fxswarm128drawr1*)w,
                        (struct FxSwarm128Scratch_fxswarm128drawr1*)&sc);
    if (w->stage >= 0) {
        for (i = 0; i < 128; i++) {
            if (w->stop != 0 && w->sprog[i] < 0) {
                w->sprog[i] = 0x4000;
            } else {
                w->sprog[i] += w->sacc * w->frame + w->srate;
            }
            if (w->sprog[i] >= 0x4000) {
                if (w->stop == 0) {
                    w->sprog[i] -= 0x4000;
                    w->sorg[i] = w->tip;
                } else {
                    w->sprog[i] = 0x4000;
                }
            }
        }
    }
    if (w->stage >= 1) {
        if (w->mode == 0) {
            w->prog += w->prog_rate;
            w->wave = 0;
            if (w->prog < 0x4000) {
                w->wave = 1;
                w->seed += w->seed_rate;
            }
            if (w->prog >= 0x4000) {
                w->prog = 0x4000;
            }
        }
        if (w->mode == 1 && w->stage == 5) {
            w->mode = 2;
        }
        if (w->mode > 1) {
            w->wave = 0;
            w->prog -= w->fade_rate;
            if (w->prog < 0) {
                w->prog = 0;
            }
            w->k_fc += w->fade_rate;
            if (w->k_fc >= 0x4000) {
                w->k_fc = 0x4000;
            }
            w->spin2 += w->spin2_rate;
        }
    }
    if (w->stage >= 2) {
        if (w->mode == 0) {
            w->time += w->time_rate;
            w->alpha_prog += w->alpha_rate;
            if (w->alpha_prog >= 0x4000) {
                w->alpha_prog = 0x4000;
            }
        }
        if (w->mode > 1) {
            w->spin += 0x1757;
            w->alpha_prog -= w->fade_rate;
            if (w->alpha_prog < 0) {
                w->alpha_prog = 0;
            }
        }
    }
    st = w->stage;
    if (st >= 2) {
        if (st < 3) {
            w->rprog += w->rrate;
            if (w->rprog >= 0x4000) {
                w->rprog = 0x4000;
            }
        } else {
            w->rprog -= w->rrate / 2;
            if (w->rprog < 0) {
                w->rprog = 0;
            }
        }
    }
    if (w->stage >= 5) {
        if (w->stage < 0xFFFF) {
            ctl->running = 1;
        }
        for (i = 0; i < 96; i++) {
            w->oprog[i] += w->orate;
            if (w->oprog[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->oprog[i] -= 0x4000;
                    w->olap[i] += 1;
                } else {
                    w->oprog[i] = 0x4000;
                }
            }
        }
        if (w->stage < 0xFFFF) {
            w->rprog2 += w->rrate;
            if (w->rprog2 >= 0x4000) {
                w->rprog2 = 0x4000;
            }
        } else {
            w->rprog2 -= w->rrate;
            if (w->rprog2 < 0) {
                w->rprog2 = 0;
            }
        }
    }
    st = w->stage;
    if (st >= 2) {
        if (st < 3) {
            w->hprog += w->hrate;
            if (w->hprog > 0x4000) {
                w->hprog = 0x4000;
                w->hdone = 1;
            }
        } else {
            w->hprog = 0x4000;
            w->hprog2 += w->hrate / 2;
            if (w->hprog2 >= 0x4000) {
                w->hprog2 = 0x4000;
            }
        }
    }
    if (w->stage >= 2) {
        w->wprog += w->wrate;
        if (w->wprog > 0x4000) {
            w->wprog = 0x4000;
        }
    }
    w->frame += 1;
}

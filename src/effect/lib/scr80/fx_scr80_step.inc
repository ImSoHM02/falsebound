/*
 * One frame of the scr80 family (b027, b028): fx_scrmesh_step with other parts and without the sort depth. The end
 * points are moved to the host's (the source only while the effect is open), the transform is aimed along the line
 * and kept in the work area, the parts are placed and drawn on the stack scratch (orbit shell, disc tables, wave pair,
 * helix, the two swarms and the model shells; then the disc, helix, orbit, swarm, sparks, screen copy and the mesh
 * band, all between two gfx_queue_tex_capture calls of slot 3), and the point light at the trail head is lit. The light's phase
 * becomes 1 from stage 4 and at once 2 while the stage is below 0xFFFF (an original slip: the light only ever fades,
 * from level 0, so it stays dark). Then the progress of every part advances as in fx_scrmesh_step (80 bands instead
 * of 64). (The final test `done == 2` can never be true, as in the b032 family.)
 */
struct FxOrbit64bPlaceR2Work;
struct FxOrbit64bPlaceR2Scratch;
struct FxDiscTabWork;
struct FxDiscTabScratch;
struct FxWavePairWork;
struct FxWavePairScratch;
struct FxHelix64Work;
struct FxHelix64Scratch;
struct FxSwarm128PlaceR1Work;
struct FxSwarm128PlaceR1Scratch;
struct FxScr80SwarmWork;
struct FxScr80SwarmScratch;
struct FxModel8MtxR3Work;
struct FxModel8MtxR3Scratch;
struct FxDiscDrawWork;
struct FxDiscDrawScratch;
struct FxScr80HelixDrawWork;
struct FxScr80OrbitDrawWork;
struct FxSwarm128DrawR2Work;
struct FxSwarm128DrawR2Scratch;
struct FxSparks128Work;
struct FxSparks128Scratch;
struct FxFnscreenDrawR2Work;
struct FxFnscreenDrawR2Scratch;
struct FxMbDrawR2Work;
struct FxMbDrawR2Scratch;
static void fx_orbit64b_place_r2(void* unused, struct FxOrbit64bPlaceR2Work* w,
                                 struct FxOrbit64bPlaceR2Scratch* s);
static void fx_disc_tables_place(void* unused, struct FxDiscTabWork* w, struct FxDiscTabScratch* s);
static void fx_wave_pair(void* unused, struct FxWavePairWork* w, struct FxWavePairScratch* s);
static void fx_helix64_place(void* unused, struct FxHelix64Work* w, struct FxHelix64Scratch* s);
static void fx_swarm128_place_r1(void* unused, struct FxSwarm128PlaceR1Work* w,
                                 struct FxSwarm128PlaceR1Scratch* s);
static void fx_scr80_swarm_place(void* unused, struct FxScr80SwarmWork* w, struct FxScr80SwarmScratch* s);
static void fx_model8_mtx_r3(FxWaveCtl* ctl, struct FxModel8MtxR3Work* w, struct FxModel8MtxR3Scratch* s);
static void fx_disc_draw(FxOrbView* view3d, struct FxDiscDrawWork* w, void* sv);
static void fx_scr80_helix_draw(FxWaveHost230* host, struct FxScr80HelixDrawWork* w, struct FxHelix64Scratch* s);
static void fx_scr80_orbit_draw(FxWaveHost230* host, struct FxScr80OrbitDrawWork* w,
                                struct FxOrbit64bPlaceR2Scratch* s);
static void fx_swarm128_draw_r2(FxWaveHost230* host, struct FxSwarm128DrawR2Work* w,
                                struct FxSwarm128DrawR2Scratch* s);
static void fx_sparks128_draw(FxWaveHost230* host, struct FxSparks128Work* w, struct FxSparks128Scratch* s);
static void fx_fnscreen_draw_r2(void* unused, struct FxFnscreenDrawR2Work* w,
                                struct FxFnscreenDrawR2Scratch* s);
static void fx_mb_draw_r2(void* unused, struct FxMbDrawR2Work* w, struct FxMbDrawR2Scratch* s);

static void fx_scr80_step(FxWaveCtl* ctl, s32 unused, FxScr80Top* w)
{
    static const HSD_LightPointDesc desc_tpl = { 0.99f, 3.5f, 2 };
    HSD_LightPointDesc desc;
    FxScr80Scratch sc;
    Vec beam_b;
    Vec beam_a;
    GfxOT* ot;
    s32 i;
    s32 fin;
    s32 done;

    ot = gfx_get_ot();
    done = 0;
    w->ctr = ctl->src;
    w->dst = ctl->dst;
    if (w->stage < FX_STAGE_END) {
        w->src = ctl->src;
    }
    PSVECSubtract(&w->dst, &w->src, &w->dir);
    sc.len = PSVECMag(&w->dir);
    beam_a = w->src;
    beam_b = w->dst;
    fx_beam_aim(ctl, &beam_a, &beam_b);
    ctl->pos = w->src;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    PSMTXCopy(ctl->full, w->mtx);
    sc.head.x = w->src.x + w->dir.x * (f32)w->head_prog / 16384.0f;
    sc.head.y = w->src.y + w->dir.y * (f32)w->head_prog / 16384.0f;
    sc.head.z = w->src.z + w->dir.z * (f32)w->head_prog / 16384.0f;
    gfx_queue_tex_capture(3, ot, -1);
    fx_orbit64b_place_r2(ctl, (struct FxOrbit64bPlaceR2Work*)w, (struct FxOrbit64bPlaceR2Scratch*)&sc);
    fx_disc_tables_place(ctl, (struct FxDiscTabWork*)w, (struct FxDiscTabScratch*)&sc);
    fx_wave_pair(ctl, (struct FxWavePairWork*)w, (struct FxWavePairScratch*)&sc);
    fx_helix64_place(ctl, (struct FxHelix64Work*)w, (struct FxHelix64Scratch*)&sc);
    fx_swarm128_place_r1(ctl, (struct FxSwarm128PlaceR1Work*)w, (struct FxSwarm128PlaceR1Scratch*)&sc);
    fx_scr80_swarm_place(ctl, (struct FxScr80SwarmWork*)w, (struct FxScr80SwarmScratch*)&sc);
    fx_model8_mtx_r3(ctl, (struct FxModel8MtxR3Work*)w, (struct FxModel8MtxR3Scratch*)&sc);
    fx_disc_draw((FxOrbView*)ctl, (struct FxDiscDrawWork*)w, (struct FxDiscDrawScratch*)&sc);
    fx_scr80_helix_draw((FxWaveHost230*)ctl, (struct FxScr80HelixDrawWork*)w, (struct FxHelix64Scratch*)&sc);
    fx_scr80_orbit_draw((FxWaveHost230*)ctl, (struct FxScr80OrbitDrawWork*)w, (struct FxOrbit64bPlaceR2Scratch*)&sc);
    fx_swarm128_draw_r2((FxWaveHost230*)ctl, (struct FxSwarm128DrawR2Work*)w,
                        (struct FxSwarm128DrawR2Scratch*)&sc);
    fx_sparks128_draw((FxWaveHost230*)ctl, (struct FxSparks128Work*)w, (struct FxSparks128Scratch*)&sc);
    fx_fnscreen_draw_r2(ctl, (struct FxFnscreenDrawR2Work*)w, (struct FxFnscreenDrawR2Scratch*)&sc);
    fx_mb_draw_r2(ctl, (struct FxMbDrawR2Work*)w, (struct FxMbDrawR2Scratch*)&sc);
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage < FX_STAGE_DONE) {
        GXColor col;

        desc = desc_tpl;
        w->light_pos = sc.head;
        if (w->light_ph == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x1000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_ph == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x300;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_ph = 0;
                }
            }
        }
        col.r = (w->lcol[0] * w->light_lv) / 16384;
        col.g = (w->lcol[1] * w->light_lv) / 16384;
        col.b = (w->lcol[2] * w->light_lv) / 16384;
        col.a = 0xFF;
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 4 && w->light_ph == 0) {
        w->light_ph = 1;
    }
    if (w->stage < FX_STAGE_END && w->light_ph == 1) {
        w->light_ph = 2;
    }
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
        for (i = 0; i < 80; i++) {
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
    fin = 0;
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
                    fin++;
                    w->pd[i] = 0x4000;
                }
            }
        }
        if (fin == 8) {
            done = 1;
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}

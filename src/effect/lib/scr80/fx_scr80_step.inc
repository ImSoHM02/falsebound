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
struct FxOrbit64bWork_fxorbit64bplacer2;
struct FxOrbit64bScratch_fxorbit64bplacer2;
struct FxDiscTabWork;
struct FxDiscTabScratch;
struct FxWavePairWork;
struct FxWavePairScratch;
struct FxHelix64Work;
struct FxHelix64Scratch;
struct FxSwarm128Work_fxswarm128placer1;
struct FxSwarm128Scratch_fxswarm128placer1;
struct FxScr80SwarmWork;
struct FxScr80SwarmScratch;
struct FxModel8Work_fxmodel8mtxr3;
struct FxModel8Scratch_fxmodel8mtxr3;
struct FxDiscDrawWork;
struct FxDiscDrawScratch;
struct FxScr80HelixDrawWork;
struct FxScr80OrbitDrawWork;
struct FxSwarm128DrawWork_fxswarm128drawr2;
struct FxSwarm128Scratch_fxswarm128drawr2;
struct FxSparks128Work;
struct FxSparks128Scratch;
struct FxFnScreenDrawWork_fxfnscreendrawr2;
struct FxFnScreenScratch_fxfnscreendrawr2;
struct FxMbWork_fxmbdrawr2;
struct FxMbScratch_fxmbdrawr2;
static void fx_orbit64b_place_r2(void* unused, struct FxOrbit64bWork_fxorbit64bplacer2* w,
                                 struct FxOrbit64bScratch_fxorbit64bplacer2* s);
static void fx_disc_tables_place(void* unused, struct FxDiscTabWork* w, struct FxDiscTabScratch* s);
static void fx_wave_pair(void* unused, struct FxWavePairWork* w, struct FxWavePairScratch* s);
static void fx_helix64_place(void* unused, struct FxHelix64Work* w, struct FxHelix64Scratch* s);
static void fx_swarm128_place_r1(void* unused, struct FxSwarm128Work_fxswarm128placer1* w,
                                 struct FxSwarm128Scratch_fxswarm128placer1* s);
static void fx_scr80_swarm_place(void* unused, struct FxScr80SwarmWork* w, struct FxScr80SwarmScratch* s);
static void fx_model8_mtx_r3(FxWaveCtl* ctl, struct FxModel8Work_fxmodel8mtxr3* w, struct FxModel8Scratch_fxmodel8mtxr3* s);
static void fx_disc_draw(FxOrbView* view3d, struct FxDiscDrawWork* w, struct FxDiscDrawScratch* s);
static void fx_scr80_helix_draw(FxWaveHost230* host, struct FxScr80HelixDrawWork* w, struct FxHelix64Scratch* s);
static void fx_scr80_orbit_draw(FxWaveHost230* host, struct FxScr80OrbitDrawWork* w,
                                struct FxOrbit64bScratch_fxorbit64bplacer2* s);
static void fx_swarm128_draw_r2(FxWaveHost230* host, struct FxSwarm128DrawWork_fxswarm128drawr2* w,
                                struct FxSwarm128Scratch_fxswarm128drawr2* s);
static void fx_sparks128_draw(FxWaveHost230* host, struct FxSparks128Work* w, struct FxSparks128Scratch* s);
static void fx_fnscreen_draw_r2(void* unused, struct FxFnScreenDrawWork_fxfnscreendrawr2* w,
                                struct FxFnScreenScratch_fxfnscreendrawr2* s);
static void fx_mb_draw_r2(void* unused, struct FxMbWork_fxmbdrawr2* w, struct FxMbScratch_fxmbdrawr2* s);

static void fx_scr80_step(FxWaveCtl* ctl, s32 unused, FxScr80Top* w)
{
    FxScr80Scratch sc;
    Vec a;
    Vec b;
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
    gfx_queue_tex_capture(3, ot, -1);
    fx_orbit64b_place_r2(ctl, (struct FxOrbit64bWork_fxorbit64bplacer2*)w, (struct FxOrbit64bScratch_fxorbit64bplacer2*)&sc);
    fx_disc_tables_place(ctl, (struct FxDiscTabWork*)w, (struct FxDiscTabScratch*)&sc);
    fx_wave_pair(ctl, (struct FxWavePairWork*)w, (struct FxWavePairScratch*)&sc);
    fx_helix64_place(ctl, (struct FxHelix64Work*)w, (struct FxHelix64Scratch*)&sc);
    fx_swarm128_place_r1(ctl, (struct FxSwarm128Work_fxswarm128placer1*)w, (struct FxSwarm128Scratch_fxswarm128placer1*)&sc);
    fx_scr80_swarm_place(ctl, (struct FxScr80SwarmWork*)w, (struct FxScr80SwarmScratch*)&sc);
    fx_model8_mtx_r3(ctl, (struct FxModel8Work_fxmodel8mtxr3*)w, (struct FxModel8Scratch_fxmodel8mtxr3*)&sc);
    fx_disc_draw((FxOrbView*)ctl, (struct FxDiscDrawWork*)w, (struct FxDiscDrawScratch*)&sc);
    fx_scr80_helix_draw((FxWaveHost230*)ctl, (struct FxScr80HelixDrawWork*)w, (struct FxHelix64Scratch*)&sc);
    fx_scr80_orbit_draw((FxWaveHost230*)ctl, (struct FxScr80OrbitDrawWork*)w, (struct FxOrbit64bScratch_fxorbit64bplacer2*)&sc);
    fx_swarm128_draw_r2((FxWaveHost230*)ctl, (struct FxSwarm128DrawWork_fxswarm128drawr2*)w,
                        (struct FxSwarm128Scratch_fxswarm128drawr2*)&sc);
    fx_sparks128_draw((FxWaveHost230*)ctl, (struct FxSparks128Work*)w, (struct FxSparks128Scratch*)&sc);
    fx_fnscreen_draw_r2(ctl, (struct FxFnScreenDrawWork_fxfnscreendrawr2*)w, (struct FxFnScreenScratch_fxfnscreendrawr2*)&sc);
    fx_mb_draw_r2(ctl, (struct FxMbWork_fxmbdrawr2*)w, (struct FxMbScratch_fxmbdrawr2*)&sc);
    gfx_queue_tex_capture(3, ot, 0);
    if (w->stage < 0x10000) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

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
        fn_800A46E4(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    if (w->stage >= 4 && w->light_ph == 0) {
        w->light_ph = 1;
    }
    if (w->stage < 0xFFFF && w->light_ph == 1) {
        w->light_ph = 2;
    }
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
        for (i = 0; i < 40; i++) {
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

/*
 * One frame of the duet family (template; the module's thin wrapper defines DUET_STEP, its name, and DUET_PAIRS_DRAW,
 * the module's copy of the spark-pair draw). Every shot is aimed at the target as in the volley step (fx_volley_aim,
 * fx_beam_mtx). Then the streaks (until stage 0xFFFE), the motes, the discs and the rings are placed and drawn, and
 * from stage 5 the impact's sparks and orbs too; the point light at the target rises while the impact runs and fades
 * when it ends. A mote that arrives at 0x4000 restarts at its shot's start point while the shot's streak stage is below
 * 10; after that it restarts as a kind-1 mote until the stage reaches 0xFFFF and is counted afterwards. A ring restarts
 * at its shot's disc unless the shot is over. When the motes and either the sparks or the orbs are over the stage
 * becomes 0x10000.
 */
#ifndef DUET_AIM_DEFINED
#define DUET_AIM_DEFINED
/* The volley step's aim (fx_volley_aim): the controller's two angles of the line from pa to pb. */
static inline void fx_duet_aim(FxWaveCtl* ctl, Vec* pa, Vec* pb)
{
    Vec b;
    Vec a;
    Vec d;
    f32 len;

    a = *pa;
    b = *pb;

    PSVECSubtract(&b, &a, &d);
    len = fx_sqrtf(d.x * d.x + d.z * d.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, d.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(d.x, d.z) / 3.1415927f);
    ctl->rz = 0;
}
#endif

static void DUET_STEP(FxWaveCtl* ctl, s32 cmd, FxDuetWork* w)
{
    FxDuetScratch sc;
    s32 i;
    s32 j;
    s32 done;
    s32 fin;
    s32 n;
    s32 m;

    fn_800A1998();
    done = 0;
    fin = 0;
    for (i = 0; i < w->count; i++) {
        w->dst = ctl->dst;
        PSVECSubtract(&w->dst, &w->pos[i], &w->dir);
        sc.len[i] = PSVECMag(&w->dir);
        fx_duet_aim(ctl, &w->pos[i], &w->dst);
        ctl->pos = w->pos[i];
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->mtx[i]);
    }
    if (w->stage < 0xFFFE) {
        fx_streaks_place(ctl, (struct FxStreaksWork*)w, (struct FxStreaksScratch*)&sc);
    }
    fx_duet_motes_place(ctl, w, &sc);
    fx_duet_place(ctl, w, &sc);
    fx_duet_rings_place(ctl, w, &sc);
    if (w->stage >= 5) {
        fx_pairs128_place_r2(ctl, (struct FxPairs128Work_fxpairs128placer2*)w, (struct FxPairs128Scratch_fxpairs128placer2*)&sc);
        fx_motes96_place(ctl, (struct FxMotes96Work*)w, (struct FxMotes96Scratch*)&sc);
    }
    if (w->stage < 0xFFFE) {
        fx_duet_streaks_draw(ctl, w, &sc);
    }
    fx_duet_motes_draw(ctl, w, &sc);
    fx_volley_disc_draw_r2(ctl, (struct FxVolleyWork_fxvolleydiscdrawr2*)w, (struct FxVolleyScratch_fxvolleydiscdrawr2*)&sc);
    if (w->stage >= 5) {
        DUET_PAIRS_DRAW((FxWaveHost230*)ctl, (void*)w, (void*)&sc);
        fx_orbs3_draw_r2((FxOrbView*)ctl, (struct FxOrbs3Work_fxorbs3drawr2*)w, (struct FxOrbs3Scratch_fxorbs3drawr2*)&sc);
    }
    if (w->stage < 0x10000) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        w->light_pos = w->dst;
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
        fn_800A3740(w->light_slot);
    }
    for (i = 0; i < w->count; i++) {
        if (w->on[i] != 0) {
            for (j = 0; j < 64; j++) {
                if (0xFFFF <= w->stage && w->prog_m[i][j] < 0) {
                    w->prog_m[i][j] = 0x4000;
                } else if (w->kind_m[i][j] == 0) {
                    w->prog_m[i][j] = w->rate_m + (w->acc_m * w->frame + w->prog_m[i][j]);
                } else {
                    w->prog_m[i][j] += w->rate_m;
                }
                if (w->prog_m[i][j] >= 0x4000) {
                    if (w->on[i] < 10) {
                        w->prog_m[i][j] -= 0x4000;
                        w->org_m[i][j] = w->pos[i];
                    } else if (w->stage < 0xFFFF) {
                        w->prog_m[i][j] -= 0x4000;
                        w->org_m[i][j] = w->pos[i];
                        w->kind_m[i][j] = 1;
                    } else {
                        done++;
                        w->prog_m[i][j] = 0x4000;
                    }
                }
            }
        }
    }
    if (done == 0x40) {
        fin = 1;
    }
    n = 0;
    for (i = 0; i < w->count; i++) {
        if (w->on[i] != 0) {
            if (w->hit[i] < 0x4000) {
                w->hit[i] += w->rate_fly;
            } else {
                w->hit[i] += w->rate_hit;
            }
            if (0x8000 <= w->hit[i]) {
                w->hit[i] = 0x8000;
            }
        }
    }
    for (i = 0; i < w->count; i++) {
        for (j = 0; j < 2; j++) {
            if (w->hit[i] >= 0) {
                w->prog_r[i][j] += w->rate_r;
            }
            if (w->prog_r[i][j] >= 0x4000) {
                if (0x8000 <= w->hit[i]) {
                    w->prog_r[i][j] = 0x4000;
                } else {
                    w->prog_r[i][j] -= 0x4000;
                }
                w->org_r[i][j] = sc.pos[i];
            }
        }
    }
    if (w->stage >= 5) {
        ctl->running = 1;
        if (0xFFFF <= w->stage) {
            ctl->running = 0;
        }
        if (0xFFFF <= w->stage) {
            w->light_ph = 2;
        } else if (w->light_ph == 0) {
            w->light_ph = 1;
        }
        for (i = 0; i < 128; i++) {
            if (0xFFFF <= w->stage && w->prog_p[i] < 0) {
                w->prog_p[i] = 0x4000;
            } else {
                w->prog_p[i] = w->rate_p + (w->acc_p * w->frame + w->prog_p[i]);
            }
            if (w->prog_p[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog_p[i] -= 0x4000;
                    w->start_p[i] = w->dst;
                    w->lap_p[i]++;
                } else {
                    n++;
                    w->prog_p[i] = 0x4000;
                }
            }
        }
        if (n == 0x80) {
            fin++;
        }
        m = 0;
        for (i = 0; i < 96; i++) {
            if (0xFFFF <= w->stage && w->prog_o[i] < 0) {
                w->prog_o[i] = 0x4000;
            } else {
                w->prog_o[i] = w->rate_o + (w->acc_o * w->frame + w->prog_o[i]);
            }
            if (w->prog_o[i] > 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog_o[i] -= 0x4000;
                    w->start_o[i] = w->dst;
                    w->lap_o[i]++;
                } else {
                    m++;
                    w->prog_o[i] = 0x4000;
                }
            }
        }
        if (m == 0x60) {
            fin++;
        }
    }
    w->frame++;
    if (fin == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}

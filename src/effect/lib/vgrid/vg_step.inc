/*
 * One frame of the vgrid family (template; the wrapper defines VG_STEP, VG_WORK, VG_SCRATCH, the callees VG_PLACE,
 * VG_TRAIL2_PLACE, VG_GRID_PLACE, VG_TRAIL1_DRAW, VG_TRAIL2_DRAW, VG_GRID_DRAW, and for b107 VG_SPARKS with
 * VG_SPARKS_PLACE and VG_SPARKS_DRAW). Every shot is aimed at the target like the volley's (a shot that has not left
 * yet starts again from the controller's source), then the parts are placed and drawn. A moving shot's progress runs at
 * rate_fly up to 0x4000 and at rate_hit up to 0x8000; a trail sprite that arrives at 0x4000 restarts (trail 2 at the
 * shot's disc point) unless the shot is over. From stage 1 the grid rows and points run; they stop at 0x4000 once the
 * stage reaches 0xFFFF (the points once every row has stopped). When both trails, the rows and the points are over,
 * the stage becomes 0x10000.
 */
static inline void fx_vgrid_aim(FxWaveCtl* ctl, Vec* pa, Vec* pb)
{
    Vec beam_dir;
    Vec beam_a;
    Vec beam_b;
    f32 len;

    beam_a = *pa;
    beam_b = *pb;

    PSVECSubtract(&beam_b, &beam_a, &beam_dir);
    len = fx_sqrtf(beam_dir.x * beam_dir.x + beam_dir.z * beam_dir.z);
    ctl->rx = (s32)(32768.0f * fx_atan2(len, beam_dir.y) / 3.1415927f);
    ctl->ry = (s32)(32768.0f * fx_atan2(beam_dir.x, beam_dir.z) / 3.1415927f);
    ctl->rz = 0;
}

static void VG_STEP(FxWaveCtl* ctl, s32 cmd, VG_WORK* w)
{
    VG_SCRATCH sc;
    s32 i;
    s32 k;
    s32 m;
    s32 j;
    s32 fin;
    s32 rows;
    s32 done;

    gfx_get_ot();
    fin = 0;
    rows = 0;
    for (k = 0; k < w->count; k++) {
        w->dst = ctl->dst;
        if (w->hit[k] <= 0) {
            w->pos[k] = ctl->src;
        }
        PSVECSubtract(&w->dst, &w->pos[k], &w->dir);
        sc.len[k] = PSVECMag(&w->dir);
        fx_vgrid_aim(ctl, &w->pos[k], &w->dst);
        ctl->pos = w->pos[k];
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->mtx[k]);
    }
    VG_PLACE(ctl, w, &sc);
    VG_TRAIL2_PLACE(ctl, (void*)w, (void*)&sc);
    VG_GRID_PLACE((void*)ctl, (void*)w, (void*)&sc);
#ifdef VG_SPARKS
    VG_SPARKS_PLACE(ctl, w, &sc);
#endif
    VG_TRAIL1_DRAW(ctl, w, &sc);
    VG_TRAIL2_DRAW(ctl, w, &sc);
    VG_GRID_DRAW(ctl, w, &sc);
#ifdef VG_SPARKS
    VG_SPARKS_DRAW((FxWaveHost230*)ctl, (void*)w, (void*)&sc);
#endif
    for (m = 0; m < w->count; m++) {
        if (w->go[m] != 0) {
            if (w->hit[m] < 0x4000) {
                w->hit[m] += w->rate_fly;
            } else {
                w->hit[m] += w->rate_hit;
            }
            if (0x8000 <= w->hit[m]) {
                w->hit[m] = 0x8000;
            }
        }
    }
    done = 0;
    for (i = 0; i < w->count; i++) {
        for (j = 0; j < 32; j++) {
            if (w->hit[i] >= 0) {
                w->prog1[i][j] += w->rate1;
            }
            if (w->prog1[i][j] >= 0x4000) {
                if (0x8000 <= w->hit[i]) {
                    w->prog1[i][j] = 0x4000;
                    done++;
                } else {
                    w->prog1[i][j] -= 0x4000;
                }
            }
        }
    }
    if (done == w->count * 32) {
        fin = 1;
    }
    done = 0;
    for (i = 0; i < w->count; i++) {
        for (j = 0; j < 64; j++) {
            if (w->hit[i] >= 0) {
                w->prog2[i][j] += w->rate2;
            }
            if (w->prog2[i][j] >= 0x4000) {
                if (0x8000 <= w->hit[i]) {
                    done++;
                    w->prog2[i][j] = 0x4000;
                } else {
                    w->prog2[i][j] -= 0x4000;
                }
                w->org2[i][j] = w->disc[i];
            }
        }
    }
    if (done == w->count * 64) {
        fin++;
    }
    done = 0;
    if (w->stage >= 1) {
        ctl->running = 1;
        if (FX_STAGE_END <= w->stage) {
            ctl->running = 0;
        }
        for (i = 0; i < 24; i++) {
            w->row_prog[i] += w->row_rate;
            if (w->row_prog[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->row_prog[i] -= 0x4000;
                } else {
                    w->row_prog[i] = 0x4000;
                    done++;
                }
            }
        }
        if (done == 24) {
            rows = 1;
            fin++;
        }
        done = 0;
        for (i = 0; i < 24; i++) {
            for (j = 0; j < 16; j++) {
                w->prog_b[i][j] += w->g_rate;
                if (w->prog_b[i][j] >= 0x4000) {
                    if (rows == 0) {
                        w->prog_b[i][j] -= 0x4000;
                    } else {
                        w->prog_b[i][j] = 0x4000;
                        done++;
                    }
                    w->prog_a[i][j] = w->row_prog[i];
                }
            }
        }
        if (done == 0x180) {
            fin++;
        }
    }
#ifdef VG_SPARKS
    done = 0;
    if (w->sp_mode != 0) {
        for (i = 0; i < 128; i++) {
            if (w->sp_mode == 2 && w->sp_prog[i] < 0) {
                w->sp_prog[i] = 0x4000;
            } else {
                w->sp_prog[i] += w->sp_acc * w->sp_frame + w->sp_rate;
            }
            if (w->sp_prog[i] >= 0x4000) {
                if (w->sp_mode == 1) {
                    w->sp_prog[i] -= 0x4000;
                    w->sp_lap[i]++;
                }
                if (w->sp_mode == 2) {
                    done++;
                    w->sp_prog[i] = 0x4000;
                }
            }
        }
    }
    if (done == 0x80) {
        w->sp_mode = 0;
    }
#endif
    w->frame++;
#ifdef VG_SPARKS
    w->sp_frame++;
#endif
    if (fin == 4) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}

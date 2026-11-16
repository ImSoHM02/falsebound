/*
 * One frame of the volley family (template; the module's thin wrapper defines VLY_STEP, its name, and VLY_PAIRS_DRAW,
 * the module's copy of the spark-pair draw). Every shot is aimed at the target: its distance goes to the scratch and
 * its matrix is built as the controller builds its own (start point, the two angles of the line to the target, unit
 * scale). Then the shots and their trails are placed and drawn, and once the shots have hit (stage 5) the impact
 * sparks and orbs too; the point light at the target rises while the impact runs and fades when it ends. A shot's
 * progress runs at rate_fly up to 0x4000 (the flight) and at rate_hit up to 0x8000 (the impact); a trail sprite that
 * arrives at 0x4000 restarts at the shot's disc unless the shot is over. The impact's sparks and orbs restart at the
 * target until the stage reaches 0xFFFF and are counted afterwards; when both groups are over the stage becomes
 * 0x10000.
 */
static inline void fx_volley_aim(FxWaveCtl* ctl, Vec* pa, Vec* pb)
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

static void VLY_STEP(FxWaveCtl* ctl, s32 cmd, FxVolleyWork* w)
{
    FxVolleyScratch sc;
    FxVolleyScratch* sp = &sc;
    s32 i;
    s32 j;
    s32 fin;
    s32 n;

    gfx_get_ot();
    n = 0;
    fin = 0;
    for (i = 0; i < w->count; i++) {
        w->dst = ctl->dst;
        PSVECSubtract(&w->dst, &w->pos[i], &w->dir);
        sp->len[i] = PSVECMag(&w->dir);
        fx_volley_aim(ctl, &w->pos[i], &w->dst);
        ctl->pos = w->pos[i];
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->mtx[i]);
    }
    fx_volley_place(ctl, w, &sc);
    fx_volley_trail_place(ctl, w, &sc);
    if (w->stage >= 5) {
        fx_volley_sparks_place(ctl, w, &sc);
        fx_motes96_place_r1(ctl, (struct FxMotes96PlaceR1Work*)w, (struct FxMotes96PlaceR1Scratch*)&sc);
    }
    fx_volley_disc_draw(ctl, w, &sc);
    fx_volley_trail_draw(ctl, w, &sc);
    if (w->stage >= 5) {
        VLY_PAIRS_DRAW((FxWaveHost230*)ctl, (void*)w, (void*)&sc);
        fx_orbs3_draw_r3((FxOrbView*)ctl, (struct FxOrbs3DrawR3Work*)w, (struct FxOrbs3DrawR3Scratch*)&sc);
    }
    if (w->stage < FX_STAGE_DONE) {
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
        light_set_point(w->light_slot, w->light_flags, &col, &w->light_pos, &desc);
        light_begin(w->light_slot);
    }
    for (i = 0; i < w->count; i++) {
        if (w->hit[i] < 0x4000) {
            w->hit[i] += w->rate_fly;
        } else {
            w->hit[i] += w->rate_hit;
        }
        if (0x8000 <= w->hit[i]) {
            w->hit[i] = 0x8000;
        }
    }
    for (i = 0; i < w->count; i++) {
        for (j = 0; j < 32; j++) {
            if (w->hit[i] >= 0) {
                w->prog_t[i][j] += w->rate_t;
            }
            if (w->prog_t[i][j] >= 0x4000) {
                if (0x8000 <= w->hit[i]) {
                    w->prog_t[i][j] = 0x4000;
                } else {
                    w->prog_t[i][j] -= 0x4000;
                }
                w->org[i][j] = sp->pos[i];
            }
        }
    }
    if (w->stage >= 5) {
        ctl->running = 1;
        if (FX_STAGE_END <= w->stage) {
            ctl->running = 0;
        }
        if (FX_STAGE_END <= w->stage) {
            w->light_ph = 2;
        } else if (w->light_ph == 0) {
            w->light_ph = 1;
        }
        for (i = 0; i < 128; i++) {
            if (FX_STAGE_END <= w->stage && w->prog_m[i] < 0) {
                w->prog_m[i] = 0x4000;
            } else {
                w->prog_m[i] += w->acc_m * w->frame + w->rate_m;
            }
            if (w->prog_m[i] >= 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog_m[i] -= 0x4000;
                    w->start_m[i] = w->dst;
                    w->lap_m[i]++;
                } else {
                    n++;
                    w->prog_m[i] = 0x4000;
                }
            }
        }
        if (n == 0x80) {
            fin = 1;
        }
        n = 0;
        for (i = 0; i < 96; i++) {
            if (FX_STAGE_END <= w->stage && w->prog_o[i] < 0) {
                w->prog_o[i] = 0x4000;
            } else {
                w->prog_o[i] += w->acc_o * w->frame + w->rate_o;
            }
            if (w->prog_o[i] > 0x4000) {
                if (w->stage < FX_STAGE_END) {
                    w->prog_o[i] -= 0x4000;
                    w->start_o[i] = w->dst;
                    w->lap_o[i]++;
                } else {
                    n++;
                    w->prog_o[i] = 0x4000;
                }
            }
        }
        if (n == 0x60) {
            fin++;
        }
    }
    w->frame++;
    if (fin == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}

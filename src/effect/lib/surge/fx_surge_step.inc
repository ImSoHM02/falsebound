/*
 * One frame of the surge effects (b132; FxSurgeWork): takes the end points, places and draws the streak (until stage
 * 0xFFFE), the sparks, the pulses and the bursts on a scratch area on the stack, lights the scene from the source and
 * the target on alternate frames (the light rises while bursts restart and falls once they stop) and advances the
 * state. A spark moves by `rate` (plus rate_f times the frame for the first kind); one that runs past the end restarts
 * at the source (as the second kind from stage 0xFFFE) or, from stage 0xFFFF, stops. Once the pulses have arrived the
 * bursts run: each one's ring and strips advance and, while the stage is below 0xFFFE, restart at the target with a new
 * seed when the last ring sprite is through; afterwards they stop at the end. The part is over (stage 0x10000) when the
 * sparks and all 0x540 burst elements have stopped.
 */
struct FxStreak1Work;
struct FxStreak1Scratch;
struct FxPulses4Work;
struct FxSparks128Work_fxsparks128drawr1;
struct FxSparks128Scratch_fxsparks128drawr1;
static void fx_streak1_place(void* unused, struct FxStreak1Work* w, struct FxStreak1Scratch* s);
static void fx_pulses4_step(void* unused, struct FxPulses4Work* w, void* scratch);
static void fx_sparks128_draw_r1(FxWaveHost230* host, struct FxSparks128Work_fxsparks128drawr1* w,
                                 struct FxSparks128Scratch_fxsparks128drawr1* s);
static void fx_surge_sparks_place(FxWaveCtl* ctl, FxSurgeWork* w, FxSurgeScratch* s);
static void fx_surge_streak_draw(FxWaveHost230* host, FxSurgeWork* w, FxSurgeScratch* s);
static void fx_surge_bursts_place(FxWaveCtl* ctl, FxSurgeWork* w, FxSurgeScratch* s);
static void fx_surge_bursts_draw(FxWaveHost230* host, FxSurgeWork* w, FxSurgeScratch* s);
static void fx_surge_pulses_draw(FxWaveHost230* host, FxSurgeWork* w, FxSurgeScratch* s);

static void fx_surge_step(FxWaveCtl* ctl, s32 unused, FxSurgeWork* w)
{
    FxSurgeScratch sc;
    s32 i;
    u32 j;
    s32 fin;
    s32 done;
    s32 k;

    fin = 0;
    done = 0;
    w->src = ctl->src;
    w->dst = ctl->dst;
    if (w->stage < 0xFFFE) {
        fx_streak1_place(ctl, (struct FxStreak1Work*)w, (struct FxStreak1Scratch*)&sc);
    }
    fx_surge_sparks_place(ctl, w, &sc);
    fx_pulses4_step(ctl, (struct FxPulses4Work*)w, &sc);
    fx_surge_bursts_place(ctl, w, &sc);
    if (w->stage < 0xFFFE) {
        fx_surge_streak_draw((FxWaveHost230*)ctl, w, &sc);
    }
    fx_sparks128_draw_r1((FxWaveHost230*)ctl, (struct FxSparks128Work_fxsparks128drawr1*)w, (struct FxSparks128Scratch_fxsparks128drawr1*)&sc);
    fx_surge_pulses_draw((FxWaveHost230*)ctl, w, &sc);
    fx_surge_bursts_draw((FxWaveHost230*)ctl, w, &sc);
    if (w->stage < 0x10000) {
        HSD_LightPointDesc desc = { 0.99f, 3.5f, 2 };
        GXColor col;

        if (w->frame % 2 != 0) {
            w->light_pos = w->dst;
        } else {
            w->light_pos = w->src;
        }
        if (w->light_state == 1) {
            if (w->light_lv <= 0x4000) {
                w->light_lv += 0x4000;
                if (w->light_lv >= 0x4000) {
                    w->light_lv = 0x4000;
                }
            }
        } else if (w->light_state == 2) {
            if (w->light_lv >= 0) {
                w->light_lv -= 0x4000;
                if (w->light_lv <= 0) {
                    w->light_lv = 0;
                    w->light_state = 0;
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
    for (i = 0; i < 128; i++) {
        if (0xFFFF <= w->stage && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else if (w->kind[i] == 0) {
            w->prog[i] += w->rate_f * w->frame + w->rate;
        } else {
            w->prog[i] += w->rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->stage < 0xFFFE) {
                w->prog[i] -= 0x4000;
                w->start[i] = w->src;
            } else if (w->stage < 0xFFFF) {
                w->prog[i] -= 0x4000;
                w->start[i] = w->src;
                w->kind[i] = 1;
            } else {
                fin++;
                w->prog[i] = 0x4000;
            }
        }
    }
    if (fin == 0x80) {
        done = 1;
    }
    i = 0;
    if (w->pflag != 0) {
        ctl->running = 1;
        for (k = 0; k < 12; k++) {
            for (j = 0; j < 16; j++) {
                w->rprog[k][j] += w->rrate;
            }
            for (j = 0; j < 96; j++) {
                w->gprog[k][j] += w->grate;
            }
            if (w->stage < 0xFFFE) {
                w->light_state = 1;
                if (w->rprog[k][15] >= 0x4000) {
                    for (j = 0; j < 16; j++) {
                        w->rprog[k][j] = (s32)(j * -0x1000) / 16;
                    }
                    for (j = 0; j < 96; j++) {
                        w->gprog[k][j] = (s32)(j * -0x1000) / 96;
                    }
                    w->ctr[k] = w->dst;
                    w->seed[k] += 0x7576;
                }
            } else {
                w->light_state = 2;
                for (j = 0; j < 16; j++) {
                    if (w->rprog[k][j] >= 0x4000) {
                        w->rprog[k][j] = 0x4000;
                        i++;
                    }
                }
                for (j = 0; j < 96; j++) {
                    if (w->gprog[k][j] >= 0x4000) {
                        w->gprog[k][j] = 0x4000;
                        i++;
                    }
                }
            }
        }
        if (i == 0x540) {
            done++;
            ctl->running = 0;
        }
    }
    w->frame++;
    if (done == 2) {
        w->stage = 0x10000;
    }
}

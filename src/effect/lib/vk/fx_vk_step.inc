/*
 * One frame of z094 (the volley step aimed at several targets, with the Kuriboh-style impact). Shot i is aimed at target
 * i % the target count; its distance goes to the scratch and its matrix is built as the controller builds its own. Then
 * the shots, their trails, the spark pairs and the motes are placed, the discs and trails drawn, and once the shots have
 * hit (stage 5) the pairs and motes are drawn once per target with a matrix at that target (w->cur selects it). The
 * point light at the last shot's target rises while the impact runs and fades when it ends. Progress rules as in the
 * volley step; the pairs and motes restart in place (their lap counters count the restarts) until the stage reaches
 * 0xFFFF and are counted afterwards; when both groups are over the stage becomes 0x10000.
 */
static inline void fx_vk_aim(FxWaveCtl* ctl, Vec* pa, Vec* pb)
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

struct FxVolleyWork_fxvolleyplacer1;
struct FxVolleyWork_fxvolleytrailplacer1;
struct FxVolleyWork_fxvolleydiscdrawr1;
struct FxVolleyWork_fxvolleytraildrawr1;
static void fx_volley_place_r1(FxWaveCtl* ctl, struct FxVolleyWork_fxvolleyplacer1* w, FxVolleyScratch* sc);
static void fx_volley_trail_place_r1(FxWaveCtl* ctl, struct FxVolleyWork_fxvolleytrailplacer1* w, FxVolleyScratch* sc);
static void fx_volley_disc_draw_r1(FxWaveCtl* ctl, struct FxVolleyWork_fxvolleydiscdrawr1* w, FxVolleyScratch* sc);
static void fx_volley_trail_draw_r1(FxWaveCtl* ctl, struct FxVolleyWork_fxvolleytraildrawr1* w, FxVolleyScratch* sc);
static void fx_vk_pairs_place(FxSlfCtl* ctl, FxVkWork* w, FxVkScratch* sc);
static void fx_vk_motes_place(FxSlfCtl* unused, FxVkWork* w, FxVkScratch* s);
static void fx_vk_pairs_draw(FxSlfCtl* ctl, FxVkWork* w, FxVkScratch* s);
static void fx_vk_orbs_draw(FxSlfCtl* ctl, FxVkWork* w, FxVkScratch* s);

static void fx_vk_step(FxSlfCtl* sctl, s32 cmd, FxVkWork* w)
{
    FxVkScratch sc;
    FxWaveCtl* ctl = (FxWaveCtl*)sctl;
    s32 i;
    s32 j;
    s32 fin;
    s32 done;
    s32 n;

    fn_800A1998();
    done = 0;
    fin = 0;
    for (i = 0; i < w->count; i++) {
        w->dst = w->bpos[FX_MOD(i, sctl->nb)];
        PSVECSubtract(&w->dst, &w->pos[i], &w->dir);
        sc.len[i] = PSVECMag(&w->dir);
        fx_vk_aim(ctl, &w->pos[i], &w->dst);
        ctl->pos = w->pos[i];
        ctl->scale.x = 1.0f;
        ctl->scale.y = 1.0f;
        ctl->scale.z = 1.0f;
        fx_beam_mtx(ctl);
        PSMTXCopy(ctl->full, w->smtx[i]);
    }
    fx_volley_place_r1(ctl, (void*)w, (void*)&sc);
    fx_volley_trail_place_r1(ctl, (void*)w, (void*)&sc);
    fx_vk_pairs_place(sctl, w, &sc);
    fx_vk_motes_place(sctl, w, &sc);
    fx_volley_disc_draw_r1(ctl, (void*)w, (void*)&sc);
    fx_volley_trail_draw_r1(ctl, (void*)w, (void*)&sc);
    if (w->stage >= 5) {
        for (i = 0; i < sctl->nb; i++) {
            w->cur = i;
            ctl->rx = 0;
            ctl->ry = 0;
            ctl->rz = 0;
            ctl->pos = w->bpos[i];
            ctl->scale.x = 1.0f;
            ctl->scale.y = 1.0f;
            ctl->scale.z = 1.0f;
            fx_beam_mtx(ctl);
            PSMTXCopy(ctl->full, w->mtx[i]);
            fx_vk_pairs_draw(sctl, w, &sc);
            fx_vk_orbs_draw(sctl, w, &sc);
        }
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
                w->org[i][j] = sc.pos[i];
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
            if (0xFFFF <= w->stage && w->prog2[i] < 0) {
                w->prog2[i] = 0x4000;
            } else {
                w->prog2[i] = w->rate2 + (w->step2 * w->frame + w->prog2[i]);
            }
            if (w->prog2[i] >= 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog2[i] -= 0x4000;
                    w->lap2[i]++;
                } else {
                    done++;
                    w->prog2[i] = 0x4000;
                }
            }
        }
        if (done == 0x80) {
            fin = 1;
        }
        n = 0;
        for (i = 0; i < 64; i++) {
            if (0xFFFF <= w->stage && w->prog3[i] < 0) {
                w->prog3[i] = 0x4000;
            } else {
                w->prog3[i] = w->rate3 + (w->step3 * w->frame + w->prog3[i]);
            }
            if (w->prog3[i] > 0x4000) {
                if (w->stage < 0xFFFF) {
                    w->prog3[i] -= 0x4000;
                    w->lap3[i]++;
                } else {
                    n++;
                    w->prog3[i] = 0x4000;
                }
            }
        }
        if (n == 0x40) {
            fin++;
        }
    }
    w->frame++;
    if (fin == 2) {
        w->stage = 0x10000;
        ctl->running = 0;
    }
}

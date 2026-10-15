/*
 * One frame of the single-stream double path effect (b141): the end point follows the controller's second point,
 * then ring A (256 motes), the 128 motes of ring B (b009's fx_motes128d_place family), the 256 sparks of ring C and
 * their draws are placed and drawn, and every progress counter advances by its rate. A counter that passes the end
 * (0x4000) restarts at the start point while the effect runs (stage below 0xFFFF) and otherwise stops there and
 * counts as done. Ring A finishing starts the effect's end; the other two rings only count once the stage is 1. With
 * all three done the effect is over (stage 0x10000, `running` 0); frame 0xC8 starts the stop (stage 0xFFFF).
 */
struct FxMotes128dWork_fxmotes128dplacer2;
struct FxMotes128dScratch_fxmotes128dplacer2;
struct FxOrbs256Work_fxorbs256drawn3;
struct FxOrbs256Scratch_fxorbs256drawn3;
struct FxOrbWorkA_fxorbsdrawar4;
struct FxOrbScratchA_fxorbsdrawar4;
static void fx_dp1_place_a(FxOrb64Ctl* host, FxDP1Work* w, FxDPathScratch* s);
static void fx_dp1_draw_a(FxOrb64Ctl* ctl, FxDP1Work* w, FxDPathScratch* sc);
static void fx_dp1_swarm_place(void* unused, FxDP1Work* w, FxDPathScratch* s);
static void fx_motes128d_place_r2(void* unused, struct FxMotes128dWork_fxmotes128dplacer2* w, struct FxMotes128dScratch_fxmotes128dplacer2* s);
static void fx_orbs256_draw_n3(struct FxOrbView* view3d, struct FxOrbs256Work_fxorbs256drawn3* w, struct FxOrbs256Scratch_fxorbs256drawn3* sc);
static void fx_orbs_draw_a_r4(struct FxOrbView* view3d, struct FxOrbWorkA_fxorbsdrawar4* w, struct FxOrbScratchA_fxorbsdrawar4* sc);

static void fx_dp1_step(FxGridTop* top, s32 unused, FxDP1Work* w)
{
    FxDPathScratch sc;
    s32 phase;
    s32 done;
    s32 flag;
    s32 done_b;
    s32 done_c;
    s32 i;

    fn_800A1998();
    flag = phase = 0;
    w->end = top->center;
    fx_dp1_place_a((FxOrb64Ctl*)top, w, &sc);
    fx_motes128d_place_r2(top, (struct FxMotes128dWork_fxmotes128dplacer2*)w, (struct FxMotes128dScratch_fxmotes128dplacer2*)&sc);
    fx_dp1_swarm_place(top, w, &sc);
    fx_dp1_draw_a((FxOrb64Ctl*)top, w, &sc);
    fx_orbs256_draw_n3((struct FxOrbView*)top, (struct FxOrbs256Work_fxorbs256drawn3*)w, (struct FxOrbs256Scratch_fxorbs256drawn3*)&sc);
    fx_orbs_draw_a_r4((struct FxOrbView*)top, (struct FxOrbWorkA_fxorbsdrawar4*)w, (struct FxOrbScratchA_fxorbsdrawar4*)&sc);
    done = 0;
    for (i = 0; i < 256; i++) {
        if (0xFFFF <= w->stage && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] = w->prog[i] + w->rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->stage < 0xFFFF) {
                w->prog[i] -= 0x4000;
            } else {
                done++;
                w->prog[i] = 0x4000;
            }
            w->start[i] = top->src;
        }
    }
    if (done >= 256) {
        phase = 1;
        flag = 1;
    }
    done_b = 0;
    if (w->stage >= 1) {
        for (i = 0; i < 128; i++) {
            if (flag != 0 && w->prog_b[i] < 0) {
                w->prog_b[i] = 0x4000;
            } else {
                w->prog_b[i] = w->rate_b + (w->step_b * w->frame + w->prog_b[i]);
            }
            if (w->prog_b[i] >= 0x4000) {
                if (flag == 0) {
                    w->prog_b[i] -= 0x4000;
                    w->org_b[i] = w->end;
                    w->live_b[i]++;
                } else {
                    done_b++;
                    w->prog_b[i] = 0x4000;
                }
            }
        }
        if (done_b == 0x80) {
            phase++;
        }
        done_c = 0;
        for (i = 0; i < 256; i++) {
            if (flag != 0 && w->prog_c[i] < 0) {
                w->prog_c[i] = 0x4000;
            } else {
                w->prog_c[i] = w->rate_c + (w->step_c * w->frame + w->prog_c[i]);
            }
            if (w->prog_c[i] > 0x4000) {
                if (flag == 0) {
                    w->prog_c[i] -= 0x4000;
                    w->org_c[i] = w->end;
                    w->live_c[i]++;
                } else {
                    done_c++;
                    w->prog_c[i] = 0x4000;
                }
            }
        }
        if (done_c == 0x100) {
            phase++;
        }
    }
    w->frame++;
    if (w->stage >= 1 && flag == 0) {
        top->running = 1;
    }
    if (w->frame >= 0xC8) {
        w->stage = 0xFFFF;
    }
    if (phase == 3) {
        w->stage = 0x10000;
        top->running = 0;
    }
}

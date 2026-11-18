/*
 * One frame of b141's second state (FxDP1bWork): copies the controller's start point, places the first cloud
 * (fx_dp1b_place) and the 256 sparks (fx_swarm256_place_r1), draws them (b009's fx_orbs256_draw / fx_orbs_draw_a
 * family) and advances the progress of both clouds by rate + step * frame. A mote that passes the end (0x4000) restarts
 * at the start point and counts a lap while the effect runs (stage below 0xFFFF) and otherwise stops there and counts
 * as done. With all motes of a cloud done the cloud is over, and with both over the effect is (stage 0x10000).
 */
struct FxSwarm256PlaceR1Work;
struct FxSwarm256PlaceR1Scratch;
struct FxOrbs256DrawR1Work;
struct FxOrbs256DrawR1Scratch;
struct FxOrbsDrawAR3Work;
struct FxOrbsDrawAR3Scratch;
static void fx_dp1b_place(void* unused, FxDP1bWork* w, FxDP1bScratch* s);
static void fx_swarm256_place_r1(void* unused, struct FxSwarm256PlaceR1Work* w, struct FxSwarm256PlaceR1Scratch* s);
static void fx_orbs256_draw_r1(struct FxOrbView* view3d, struct FxOrbs256DrawR1Work* w, struct FxOrbs256DrawR1Scratch* sc);
static void fx_orbs_draw_a_r3(struct FxOrbView* view3d, struct FxOrbsDrawAR3Work* w, struct FxOrbsDrawAR3Scratch* sc);

static void fx_dp1b_step(FxGridTop* top, s32 unused, FxDP1bWork* w)
{
    FxDP1bScratch sc;
    s32 done;
    s32 phase;
    s32 i;

    done = 0;
    phase = 0;
    w->src = top->src;
    fx_dp1b_place(top, w, &sc);
    fx_swarm256_place_r1(top, (struct FxSwarm256PlaceR1Work*)w, (struct FxSwarm256PlaceR1Scratch*)&sc);
    fx_orbs256_draw_r1((struct FxOrbView*)top, (struct FxOrbs256DrawR1Work*)w, (struct FxOrbs256DrawR1Scratch*)&sc);
    fx_orbs_draw_a_r3((struct FxOrbView*)top, (struct FxOrbsDrawAR3Work*)w, (struct FxOrbsDrawAR3Scratch*)&sc);
    for (i = 0; i < 128; i++) {
        if (FX_STAGE_END <= w->stage && w->prog[i] < 0) {
            w->prog[i] = 0x4000;
        } else {
            w->prog[i] += w->step * w->frame + w->rate;
        }
        if (w->prog[i] >= 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog[i] -= 0x4000;
                w->org[i] = w->src;
                w->laps[i]++;
            } else {
                done++;
                w->prog[i] = 0x4000;
            }
        }
    }
    if (done == 0x80) {
        phase = 1;
    }
    done = 0;
    for (i = 0; i < 128; i++) {
        if (FX_STAGE_END <= w->stage && w->prog_e[i] < 0) {
            w->prog_e[i] = 0x4000;
        } else {
            w->prog_e[i] += w->step_e * w->frame + w->rate_e;
        }
        if (w->prog_e[i] > 0x4000) {
            if (w->stage < FX_STAGE_END) {
                w->prog_e[i] -= 0x4000;
                w->org_e[i] = w->src;
                w->laps_e[i]++;
            } else {
                done++;
                w->prog_e[i] = 0x4000;
            }
        }
    }
    if (done == 0x80) {
        phase++;
    }
    w->frame++;
    if (phase == 2) {
        w->stage = FX_STAGE_DONE;
    }
}

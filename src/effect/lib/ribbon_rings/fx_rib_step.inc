/*
 * One frame of the b073 family's ribbon-ring effect (b073, b146): moves the end points to the host's (the source
 * only while the effect is open), aims the effect's transform along the line between them, places and draws the
 * rings (and, from stage 5, the mote group and the orb group) on a scratch area on the stack whose first word is
 * the length of the line, and advances the state: the 32 ring progresses wrap at 0x8000 (closing stops them there,
 * and counts those past 0x5000), and from stage 5 the 256 motes restart at the destination until the closing
 * stage lets them finish. With both groups finished the stage is 0x10000 and the effect is over.
 */
typedef struct FxRibStepScratch {
    /* 0x0000 */ f32 len;
    /* 0x0004 */ u8 rest[0x1984 - 0x4];
} FxRibStepScratch;

struct FxRibScratch;
struct FxMotes128dPlaceN1Work;
struct FxMotes128dPlaceN1Scratch;
struct FxOrbs256DrawN1Work;
struct FxOrbs256DrawN1Scratch;
static void fx_rib_place(void* unused, FxRibTop* w, struct FxRibScratch* s);
static void fx_rib_draw(FxWaveCtl* ctl, FxRibTop* w, struct FxRibScratch* s);
static void fx_motes128d_place_n1(void* unused, struct FxMotes128dPlaceN1Work* w,
                                  struct FxMotes128dPlaceN1Scratch* s);
static void fx_orbs256_draw_n1(FxOrbView* view3d, struct FxOrbs256DrawN1Work* w,
                               struct FxOrbs256DrawN1Scratch* sc);

static void fx_rib_step(FxWaveCtl* ctl, s32 unused, FxRibTop* w)
{
    FxRibStepScratch sc;
    Vec beam_dst;
    Vec beam_src;
    GfxOT* ot;
    s32 i;
    s32 done;
    s32 flag;
    s32 fin;
    s32 fin2;
    s32 cnt;

    ot = gfx_get_ot();
    done = 0;
    flag = 0;
    w->dst = ctl->dst;
    if (w->stage < FX_STAGE_END) {
        w->src = ctl->src;
    }
    PSVECSubtract(&w->dst, &w->src, &w->dir);
    sc.len = PSVECMag(&w->dir);
    beam_src = w->src;
    beam_dst = w->dst;
    fx_beam_aim(ctl, &beam_src, &beam_dst);
    ctl->pos = w->src;
    ctl->scale.x = 1.0f;
    ctl->scale.y = 1.0f;
    ctl->scale.z = 1.0f;
    fx_beam_mtx(ctl);
    fx_rib_place(ctl, w, (struct FxRibScratch*)&sc);
    if (w->stage >= 5) {
        fx_motes128d_place_n1(ctl, (struct FxMotes128dPlaceN1Work*)w,
                              (struct FxMotes128dPlaceN1Scratch*)&sc);
    }
    fx_rib_draw(ctl, w, (struct FxRibScratch*)&sc);
    if (w->stage >= 5) {
        fx_orbs256_draw_n1((FxOrbView*)ctl, (struct FxOrbs256DrawN1Work*)w,
                           (struct FxOrbs256DrawN1Scratch*)&sc);
    }
    gfx_queue_tex_capture(3, ot, 0);
    fin = 0;
    fin2 = 0;
    for (i = 0; i < 32; i++) {
        w->prog[i] += w->rate;
        if (0x8000 <= w->prog[i]) {
            if (w->stage < FX_STAGE_END) {
                w->prog[i] -= 0x8000;
            } else {
                fin++;
                w->prog[i] = 0x8000;
            }
        }
        if (FX_STAGE_END <= w->stage && w->prog[i] >= 0x5000) {
            fin2++;
        }
    }
    if (fin == 0x20) {
        done = 1;
    }
    cnt = 0;
    if (fin2 == 0x20) {
        flag = 1;
    }
    if (w->stage >= 5) {
        if (w->stage < FX_STAGE_END && flag == 0) {
            ctl->running = 1;
        }
        if (flag != 0) {
            w->phase = 2;
        } else if (w->phase == 0) {
            w->phase = 1;
        }
        for (i = 0; i < 256; i++) {
            if (flag != 0 && w->progd[i] < 0) {
                w->progd[i] = 0x4000;
            } else {
                w->progd[i] += w->step_d * w->tick + w->rate_d;
            }
            if (w->progd[i] >= 0x4000) {
                if (flag == 0) {
                    w->progd[i] -= 0x4000;
                    w->posd[i] = w->dst;
                    w->lapd[i] += 1;
                } else {
                    cnt++;
                    w->progd[i] = 0x4000;
                }
            }
        }
        if (cnt == 0x100) {
            done++;
        }
    }
    w->tick++;
    if (done == 2) {
        w->stage = FX_STAGE_DONE;
        ctl->running = 0;
    }
}

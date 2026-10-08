/* Retargeted from fx_pulses4_step (same code at other offsets and constants). */
/*
 * Advances the 4 travelling pulses of the b123 family: pulse i has a 16-bit progress that grows by `rate` per frame; a
 * pulse at or below 0 (or past its limit, lap + 0x4000) restarts: its start and end points are the work area's two
 * ends, the end moved by a wobble offset (radius k on two fixed angle steps per pulse). A pulse beyond 0x3000 sets the
 * flag. Past the limit the pulse wraps (or, once the effect time passes 0xFFFD, stays at the limit).
 */
typedef struct FxPulses4Work_fxpulses4stepr1 {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ s32 frame;
    /* 0x010 */ u8 pad10[0x80];
    /* 0x090 */ Vec dst;
    /* 0x09C */ u8 pad9C[0x30];
    /* 0x0CC */ Vec src;
    /* 0x0D8 */ u8 padD8[0x26D0];
    /* 0x27A8 */ s16 prog[4];
    /* 0x27B0 */ Vec start[4];
    /* 0x27E0 */ Vec end[4];
    /* 0x2810 */ s16 flag;
    /* 0x2812 */ u8 pad2812[0xA];
    /* 0x281C */ f32 k;
    /* 0x2820 */ s16 rate;
    /* 0x2822 */ s16 lap;
} FxPulses4Work_fxpulses4stepr1;

static void fx_pulses4_step_r1(void* unused, FxPulses4Work_fxpulses4stepr1* w)
{
    f32 zero = 0.0f;
    s32 c1 = 0;
    s32 c2 = 0x4000;
    s32 lim = w->lap + 0x4000;
    s32 i;
    Vec off;

    for (i = 0; i < 4; i++) {
        off.x = w->k * fn_800A99F4(c1);
        off.y = w->k * fn_800A99F4(c2);
        off.z = zero;
        if (w->prog[i] <= 0) {
            w->start[i] = w->src;
            w->end[i] = w->dst;
            PSVECAdd(&w->end[i], &off, &w->end[i]);
            w->prog[i] = w->prog[i] + w->rate;
        } else if (w->prog[i] < lim) {
            w->prog[i] = w->prog[i] + w->rate;
            if (w->prog[i] > 0x3000 && w->flag == 0) {
                w->flag = 1;
            }
        } else {
            if (w->frame < 0xFFFE) {
                w->prog[i] = w->prog[i] - lim;
            } else {
                w->prog[i] = lim;
            }
            w->start[i] = w->src;
            w->end[i] = w->dst;
            PSVECAdd(&w->end[i], &off, &w->end[i]);
        }
        c2 += 0x3862;
        c1 += 0x5357;
    }
}

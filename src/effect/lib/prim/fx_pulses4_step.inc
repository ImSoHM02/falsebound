/*
 * Advances the 4 travelling pulses of the b123 family: pulse i has a 16-bit progress that grows by `rate` per frame; a
 * pulse at or below 0 (or past its limit, lap + 0x4000) restarts: its start and end points are the work area's two
 * ends, the end moved by a wobble offset (radius k on two fixed angle steps per pulse). A pulse beyond 0x3000 sets the
 * flag. Past the limit the pulse wraps (or, once the effect time passes 0xFFFD, stays at the limit).
 */
typedef struct FxPulses4Work {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ s32 frame;
    /* 0x0010 */ u8 pad10[8];
    /* 0x0018 */ Vec src;
    /* 0x0024 */ Vec dst;
    /* 0x0030 */ u8 pad30[0x1FF0 - 0x30];
    /* 0x1FF0 */ s16 prog[4];
    /* 0x1FF8 */ Vec start[4];
    /* 0x2028 */ Vec end[4];
    /* 0x2058 */ s16 flag;
    /* 0x205A */ u8 pad205a[0x2064 - 0x205A];
    /* 0x2064 */ f32 k;
    /* 0x2068 */ s16 rate;
    /* 0x206A */ s16 lap;
} FxPulses4Work;

static void fx_pulses4_step(void* unused, FxPulses4Work* w, void* scratch)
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

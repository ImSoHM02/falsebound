/*
 * Places the 12 bursts of the surge effects round their centres (a burst whose first element waits takes the target
 * as its new centre): each burst is moved off its centre by rrad on two angles that depend on its seed; its 16 ring
 * sprites circle on a radius of rrad2 * sin(progress) with a glow size of sin(progress) * (rsize + rwob * sin(angle))
 * and two alphas (the second only in the second half of the flight); each of its 96 strips runs between two points that
 * fly out to grad * progress / 16384 on a running angle, the second point glag behind the first, with the size
 * sin(progress) * (gsize + gwob * sin(angle)) and an alpha that fades over the last quarter. The element angles run on
 * over all bursts.
 */
static void fx_surge_bursts_place(FxWaveCtl* ctl, FxSurgeWork* w, FxSurgeScratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 progress;
    s32 lag_prog;
    s32 tilt;
    s32 turn;
    s32 wob_angle;
    s32 burst_tilt;
    s32 burst_turn;
    f32 radius;
    f32 y;
    f32 flat;
    Vec offset;

    tilt = 0x4863;
    turn = 0x3356;
    wob_angle = 0x5423;
    burst_tilt = 0x4863;
    burst_turn = 0x1856;
    for (i = 0; i < 12; i++) {
        radius = w->rrad;
        y = radius * math_sin(burst_tilt + w->seed[i] + 0x4000);
        flat = radius * math_sin(burst_tilt + w->seed[i]);
        offset.x = flat * math_sin(burst_turn + w->seed[i]);
        offset.y = y;
        offset.z = flat * math_sin(burst_turn + w->seed[i] + 0x4000);
        for (j = 0; j < 16; j++) {
            progress = w->rprog[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
                if (j == 0) {
                    w->ctr[i] = w->dst;
                }
            }
            radius = w->rrad2 * math_sin(progress);
            y = radius * math_sin(tilt + 0x4000);
            flat = radius * math_sin(tilt);
            s->rsize[i][j] = math_sin(progress) * (w->rsize + w->rwob * math_sin(wob_angle));
            s->rpts[i][j].x = flat * math_sin(turn);
            s->rpts[i][j].y = y;
            s->rpts[i][j].z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&offset, &s->rpts[i][j], &s->rpts[i][j]);
            PSVECAdd(&w->ctr[i], &s->rpts[i][j], &s->rpts[i][j]);
            if (progress < 0x2000) {
                s->ralpha[i][j] = w->ramax;
            } else {
                s->ralpha[i][j] = (w->ramax * (0x4000 - progress)) / 8192;
            }
            if (progress < 0x2000) {
                s->ralpha2[i][j] = 0;
            } else if (progress < 0x3000) {
                s->ralpha2[i][j] = (w->ramax2 * (progress - 0x2000)) / 4096;
            } else {
                s->ralpha2[i][j] = (w->ramax2 * (0x4000 - progress)) / 4096;
            }
            wob_angle += 0x4853;
            tilt += 0x3258;
            turn += 0x5358;
        }
        burst_tilt += 0x2958;
        burst_turn += 0x4858;
    }
    tilt = 0x4863;
    burst_tilt = 0x4863;
    turn = 0x3356;
    wob_angle = 0x5423;
    burst_turn = 0x1856;
    for (i = 0; i < 12; i++) {
        radius = w->rrad;
        y = radius * math_sin(burst_tilt + w->seed[i] + 0x4000);
        flat = radius * math_sin(burst_tilt + w->seed[i]);
        offset.x = flat * math_sin(burst_turn + w->seed[i]);
        offset.y = y;
        offset.z = flat * math_sin(burst_turn + w->seed[i] + 0x4000);
        for (j = 0; j < 96; j++) {
            progress = w->gprog[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
                if (j == 0) {
                    w->ctr[i] = w->dst;
                }
            }
            s->gsize[i][j] = math_sin(progress) * (w->gsize + w->gwob * math_sin(wob_angle));
            lag_prog = progress;
            for (k = 0; k < 2; k++) {
                if (lag_prog > 0x4000) {
                    lag_prog = 0x4000;
                } else if (lag_prog <= 0) {
                    lag_prog = 0;
                }
                radius = (w->grad * (f32)lag_prog) / 16384.0f;
                y = radius * math_sin(tilt + 0x4000);
                flat = radius * math_sin(tilt);
                s->gpts[i][j][k].x = flat * math_sin(turn);
                s->gpts[i][j][k].y = y;
                s->gpts[i][j][k].z = flat * math_sin(turn + 0x4000);
                PSVECAdd(&offset, &s->gpts[i][j][k], &s->gpts[i][j][k]);
                PSVECAdd(&w->ctr[i], &s->gpts[i][j][k], &s->gpts[i][j][k]);
                lag_prog -= w->glag;
            }
            if (progress < 0x3000) {
                s->galpha[i][j] = w->gamax;
            } else {
                s->galpha[i][j] = (w->gamax * (0x4000 - progress)) / 8192;
            }
            wob_angle += 0x4853;
            tilt += 0x3258;
            turn += 0x5358;
        }
        burst_tilt += 0x2958;
        burst_turn += 0x4858;
    }
}

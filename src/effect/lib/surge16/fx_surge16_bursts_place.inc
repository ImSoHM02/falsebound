/*
 * z151's copy of fx_surge_bursts_place (fn_33_24AC) for its 16 bursts, with other start angles and angle steps.
 */
static void fx_surge16_bursts_place(FxWaveCtl* ctl, FxSurge16Work* w, FxSurge16Scratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 progress;
    s32 pt_prog;
    s32 elev_seed;
    s32 turn_seed;
    s32 size_seed;
    s32 cen_elev;
    s32 cen_turn;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;
    Vec off;

    elev_seed = 0x5863;
    turn_seed = 0x2356;
    size_seed = 0x5423;
    cen_elev = 0x5863;
    cen_turn = 0x2356;
    for (i = 0; i < 16; i++) {
        radius = w->rrad;
        pt_y = radius * math_sin(cen_elev + w->seed[i] + 0x4000);
        pt_xz = radius * math_sin(cen_elev + w->seed[i]);
        off.x = pt_xz * math_sin(cen_turn + w->seed[i]);
        off.y = pt_y;
        off.z = pt_xz * math_sin(cen_turn + w->seed[i] + 0x4000);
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
            pt_y = radius * math_sin(elev_seed + 0x4000);
            pt_xz = radius * math_sin(elev_seed);
            s->rsize[i][j] = math_sin(progress) * (w->rsize + w->rwob * math_sin(size_seed));
            s->rpts[i][j].x = pt_xz * math_sin(turn_seed);
            s->rpts[i][j].y = pt_y;
            s->rpts[i][j].z = pt_xz * math_sin(turn_seed + 0x4000);
            PSVECAdd(&off, &s->rpts[i][j], &s->rpts[i][j]);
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
            size_seed += 0x5853;
            elev_seed += 0x2358;
            turn_seed += 0x5358;
        }
        cen_elev += 0x2358;
        cen_turn += 0x5358;
    }
    elev_seed = 0x5863;
    cen_elev = 0x5863;
    turn_seed = 0x2356;
    size_seed = 0x5423;
    cen_turn = 0x2356;
    for (i = 0; i < 16; i++) {
        radius = w->rrad;
        pt_y = radius * math_sin(cen_elev + w->seed[i] + 0x4000);
        pt_xz = radius * math_sin(cen_elev + w->seed[i]);
        off.x = pt_xz * math_sin(cen_turn + w->seed[i]);
        off.y = pt_y;
        off.z = pt_xz * math_sin(cen_turn + w->seed[i] + 0x4000);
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
            s->gsize[i][j] = math_sin(progress) * (w->gsize + w->gwob * math_sin(size_seed));
            pt_prog = progress;
            for (k = 0; k < 2; k++) {
                if (pt_prog > 0x4000) {
                    pt_prog = 0x4000;
                } else if (pt_prog <= 0) {
                    pt_prog = 0;
                }
                radius = (w->grad * (f32)pt_prog) / 16384.0f;
                pt_y = radius * math_sin(elev_seed + 0x4000);
                pt_xz = radius * math_sin(elev_seed);
                s->gpts[i][j][k].x = pt_xz * math_sin(turn_seed);
                s->gpts[i][j][k].y = pt_y;
                s->gpts[i][j][k].z = pt_xz * math_sin(turn_seed + 0x4000);
                PSVECAdd(&off, &s->gpts[i][j][k], &s->gpts[i][j][k]);
                PSVECAdd(&w->ctr[i], &s->gpts[i][j][k], &s->gpts[i][j][k]);
                pt_prog -= w->glag;
            }
            if (progress < 0x3000) {
                s->galpha[i][j] = w->gamax;
            } else {
                s->galpha[i][j] = (w->gamax * (0x4000 - progress)) / 8192;
            }
            size_seed += 0x5853;
            elev_seed += 0x2358;
            turn_seed += 0x5358;
        }
        cen_elev += 0x2358;
        cen_turn += 0x5358;
    }
}

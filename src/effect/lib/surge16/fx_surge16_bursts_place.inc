/*
 * z151's copy of fx_surge_bursts_place (fn_33_24AC) for its 16 bursts, with other start angles and angle steps.
 */
static void fx_surge16_bursts_place(FxWaveCtl* ctl, FxSurge16Work* w, FxSurge16Scratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 qq;
    s32 a1;
    s32 a2;
    s32 a3;
    s32 c1;
    s32 c2;
    f32 r;
    f32 y;
    f32 h;
    Vec off;

    a1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    c1 = 0x5863;
    c2 = 0x2356;
    for (i = 0; i < 16; i++) {
        r = w->rrad;
        y = r * fn_800A99F4(c1 + w->seed[i] + 0x4000);
        h = r * fn_800A99F4(c1 + w->seed[i]);
        off.x = h * fn_800A99F4(c2 + w->seed[i]);
        off.y = y;
        off.z = h * fn_800A99F4(c2 + w->seed[i] + 0x4000);
        for (j = 0; j < 16; j++) {
            q = w->rprog[i][j];
            if (q > 0x4000) {
                q = 0x4000;
            } else if (q <= 0) {
                q = 0;
                if (j == 0) {
                    w->ctr[i] = w->dst;
                }
            }
            r = w->rrad2 * fn_800A99F4(q);
            y = r * fn_800A99F4(a1 + 0x4000);
            h = r * fn_800A99F4(a1);
            s->rsize[i][j] = fn_800A99F4(q) * (w->rsize + w->rwob * fn_800A99F4(a3));
            s->rpts[i][j].x = h * fn_800A99F4(a2);
            s->rpts[i][j].y = y;
            s->rpts[i][j].z = h * fn_800A99F4(a2 + 0x4000);
            PSVECAdd(&off, &s->rpts[i][j], &s->rpts[i][j]);
            PSVECAdd(&w->ctr[i], &s->rpts[i][j], &s->rpts[i][j]);
            if (q < 0x2000) {
                s->ralpha[i][j] = w->ramax;
            } else {
                s->ralpha[i][j] = (w->ramax * (0x4000 - q)) / 8192;
            }
            if (q < 0x2000) {
                s->ralpha2[i][j] = 0;
            } else if (q < 0x3000) {
                s->ralpha2[i][j] = (w->ramax2 * (q - 0x2000)) / 4096;
            } else {
                s->ralpha2[i][j] = (w->ramax2 * (0x4000 - q)) / 4096;
            }
            a3 += 0x5853;
            a1 += 0x2358;
            a2 += 0x5358;
        }
        c1 += 0x2358;
        c2 += 0x5358;
    }
    a1 = 0x5863;
    c1 = 0x5863;
    a2 = 0x2356;
    a3 = 0x5423;
    c2 = 0x2356;
    for (i = 0; i < 16; i++) {
        r = w->rrad;
        y = r * fn_800A99F4(c1 + w->seed[i] + 0x4000);
        h = r * fn_800A99F4(c1 + w->seed[i]);
        off.x = h * fn_800A99F4(c2 + w->seed[i]);
        off.y = y;
        off.z = h * fn_800A99F4(c2 + w->seed[i] + 0x4000);
        for (j = 0; j < 96; j++) {
            q = w->gprog[i][j];
            if (q > 0x4000) {
                q = 0x4000;
            } else if (q <= 0) {
                q = 0;
                if (j == 0) {
                    w->ctr[i] = w->dst;
                }
            }
            s->gsize[i][j] = fn_800A99F4(q) * (w->gsize + w->gwob * fn_800A99F4(a3));
            qq = q;
            for (k = 0; k < 2; k++) {
                if (qq > 0x4000) {
                    qq = 0x4000;
                } else if (qq <= 0) {
                    qq = 0;
                }
                r = (w->grad * (f32)qq) / 16384.0f;
                y = r * fn_800A99F4(a1 + 0x4000);
                h = r * fn_800A99F4(a1);
                s->gpts[i][j][k].x = h * fn_800A99F4(a2);
                s->gpts[i][j][k].y = y;
                s->gpts[i][j][k].z = h * fn_800A99F4(a2 + 0x4000);
                PSVECAdd(&off, &s->gpts[i][j][k], &s->gpts[i][j][k]);
                PSVECAdd(&w->ctr[i], &s->gpts[i][j][k], &s->gpts[i][j][k]);
                qq -= w->glag;
            }
            if (q < 0x3000) {
                s->galpha[i][j] = w->gamax;
            } else {
                s->galpha[i][j] = (w->gamax * (0x4000 - q)) / 8192;
            }
            a3 += 0x5853;
            a1 += 0x2358;
            a2 += 0x5358;
        }
        c1 += 0x2358;
        c2 += 0x5358;
    }
}

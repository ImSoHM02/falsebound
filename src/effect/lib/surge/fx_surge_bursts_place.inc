/*
 * Places the 12 bursts of the surge effects round their centres (a burst whose first element waits takes the target
 * as its new centre): each burst is moved off its centre by rrad on two angles that depend on its seed; its 16 ring
 * sprites circle on a radius of rrad2 * sin(q) with a glow size of sin(q) * (rsize + rwob * sin(angle)) and two alphas
 * (the second only in the second half of the flight); each of its 96 strips runs between two points that fly out to
 * grad * q / 16384 on a running angle, the second point glag behind the first, with the size sin(q) * (gsize + gwob *
 * sin(angle)) and an alpha that fades over the last quarter. The element angles run on over all bursts.
 */
static void fx_surge_bursts_place(FxWaveCtl* ctl, FxSurgeWork* w, FxSurgeScratch* s)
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
    f32 sz;
    Vec off;

    a1 = 0x4863;
    a2 = 0x3356;
    a3 = 0x5423;
    c1 = 0x4863;
    c2 = 0x1856;
    for (i = 0; i < 12; i++) {
        r = w->rrad;
        y = r * fn_800A99F4(c1 + (w->seed[i] + 0x4000));
        h = r * fn_800A99F4(c1 + w->seed[i]);
        off.x = h * fn_800A99F4(c2 + w->seed[i]);
        off.y = y;
        off.z = h * fn_800A99F4(c2 + (w->seed[i] + 0x4000));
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
            sz = w->rsize + w->rwob * fn_800A99F4(a3);
            s->rsize[i][j] = fn_800A99F4(q) * sz;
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
            a3 += 0x4853;
            a1 += 0x3258;
            a2 += 0x5358;
        }
        c1 += 0x2958;
        c2 += 0x4858;
    }
    a1 = 0x4863;
    c1 = 0x4863;
    a2 = 0x3356;
    a3 = 0x5423;
    c2 = 0x1856;
    for (i = 0; i < 12; i++) {
        r = w->rrad;
        y = r * fn_800A99F4(c1 + (w->seed[i] + 0x4000));
        h = r * fn_800A99F4(c1 + w->seed[i]);
        off.x = h * fn_800A99F4(c2 + w->seed[i]);
        off.y = y;
        off.z = h * fn_800A99F4(c2 + (w->seed[i] + 0x4000));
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
            sz = w->gsize + w->gwob * fn_800A99F4(a3);
            s->gsize[i][j] = fn_800A99F4(q) * sz;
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
            a3 += 0x4853;
            a1 += 0x3258;
            a2 += 0x5358;
        }
        c1 += 0x2958;
        c2 += 0x4858;
    }
}

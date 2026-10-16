/*
 * Places the strip pairs of part B of the b007 family: the forty strips of group i run from a point on an arc round the
 * centre (radius k19c + |k198 sin(a)| scaled by sin(progress), lifted by a bump of the progress) to the same arc
 * lag_c behind in progress. The alpha fades out over the last quarter.
 */
static void fx_b7_pairs_place(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 p;
    s32 n = 7;
    s32 c1 = 0x43845;
    s32 c2 = 0x1CF5E;
    s32 a;
    s32 b;
    f32 r;
    f32 f;
    f32 y;
    f32 h;

    for (i = 0; i < 5; i++) {
        q = w->prog_c[i];
        if (q < 0) {
            q = 0;
        }
        if (q > 0x4000) {
            q = 0x4000;
        }
        for (j = 0; j < 40; j++) {
            p = q;
            a = c1 + (n % 3) * 0x4356;
            b = c2 + (n % 5) * 0x7235;
            for (k = 0; k < 2; k++) {
                if (p < 0) {
                    p = 0;
                }
                if (p > 0x4000) {
                    p = 0x4000;
                }
                r = w->k19c + (f32)__fabs(w->k198 * fn_800A99F4(a));
                f = r * fn_800A99F4(p);
                y = 0.8f * (f * fn_800A99F4(a));
                f = f * fn_800A99F4(a + 0x4000);
                h = ((w->k1a8 * r) / (w->k19c + w->k198)) * fn_800A99F4(p * 2);
                s->pairs[i][j][k].x = f * fn_800A99F4(b);
                s->pairs[i][j][k].y = y + h;
                s->pairs[i][j][k].z = f * fn_800A99F4(b + 0x4000);
                PSVECAdd(&w->center, &s->pairs[i][j][k], &s->pairs[i][j][k]);
                p = (s32)((f32)p - w->lag_c);
            }
            c1 += 0x9A53;
            c2 += 0x4232;
            n++;
        }
        s->one[i] = 1.0f;
        if (q < 0x3000) {
            s->calpha[i] = w->amax_c;
        } else {
            s->calpha[i] = (w->amax_c * (0x4000 - q)) / 4096;
        }
    }
}

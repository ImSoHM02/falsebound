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
    s32 n = 7;
    s32 q;
    s32 p;
    s32 b;
    s32 a;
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
            a = n * 0x9A53 + (n % 3) * 0x4356;
            b = n * 0x4232 + (n % 5) * 0x7235;
            for (k = 0; k < 2; k++) {
                if (p < 0) {
                    p = 0;
                }
                if (p > 0x4000) {
                    p = 0x4000;
                }
                r = math_sin(a);
                r = w->k19c + (f32)__fabs(w->k198 * r);
                f = r * math_sin(p);
                y = 0.8f * (f * math_sin(a));
                f = f * math_sin(a + 0x4000);
                h = ((w->k1a8 * r) / (w->k19c + w->k198)) * math_sin(p * 2);
                s->pairs[i][j][k].x = f * math_sin(b);
                s->pairs[i][j][k].y = y + h;
                s->pairs[i][j][k].z = f * math_sin(b + 0x4000);
                PSVECAdd(&w->center, &s->pairs[i][j][k], &s->pairs[i][j][k]);
                p = (s32)((f32)p - w->lag_c);
            }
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

/*
 * Places the strip pairs of part B of the b007 family: the forty strips of group i run from a point on an arc round the
 * centre (radius arc_r + |arc_amp sin(turn)| scaled by sin(progress), lifted by a bump of the progress) to the same arc
 * lag_c behind in progress. The alpha fades out over the last quarter.
 */
static void fx_b7_pairs_place(FxWaveCtl* ctl, FxB7BWork* w, FxB7BScratch* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 n = 7;
    s32 progress;
    s32 point_prog;
    s32 tilt;
    s32 turn;
    f32 radius;
    f32 reach;
    f32 pt_y;
    f32 lift;

    for (i = 0; i < 5; i++) {
        progress = w->prog_c[i];
        if (progress < 0) {
            progress = 0;
        }
        if (progress > 0x4000) {
            progress = 0x4000;
        }
        for (j = 0; j < 40; j++) {
            point_prog = progress;
            turn = n * 0x9A53 + (n % 3) * 0x4356;
            tilt = n * 0x4232 + (n % 5) * 0x7235;
            for (k = 0; k < 2; k++) {
                if (point_prog < 0) {
                    point_prog = 0;
                }
                if (point_prog > 0x4000) {
                    point_prog = 0x4000;
                }
                radius = math_sin(turn);
                radius = w->arc_r + (f32)__fabs(w->arc_amp * radius);
                reach = radius * math_sin(point_prog);
                pt_y = 0.8f * (reach * math_sin(turn));
                reach = reach * math_sin(turn + 0x4000);
                lift = ((w->lift_c * radius) / (w->arc_r + w->arc_amp)) * math_sin(point_prog * 2);
                s->pairs[i][j][k].x = reach * math_sin(tilt);
                s->pairs[i][j][k].y = pt_y + lift;
                s->pairs[i][j][k].z = reach * math_sin(tilt + 0x4000);
                PSVECAdd(&w->center, &s->pairs[i][j][k], &s->pairs[i][j][k]);
                point_prog = (s32)((f32)point_prog - w->lag_c);
            }
            n++;
        }
        s->one[i] = 1.0f;
        if (progress < 0x3000) {
            s->calpha[i] = w->amax_c;
        } else {
            s->calpha[i] = (w->amax_c * (0x4000 - progress)) / 4096;
        }
    }
}

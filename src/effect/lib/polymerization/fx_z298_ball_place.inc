/*
 * Places z298's ball: 48 points on a sphere round the screen centre whose radius grows with bprog (1.05 x brad on even
 * frames), turning by bspin per frame. The strip widths shrink as bfade grows. A shell library body (like
 * fx_shells2_place) instantiated for one shell: the `[1]` arrays are indexed by the shell counter j and the angles
 * run on one point counter `point` from the two seeds. As in fx_helix64b_place, bprog is read into `progress` in the
 * shell body and the radius is computed inside the point loop.
 */
static void fx_z298_ball_place(FxWaveCtl* ctl, FxZ298Work* w, FxZ298Scratch* s)
{
    f32 radius;
    f32 y;
    f32 flat;
    f32 ray_r;
    s32 tilt;
    s32 frame_n;
    s32 spin_rate;
    s32 turn;
    s32 point;
    s32 progress;
    int j;
    int i;

    spin_rate = w->bspin;
    frame_n = w->frame;
    tilt = spin_rate / 4;
    turn = tilt * frame_n;
    turn += 0x407BC;
    tilt = spin_rate * frame_n + 0x2B8A3;
    point = 0;
    for (j = 0; j < 1; j++) {
        if (w->frame % 2 != 0) {
            radius = w->brad;
        } else {
            radius = 1.05f * w->brad;
        }
        progress = w->bprog;
        s->bcenter[j] = s->org;
        for (i = 0; i < 48; i++) {
            ray_r = (radius * (f32)progress) / 16384.0f;
            y = ray_r * math_sin(tilt + point * 0x6385);
            flat = ray_r * math_sin(tilt + point * 0x6385 + 0x4000);
            s->bpts[j][i].x = flat * math_sin(turn + point * 0x9364);
            s->bpts[j][i].y = y;
            s->bpts[j][i].z = flat * math_sin(turn + point * 0x9364 + 0x4000);
            PSVECAdd(&s->bcenter[j], &s->bpts[j][i], &s->bpts[j][i]);
            point++;
        }
        s->balpha[j] = w->balpha;
        s->bw1 = (w->bw1 * (f32)(0x4000 - w->bfade)) / 16384.0f;
        s->bw2 = (w->bw2 * (f32)(0x4000 - w->bfade)) / 16384.0f;
    }
}

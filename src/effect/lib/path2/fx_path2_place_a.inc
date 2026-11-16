/*
 * Places the 128 motes of ring A of a path stream of the second kind: the same as fx_motes128f_place_n1, but the
 * start sphere is an ellipsoid (radii a_lift high, a_flat wide) and the end shell is that ellipsoid grown by a_grow
 * plus a wobble.
 */
static void fx_path2_place_a(void* unused, FxPath2Work* w, FxPath2Scratch* s)
{
    f32 k_pts;
    f32 k_size;
    Vec path;
    Vec offset;
    f32 lift_r;
    f64 wob;
    f32 flat_r;
    f32 lift;
    f32 flat;
    s32 i;
    s32 progress;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;

    k_pts = 14336.0f;
    k_size = 16384.0f;
    for (i = 0; i < 128; i++) {
        progress = w->prog_a[i];
        if (progress <= 0) {
            progress = 0;
            w->live_a[i] = 0;
        } else if (progress > 0x4000) {
            progress = 0x4000;
        }
        if (w->live_a[i] == 0) {
            progress = 0;
            w->start[i] = w->path_start;
            w->end[i] = w->cur;
            wob = __fabs(w->a_wobble * math_sin(-wob_angle));
            lift_r = w->a_lift;
            flat_r = w->a_flat;
            lift = lift_r * math_sin(tilt + 0x4000);
            flat = flat_r * math_sin(tilt);
            offset.x = flat * math_sin(turn);
            offset.y = lift;
            offset.z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&offset, &w->start[i], &w->start[i]);
            lift = w->a_lift + (w->a_grow + (f32)wob);
            flat = w->a_flat + (w->a_grow + (f32)wob);
            lift = lift * math_sin(tilt + 0x4000);
            flat = flat * math_sin(tilt);
            offset.x = flat * math_sin(turn);
            offset.y = lift;
            offset.z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&offset, &w->end[i], &w->end[i]);
            w->live_a[i] = 1;
        }
        PSVECSubtract(&w->end[i], &w->start[i], &path);
        s->pts_a[i].x = (path.x * (f32)progress) / k_pts;
        s->pts_a[i].y = (path.y * (f32)progress) / k_pts;
        s->pts_a[i].z = (path.z * (f32)progress) / k_pts;
        PSVECAdd(&w->start[i], &s->pts_a[i], &s->pts_a[i]);
        wob = __fabs(w->a_size_wobble * math_sin(wob_angle));
        s->size_a[i] = w->a_size + (((f32)progress * (w->a_size_grow + (f32)wob)) / k_size);
        if (progress < 0x3000) {
            s->alpha_a[i] = w->col_a[3];
        } else {
            s->alpha_a[i] = (w->col_a[3] * (0x4000 - progress)) / 4096;
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}

/*
 * Places z009's set A: row i starts at the point i / 12 of the way along the attacker's line p0 -> p1. A flame that
 * (re)starts takes that point and a flight vector: 1.5 times its distance to the targets' centre, in the flame's
 * direction a_angle (turned half round when p0.z >= 0), at the height of the centre above it. Each frame it is at
 * start + vector * progress / 16384, drifting on a small sphere of radius a_wob0 + a_wob1 * progress / 16384. Size
 * a_size0 + a_size1 * progress / 16384. Alpha a_col[3] less a half of it over the rows, fading over the second half
 * of the progress.
 */
static void fx_fs9_a_place(void* unused, FxFs9Work* w, FxFs9Scratch* s)
{
    Vec line;
    Vec reach;
    Vec base;
    Vec offset;
    s32 j;
    s32 i;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 progress;
    s32 angle;
    f32 radius;
    f32 y;
    f32 flat;
    f32 reach_len;

    PSVECSubtract(&w->p1, &w->p0, &line);
    PSVECMag(&line);
    for (i = 0; i < 12; i++) {
        base.x = (line.x * (f32)i) / 12.0f;
        base.y = (line.y * (f32)i) / 12.0f;
        base.z = (line.z * (f32)i) / 12.0f;
        PSVECAdd(&w->p0, &base, &base);
        for (j = 0; j < 20; j++) {
            progress = w->a_prog[i][j];
            if (progress <= 0) {
                progress = 0;
                w->a_live[i][j] = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            if (w->a_live[i][j] == 0) {
                w->a_start[i][j] = base;
                PSVECSubtract(&w->centre, &w->a_start[i][j], &reach);
                reach_len = PSVECMag(&reach);
                reach_len *= 1.5f;
                angle = w->a_angle[i][j];
                if (0.0f <= w->p0.z) {
                    angle += 0x8000;
                }
                w->a_dir[i][j].x = reach_len * math_sin(angle + 0x4000);
                w->a_dir[i][j].y = reach.y;
                w->a_dir[i][j].z = reach_len * math_sin(angle);
                w->a_live[i][j] = 1;
            }
            reach = w->a_dir[i][j];
            offset.x = (reach.x * (f32)progress) / 16384.0f;
            offset.y = (reach.y * (f32)progress) / 16384.0f;
            offset.z = (reach.z * (f32)progress) / 16384.0f;
            PSVECAdd(&offset, &w->a_start[i][j], &s->a_pos[i][j]);
            radius = w->a_wob0 + (w->a_wob1 * (f32)progress) / 16384.0f;
            y = radius * math_sin(tilt + 0x4000);
            flat = radius * math_sin(tilt);
            offset.x = flat * math_sin(turn);
            offset.y = y;
            offset.z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&offset, &s->a_pos[i][j], &s->a_pos[i][j]);
            s->a_size[i][j] = w->a_size0 + (w->a_size1 * (f32)progress) / 16384.0f;
            if (progress < 0x2000) {
                s->a_alpha[i][j] = w->a_col[3] - ((w->a_col[3] / 2) * i) / 12;
            } else {
                s->a_alpha[i][j] = ((0x4000 - progress) * (w->a_col[3] - ((w->a_col[3] / 2) * i) / 12)) / 8192;
            }
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
}

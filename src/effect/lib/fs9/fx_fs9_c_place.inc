/*
 * Places z009's set C: row i starts at the point c_grow - i * 0x4000 / 16 (clamped to 0..0x4000) of the way along
 * the attacker's line p0 -> p1; a flame takes that point when it (re)starts, then drifts on a small sphere of
 * radius c_wob0 + c_wob1 * progress / 16384 (direction from two running seeds) and rises by 4 sin(progress); its
 * second layer is the same point raised by another 8 sin(progress). Sizes c_size0/c2_size0 + c_size1/c2_size1 *
 * progress / 16384; alphas c_col[3] / c2_col[3], fading over the second half of the progress.
 */
static void fx_fs9_c_place(void* unused, FxFs9Work* w, FxFs9Scratch* s)
{
    Vec line;
    Vec offset;
    Vec base;
    s32 j;
    s32 i;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 progress;
    s32 grow;
    f32 radius;
    f32 y;
    f32 flat;

    PSVECSubtract(&w->p1, &w->p0, &line);
    for (i = 0; i < 16; i++) {
        grow = w->c_grow - (i * 0x4000) / 16;
        if (grow < 0) {
            grow = 0;
        } else if (grow > 0x4000) {
            grow = 0x4000;
        }
        offset.x = (line.x * (f32)grow) / 16384.0f;
        offset.y = (line.y * (f32)grow) / 16384.0f;
        offset.z = (line.z * (f32)grow) / 16384.0f;
        PSVECAdd(&offset, &w->p0, &base);
        for (j = 0; j < 10; j++) {
            progress = w->c_prog[i][j];
            if (progress <= 0) {
                progress = 0;
                w->c_live[i][j] = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            if (w->c_live[i][j] == 0) {
                w->c_start[i][j] = base;
                w->c_live[i][j] = 1;
            }
            radius = w->c_wob0 + (w->c_wob1 * (f32)progress) / 16384.0f;
            y = radius * math_sin(tilt + 0x4000);
            flat = radius * math_sin(tilt);
            offset.x = flat * math_sin(turn);
            offset.y = y;
            offset.z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&offset, &w->c_start[i][j], &s->c_pos[i][j]);
            s->c_pos[i][j].y = s->c_pos[i][j].y + 4.0f * math_sin(progress);
            s->c_size[i][j] = w->c_size0 + (w->c_size1 * (f32)progress) / 16384.0f;
            if (progress < 0x2000) {
                s->c_alpha[i][j] = w->c_col[3];
            } else {
                s->c_alpha[i][j] = (w->c_col[3] * (0x4000 - progress)) / 8192;
            }
            tilt += 0x2358;
            turn += 0x5358;
            s->c2_pos[i][j] = s->c_pos[i][j];
            s->c2_pos[i][j].y = s->c2_pos[i][j].y + 8.0f * math_sin(progress);
            s->c2_size[i][j] = w->c2_size0 + (w->c2_size1 * (f32)progress) / 16384.0f;
            if (progress < 0x2000) {
                s->c2_alpha[i][j] = w->c2_col[3];
            } else {
                s->c2_alpha[i][j] = (w->c2_col[3] * (0x4000 - progress)) / 8192;
            }
        }
    }
}

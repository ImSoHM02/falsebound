/*
 * Places z009's target sparks D: as fx_fs9_b_place with d_rad, d_size0/d_size1 and d_col, the alpha fading over the
 * last quarter of the progress and no flashing.
 */
static void fx_fs9_d_place(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
{
    s32 j;
    s32 progress;
    s32 tilt = 0x5863;
    s32 turn = 0x2356;
    s32 wob_angle = 0x5423;
    s32 i;
    f32 radius;
    f32 y;
    f32 flat;

    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 80; j++) {
            progress = w->d_prog[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
            }
            radius = w->d_rad * math_sin(progress);
            y = radius * math_sin(tilt + 0x4000);
            flat = radius * math_sin(tilt);
            s->d_size[i][j] = math_sin(progress) * (w->d_size0 + w->d_size1 * math_sin(wob_angle));
            s->d_pos[i][j].x = flat * math_sin(turn);
            s->d_pos[i][j].y = y;
            s->d_pos[i][j].z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&w->tgt[i], &s->d_pos[i][j], &s->d_pos[i][j]);
            if (progress < 0x3000) {
                s->d_alpha[i][j] = w->d_col[3];
            } else {
                s->d_alpha[i][j] = (w->d_col[3] * (0x4000 - progress)) / 12288;
            }
            wob_angle += 0x5853;
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
}

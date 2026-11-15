/*
 * Places z009's target sparks B: 80 per target; spark j sits on a sphere round the target's attachment point with
 * the radius b_rad * sin(progress) (direction from two running seeds), its size is sin(progress) * (b_size0 +
 * b_size1 * sin(seed)) (1.4 times that on odd frames while b_flash is set), its alpha b_col[3], fading over the
 * second half of the progress.
 */
static void fx_fs9_b_place(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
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
            progress = w->b_prog[i][j];
            if (progress > 0x4000) {
                progress = 0x4000;
            } else if (progress <= 0) {
                progress = 0;
            }
            radius = w->b_rad * math_sin(progress);
            y = radius * math_sin(tilt + 0x4000);
            flat = radius * math_sin(tilt);
            s->b_size[i][j] = math_sin(progress) * (w->b_size0 + w->b_size1 * math_sin(wob_angle));
            s->b_pos[i][j].x = flat * math_sin(turn);
            s->b_pos[i][j].y = y;
            s->b_pos[i][j].z = flat * math_sin(turn + 0x4000);
            PSVECAdd(&w->tgt[i], &s->b_pos[i][j], &s->b_pos[i][j]);
            if (progress < 0x2000) {
                s->b_alpha[i][j] = w->b_col[3];
            } else {
                s->b_alpha[i][j] = (w->b_col[3] * (0x4000 - progress)) / 8192;
            }
            if (w->b_flash && w->frame % 2 != 0) {
                s->b_size[i][j] *= 1.4f;
            }
            wob_angle += 0x5853;
            tilt += 0x2358;
            turn += 0x5358;
        }
    }
}

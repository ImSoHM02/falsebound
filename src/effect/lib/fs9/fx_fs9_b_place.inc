/*
 * Places z009's target sparks B: 80 per target; spark j sits on a sphere round the target's attachment point with
 * the radius b_rad * sin(progress) (direction from two running seeds), its size is sin(progress) * (b_size0 +
 * b_size1 * sin(seed)) (1.4 times that on odd frames while b_flash is set), its alpha b_col[3], fading over the
 * second half of the progress.
 */
static void fx_fs9_b_place(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
{
    s32 c1 = 0x5863;
    s32 c2 = 0x2356;
    s32 c3 = 0x5423;
    s32 i;
    s32 j;
    s32 q;
    f32 r;
    f32 y;
    f32 sz;

    for (i = 0; i < ctl->nb; i++) {
        for (j = 0; j < 80; j++) {
            q = w->b_prog[i][j];
            if (q > 0x4000) {
                q = 0x4000;
            } else if (q <= 0) {
                q = 0;
            }
            r = w->b_rad * fn_800A99F4(q);
            y = r * fn_800A99F4(c1 + 0x4000);
            r = r * fn_800A99F4(c1);
            sz = w->b_size0 + w->b_size1 * fn_800A99F4(c3);
            s->b_size[i][j] = fn_800A99F4(q) * sz;
            s->b_pos[i][j].x = r * fn_800A99F4(c2);
            s->b_pos[i][j].y = y;
            s->b_pos[i][j].z = r * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&w->tgt[i], &s->b_pos[i][j], &s->b_pos[i][j]);
            if (q < 0x2000) {
                s->b_alpha[i][j] = w->b_col[3];
            } else {
                s->b_alpha[i][j] = (w->b_col[3] * (0x4000 - q)) / 8192;
            }
            if (w->b_flash != 0.0f && w->frame % 2 != 0) {
                s->b_size[i][j] = s->b_size[i][j] * 1.4f;
            }
            c1 += 0x2358;
            c2 += 0x5358;
            c3 += 0x5853;
        }
    }
}

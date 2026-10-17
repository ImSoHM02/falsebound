/*
 * Places z009's target sparks D: as fx_fs9_b_place with d_rad, d_size0/d_size1 and d_col, the alpha fading over the
 * last quarter of the progress and no flashing.
 */
static void fx_fs9_d_place(FxOrb64Ctl* ctl, FxFs9Work* w, FxFs9Scratch* s)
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
            q = w->d_prog[i][j];
            if (q > 0x4000) {
                q = 0x4000;
            } else if (q <= 0) {
                q = 0;
            }
            r = w->d_rad * fn_800A99F4(q);
            y = r * fn_800A99F4(c1 + 0x4000);
            r = r * fn_800A99F4(c1);
            sz = w->d_size0 + w->d_size1 * fn_800A99F4(c3);
            s->d_size[i][j] = fn_800A99F4(q) * sz;
            s->d_pos[i][j].x = r * fn_800A99F4(c2);
            s->d_pos[i][j].y = y;
            s->d_pos[i][j].z = r * fn_800A99F4(c2 + 0x4000);
            PSVECAdd(&w->tgt[i], &s->d_pos[i][j], &s->d_pos[i][j]);
            if (q < 0x3000) {
                s->d_alpha[i][j] = w->d_col[3];
            } else {
                s->d_alpha[i][j] = (w->d_col[3] * (0x4000 - q)) / 12288;
            }
            c1 += 0x2358;
            c2 += 0x5358;
            c3 += 0x5853;
        }
    }
}

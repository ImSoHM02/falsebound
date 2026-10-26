/*
 * Places z009's set C: row i starts at the point c_grow - i * 0x4000 / 16 (clamped to 0..0x4000) of the way along
 * the attacker's line p0 -> p1; a flame takes that point when it (re)starts, then drifts on a small sphere of
 * radius c_wob0 + c_wob1 * progress / 16384 (direction from two running seeds) and rises by 4 sin(progress); its
 * second layer is the same point raised by another 8 sin(progress). Sizes c_size0/c2_size0 + c_size1/c2_size1 *
 * progress / 16384; alphas c_col[3] / c2_col[3], fading over the second half of the progress.
 */
static void fx_fs9_c_place(void* unused, FxFs9Work* w, FxFs9Scratch* s)
{
    Vec d;
    Vec off;
    Vec base;
    s32 j;
    s32 i;
    s32 c1 = 0x5863;
    s32 c2 = 0x2356;
    s32 q;
    s32 g;
    f32 r;
    f32 y;
    f32 h;

    PSVECSubtract(&w->p1, &w->p0, &d);
    for (i = 0; i < 16; i++) {
        g = w->c_grow - (i * 0x4000) / 16;
        if (g < 0) {
            g = 0;
        } else if (g > 0x4000) {
            g = 0x4000;
        }
        off.x = (d.x * (f32)g) / 16384.0f;
        off.y = (d.y * (f32)g) / 16384.0f;
        off.z = (d.z * (f32)g) / 16384.0f;
        PSVECAdd(&off, &w->p0, &base);
        for (j = 0; j < 10; j++) {
            q = w->c_prog[i][j];
            if (q <= 0) {
                q = 0;
                w->c_live[i][j] = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            if (w->c_live[i][j] == 0) {
                w->c_start[i][j] = base;
                w->c_live[i][j] = 1;
            }
            r = w->c_wob0 + (w->c_wob1 * (f32)q) / 16384.0f;
            y = r * math_sin(c1 + 0x4000);
            h = r * math_sin(c1);
            off.x = h * math_sin(c2);
            off.y = y;
            off.z = h * math_sin(c2 + 0x4000);
            PSVECAdd(&off, &w->c_start[i][j], &s->c_pos[i][j]);
            s->c_pos[i][j].y = s->c_pos[i][j].y + 4.0f * math_sin(q);
            s->c_size[i][j] = w->c_size0 + (w->c_size1 * (f32)q) / 16384.0f;
            if (q < 0x2000) {
                s->c_alpha[i][j] = w->c_col[3];
            } else {
                s->c_alpha[i][j] = (w->c_col[3] * (0x4000 - q)) / 8192;
            }
            c1 += 0x2358;
            c2 += 0x5358;
            s->c2_pos[i][j] = s->c_pos[i][j];
            s->c2_pos[i][j].y = s->c2_pos[i][j].y + 8.0f * math_sin(q);
            s->c2_size[i][j] = w->c2_size0 + (w->c2_size1 * (f32)q) / 16384.0f;
            if (q < 0x2000) {
                s->c2_alpha[i][j] = w->c2_col[3];
            } else {
                s->c2_alpha[i][j] = (w->c2_col[3] * (0x4000 - q)) / 8192;
            }
        }
    }
}

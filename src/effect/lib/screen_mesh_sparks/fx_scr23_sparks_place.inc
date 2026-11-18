/*
 * Places b023's 96 rising sparks (fn_73_3990): round a centre that moves from `ctr` along the line by fc / 16384 of
 * `dir`, each spark at radius rad_a * sin(0x4000 - progress) (they close in as they rise), glow size size_a0 +
 * sin(0x4000 - progress) * (size_a1 + wob_a * sin(seed)), alpha rising over the first 0x800 of the progress, sizes 1.4
 * times as big on odd ticks.
 */
static void fx_scr23_sparks_place(void* unused, FxScr23Top* w, FxScr23Scratch* s)
{
    Vec centre;
    s32 i;
    s32 progress;
    s32 fall;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;
    f32 radius;
    f32 pt_y;
    f32 pt_xz;
    f32 grow;

    centre.x = (w->dir.x * (f32)w->fc) / 16384.0f;
    centre.y = (w->dir.y * (f32)w->fc) / 16384.0f;
    centre.z = (w->dir.z * (f32)w->fc) / 16384.0f;
    PSVECAdd(&w->ctr, &centre, &centre);
    for (i = 0; i < 96; i++) {
        progress = w->pa[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress < 0) {
            progress = 0;
        }
        fall = 0x4000 - progress;
        radius = w->rad_a * math_sin(fall);
        pt_y = radius * math_sin(elev_seed + 0x4000);
        pt_xz = radius * math_sin(elev_seed);
        grow = w->wob_a * math_sin(size_seed);
        grow = w->size_a1 + grow;
        radius = math_sin(fall);
        radius = radius * grow;
        s->size_a[i] = w->size_a0 + radius;
        s->pts_a[i].x = pt_xz * math_sin(turn_seed);
        s->pts_a[i].y = pt_y;
        s->pts_a[i].z = pt_xz * math_sin(turn_seed + 0x4000);
        PSVECAdd(&centre, &s->pts_a[i], &s->pts_a[i]);
        if (progress < 0x800) {
            s->alpha_a[i] = (w->col_a[3] * progress) / 2048;
        } else {
            s->alpha_a[i] = w->col_a[3];
        }
        if (w->tick % 2 != 0) {
            s->size_a[i] *= 1.4f;
        }
        size_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}

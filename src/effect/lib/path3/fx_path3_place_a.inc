/* Copied from fx_motes128f_place: the same code with the host points at other offsets (src 0x78, dst 0x54); typed with
 * the path stream's work area (FxPath3Work, FxPath2Scratch). */
/*
 * Places the 128 motes of the b031 family's spray: mote i flies from a start point to an end point (both are
 * the host's two points plus a random-looking offset on a sphere, chosen when the mote is (re)started: its
 * `live` flag is 0) at the fraction progress / 0x4000. The glow size is a base plus the progress times a
 * wobbling rate, the alpha fades out over the last quarter of the progress. The angle seeds advance by fixed
 * steps per mote, like fx_motes128_place.
 */
static void fx_path3_place_a(void* unused, FxPath3Work* w, FxPath2Scratch* s)
{
    f32 k_pts;
    f32 k_size;
    Vec span;
    Vec off;
    f32 radius;
    f64 spread;
    f32 pt_y;
    f32 pt_xz;
    f32 unused_r;
    s32 i;
    s32 p;
    s32 elev_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;

    k_pts = 14336.0f;
    k_size = 16384.0f;
    for (i = 0; i < 128; i++) {
        p = w->prog_a[i];
        if (p <= 0) {
            p = 0;
            w->live_a[i] = 0;
        } else if (p > 0x4000) {
            p = 0x4000;
        }
        if (w->live_a[i] == 0) {
            p = 0;
            w->start[i] = w->path_start;
            w->end[i] = w->cur;
            spread = __fabs(w->a_wobble * math_sin(-size_seed));
            radius = w->a_radius;
            pt_y = radius * math_sin(elev_seed + 0x4000);
            pt_xz = radius * math_sin(elev_seed);
            off.x = pt_xz * math_sin(turn_seed);
            off.y = pt_y;
            off.z = pt_xz * math_sin(turn_seed + 0x4000);
            PSVECAdd(&off, &w->start[i], &w->start[i]);
            radius = w->a_radius + (w->a_grow + (f32)spread);
            pt_y = radius * math_sin(elev_seed + 0x4000);
            pt_xz = radius * math_sin(elev_seed);
            off.x = pt_xz * math_sin(turn_seed);
            off.y = pt_y;
            off.z = pt_xz * math_sin(turn_seed + 0x4000);
            PSVECAdd(&off, &w->end[i], &w->end[i]);
            w->live_a[i] = 1;
        }
        PSVECSubtract(&w->end[i], &w->start[i], &span);
        s->pts_a[i].x = (span.x * (f32)p) / k_pts;
        s->pts_a[i].y = (span.y * (f32)p) / k_pts;
        s->pts_a[i].z = (span.z * (f32)p) / k_pts;
        PSVECAdd(&w->start[i], &s->pts_a[i], &s->pts_a[i]);
        spread = __fabs(w->a_size_wobble * math_sin(size_seed));
        s->size_a[i] = w->a_size + (((f32)p * (w->a_size_grow + (f32)spread)) / k_size);
        if (p < 0x3000) {
            s->alpha_a[i] = w->col_a[3];
        } else {
            s->alpha_a[i] = (w->col_a[3] * (0x4000 - p)) / 4096;
        }
        size_seed += 0x5853;
        elev_seed += 0x2358;
        turn_seed += 0x5358;
    }
}

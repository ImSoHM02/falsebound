/* Copied from fx_motes128f_place: the same code with the host points at other offsets (src 0x78, dst 0x54); typed with
 * the path stream's work area (FxPathWork, FxPathScratch). */
/*
 * Places the 128 motes of the b031 family's spray: mote i flies from a start point to an end point (both are
 * the host's two points plus a random-looking offset on a sphere, chosen when the mote is (re)started: its
 * `live` flag is 0) at the fraction progress / 0x4000. The glow size is a base plus the progress times a
 * wobbling rate, the alpha fades out over the last quarter of the progress. The angle seeds advance by fixed
 * steps per mote, like fx_motes128_place.
 */
static void fx_motes128f_place_n1(void* unused, FxPathWork* w, FxPathScratch* s)
{
    f32 k_pts;
    f32 k_size;
    Vec path;
    Vec offset;
    f32 radius;
    f64 wobble;
    f32 lift;
    f32 flat;
    s32 i;
    s32 progress;
    s32 tilt_seed = 0x5863;
    s32 turn_seed = 0x2356;
    s32 size_seed = 0x5423;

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
            w->start[i] = w->origin;
            w->end[i] = w->cur;
            wobble = __fabs(w->r2 * math_sin(-size_seed));
            radius = w->r0;
            lift = radius * math_sin(tilt_seed + 0x4000);
            flat = radius * math_sin(tilt_seed);
            offset.x = flat * math_sin(turn_seed);
            offset.y = lift;
            offset.z = flat * math_sin(turn_seed + 0x4000);
            PSVECAdd(&offset, &w->start[i], &w->start[i]);
            radius = w->r0 + (w->r1 + (f32)wobble);
            lift = radius * math_sin(tilt_seed + 0x4000);
            flat = radius * math_sin(tilt_seed);
            offset.x = flat * math_sin(turn_seed);
            offset.y = lift;
            offset.z = flat * math_sin(turn_seed + 0x4000);
            PSVECAdd(&offset, &w->end[i], &w->end[i]);
            w->live_a[i] = 1;
        }
        PSVECSubtract(&w->end[i], &w->start[i], &path);
        s->pts_a[i].x = (path.x * (f32)progress) / k_pts;
        s->pts_a[i].y = (path.y * (f32)progress) / k_pts;
        s->pts_a[i].z = (path.z * (f32)progress) / k_pts;
        PSVECAdd(&w->start[i], &s->pts_a[i], &s->pts_a[i]);
        wobble = __fabs(w->s2 * math_sin(size_seed));
        s->size_a[i] = w->s0 + (((f32)progress * (w->s1 + (f32)wobble)) / k_size);
        if (progress < 0x3000) {
            s->alpha_a[i] = w->col_a[3];
        } else {
            s->alpha_a[i] = (w->col_a[3] * (0x4000 - progress)) / 4096;
        }
        size_seed += 0x5853;
        tilt_seed += 0x2358;
        turn_seed += 0x5358;
    }
}

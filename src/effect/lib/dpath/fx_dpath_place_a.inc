/*
 * Places the 256 motes of ring A of the double path (z111): like fx_motes64_place, but the flight is from the
 * controller's start point to the first stream's end (restarted at both while the progress is 0 or less). The radius
 * profile follows `mode` (0: 1 - cos, 1: sin, otherwise linear for the size term) and the size term carries a wobble of
 * kU * sin(angle). The four angles are products of the mote index, as in fx_motes64_place.
 */
static void fx_dpath_place_a(FxOrb64Ctl* host, FxDPathWork* w, FxDPathScratch* s)
{
    s32 progress;
    s32 i;
    s32 size_seed;
    f32 grow;
    f32 rad;
    f32 grow_k;
    f32 wob_k;
    Vec span;
    Vec off;

    wob_k = w->kU;
    size_seed = 0x5423;
    for (i = 0; i < 256; i++) {
        progress = w->prog[i];
        if (w->mode == 0) {
            grow_k = w->kT + wob_k * math_sin(size_seed);
            grow = math_sin(progress + 0x4000);
            grow = (1.0f - grow) * grow_k;
            rad = math_sin(i * 0x3358) * (w->kR * (1.0f - math_sin(progress + 0x4000)));
        } else if (w->mode == 1) {
            grow_k = w->kT + wob_k * math_sin(size_seed);
            grow = math_sin(progress);
            grow = grow * grow_k;
            rad = math_sin(i * 0x3358) * (w->kR * math_sin(progress));
        } else {
            grow_k = w->kT + wob_k * math_sin(size_seed);
            grow = ((f32)progress * grow_k) / 16384.0f;
            rad = math_sin(i * 0x3358) * (w->kR * math_sin(progress));
        }
        off.x = rad * math_sin(i * 0x865);
        off.y = rad * math_sin(i * 0x865 + 0x4000);
        off.z = 0.0f;
        if (progress <= 0) {
            w->start[i] = host->src;
            w->end[i] = w->cur_a;
        }
        PSVECAdd(&w->end[i], &off, &off);
        PSVECSubtract(&off, &w->start[i], &span);
        s->pts[i].x = (span.x * (f32)progress) / 16384.0f;
        s->pts[i].y = (span.y * (f32)progress) / 16384.0f;
        s->pts[i].z = (span.z * (f32)progress) / 16384.0f;
        s->size[i] = w->kS + grow;
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        s->alpha[i] = w->col[3];
        size_seed += 0x5853;
    }
}

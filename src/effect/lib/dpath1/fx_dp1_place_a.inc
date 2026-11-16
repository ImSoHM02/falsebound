/*
 * Places the 256 motes of ring A of the single-stream double path (b141): like fx_motes64_place, but the flight is from
 * the controller's start point (restarted at it while the progress is 0 or less) to the stream's end `end`. The radius
 * profile follows `mode` (0: 1 - cos, 1: sin, otherwise linear for the size term) and the size term carries a wobble of
 * kU * sin(angle). The four angles are products of the mote index, as in fx_motes64_place.
 */
static void fx_dp1_place_a(FxOrb64Ctl* host, FxDP1Work* w, FxDPathScratch* s)
{
    s32 progress;
    s32 i;
    s32 wob_angle;
    f32 swell;
    f32 spread;
    f32 glow_span;
    f32 wob_k;
    Vec path;
    Vec target;

    wob_k = w->kU;
    wob_angle = 0x5423;
    for (i = 0; i < 256; i++) {
        progress = w->prog[i];
        if (w->mode == 0) {
            glow_span = w->kT + wob_k * math_sin(wob_angle);
            swell = math_sin(progress + 0x4000);
            swell = (1.0f - swell) * glow_span;
            spread = math_sin(i * 0x3358) * (w->kR * (1.0f - math_sin(progress + 0x4000)));
        } else if (w->mode == 1) {
            glow_span = w->kT + wob_k * math_sin(wob_angle);
            swell = math_sin(progress);
            swell *= glow_span;
            spread = math_sin(i * 0x3358) * (w->kR * math_sin(progress));
        } else {
            glow_span = w->kT + wob_k * math_sin(wob_angle);
            swell = ((f32)progress * glow_span) / 16384.0f;
            spread = math_sin(i * 0x3358) * (w->kR * math_sin(progress));
        }
        target.x = spread * math_sin(i * 0x865);
        target.y = spread * math_sin(i * 0x865 + 0x4000);
        target.z = 0.0f;
        if (progress <= 0) {
            w->start[i] = host->src;
        }
        PSVECAdd(&w->end, &target, &target);
        PSVECSubtract(&target, &w->start[i], &path);
        s->pts[i].x = (path.x * (f32)progress) / 16384.0f;
        s->pts[i].y = (path.y * (f32)progress) / 16384.0f;
        s->pts[i].z = (path.z * (f32)progress) / 16384.0f;
        s->size[i] = w->kS + swell;
        PSVECAdd(&w->start[i], &s->pts[i], &s->pts[i]);
        s->alpha[i] = w->col[3];
        wob_angle += 0x5853;
    }
}

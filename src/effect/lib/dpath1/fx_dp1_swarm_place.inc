/*
 * Places the 256 sparks of ring C of the single-stream double path (b141): like fx_swarm256_place, but the spark trails
 * off the stream's end (reset to it while the progress is 0 or less) and the size has a base term c1.
 */
static void fx_dp1_swarm_place(void* unused, FxDP1Work* w, FxDPathScratch* s)
{
    s32 i;
    s32 progress;
    s32 tilt;
    s32 turn;
    s32 wob_angle;
    f32 tmp;
    f32 y;
    f32 x;
    f32 swell;

    tilt = 0x5863;
    turn = 0x2356;
    wob_angle = 0x5423;
    for (i = 0; i < 256; i++) {
        progress = w->prog_c[i];
        if (progress > 0x4000) {
            progress = 0x4000;
        } else if (progress <= 0) {
            progress = 0;
            w->org_c[i] = w->end;
        }
        tmp = w->c0 * math_sin(progress);
        y = tmp * math_sin(tilt + 0x4000);
        x = tmp * math_sin(tilt);
        tmp = w->c2 + w->c3 * math_sin(wob_angle);
        swell = math_sin(progress);
        swell = swell * tmp;
        s->size2[i] = w->c1 + swell;
        s->pts2[i].x = x * math_sin(turn);
        s->pts2[i].y = y;
        s->pts2[i].z = x * math_sin(turn + 0x4000);
        PSVECAdd(&w->org_c[i], &s->pts2[i], &s->pts2[i]);
        if (progress < 0x2000) {
            s->alpha2[i] = w->col_c[3];
        } else {
            s->alpha2[i] = (w->col_c[3] * (0x4000 - progress)) / 8192;
        }
        wob_angle += 0x5853;
        tilt += 0x2358;
        turn += 0x5358;
    }
}

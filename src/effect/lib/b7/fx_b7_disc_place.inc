/*
 * Places the ten beams of part A of the b007 family: a beam that has not started (or has passed its end) restarts at
 * the source; its point lies on the line from its start to the controller's target by its progress. The two rims of
 * its disc (radii r1 and r2, four times as large on the first frame of the flight) are tabulated as 17 sines and
 * cosines; on odd frames the angles are turned by dspin and the radii scaled by dwob.
 */
static void fx_b7_disc_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    f32 wob = 1.0f;
    s32 e;
    s32 spin = 0;
    s32 m;
    s32 k;
    s32 progress;
    s32 angle;
    f32 radius;
    Vec step;
    Vec to_dst;

    if (w->frame % 2 != 0) {
        spin = w->dspin;
        wob = w->dwob;
    }
    for (e = 0; e < 10; e++) {
        progress = w->prog[e];
        if (progress < 0) {
            progress = 0;
        }
        if (progress <= 0) {
            w->org[e] = w->src;
        } else if (progress > 0x4000) {
            w->org[e] = w->src;
        }
        PSVECSubtract(&ctl->dst, &w->org[e], &to_dst);
        step.x = (to_dst.x * (f32)progress) / 16384.0f;
        step.y = (to_dst.y * (f32)progress) / 16384.0f;
        step.z = (to_dst.z * (f32)progress) / 16384.0f;
        PSVECAdd(&w->org[e], &step, &s->pos[e]);
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                radius = w->r1[e] * wob;
            } else {
                radius = w->r2[e] * wob;
            }
            if (w->sub[e] == 1) {
                radius *= 4.0f;
            }
            for (k = 0; k <= 16; k++) {
                angle = spin + (k * 0x10000) / 16;
                s->sn[e][m][k] = radius * math_sin(angle);
                s->cs[e][m][k] = radius * math_sin(angle + 0x4000);
            }
        }
    }
}

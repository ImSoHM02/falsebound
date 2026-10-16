/*
 * Places the ten beams of part A of the b007 family: a beam that has not started (or has passed its end) restarts at
 * the source; its point lies on the line from its start to the controller's target by its progress. The two rims of
 * its disc (radii r1 and r2, four times as large on the first frame of the flight) are tabulated as 17 sines and
 * cosines; on odd frames the angles are turned by dspin and the radii scaled by dwob.
 */
static void fx_b7_disc_place(FxWaveCtl* ctl, FxB7AWork* w, FxB7AScratch* s)
{
    s32 spin = 0;
    f32 wob = 1.0f;
    s32 e;
    s32 m;
    s32 k;
    s32 t;
    s32 u;
    f32 r;
    Vec d;
    Vec o;

    if (w->frame % 2 != 0) {
        spin = w->dspin;
        wob = w->dwob;
    }
    for (e = 0; e < 10; e++) {
        t = w->prog[e];
        if (t < 0) {
            t = 0;
        }
        if (t <= 0) {
            w->org[e] = w->src;
        } else if (t > 0x4000) {
            w->org[e] = w->src;
        }
        PSVECSubtract(&ctl->dst, &w->org[e], &d);
        o.x = (d.x * (f32)t) / 16384.0f;
        o.y = (d.y * (f32)t) / 16384.0f;
        o.z = (d.z * (f32)t) / 16384.0f;
        PSVECAdd(&w->org[e], &o, &s->pos[e]);
        for (m = 0; m < 2; m++) {
            if (m == 0) {
                r = w->r1[e] * wob;
            } else {
                r = w->r2[e] * wob;
            }
            if (w->sub[e] == 1) {
                r *= 4.0f;
            }
            for (k = 0; k <= 16; k++) {
                u = spin + (k * 0x10000) / 16;
                s->sn[e][m][k] = r * fn_800A99F4(u);
                s->cs[e][m][k] = r * fn_800A99F4(u + 0x4000);
            }
        }
    }
}

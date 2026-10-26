/*
 * Places the 256 motes of the b015 family's whirl: mote i has the progress prog[i] (a negative one restarts at
 * the host source), its lap count lap[i] seeds three angles that advance by fixed steps per mote, the point is a
 * wobbling spiral (radius k1230 * sin(time left), height from two sines), the glow size is k1234 + k1238 *
 * sin(time left) + 0.2 * k1238 * sin(angle), the alpha rises over the first half of the progress and a flag says
 * that the mote is alive.
 */
static void fx_motes256b_place(FxMotes256bHost* host, FxMotes256bWork* w, FxMotes256bScratch* s)
{
    f32 k38 = w->k1238;
    f32 k30 = w->k1230;
    s32 r;
    s32 lap;
    f32 a;
    f32 k34 = w->k1234;
    f32 m = 0.2f * k38;
    s32 i;
    s32 base = w->k122C * w->k1218;
    s32 t1;
    s32 q;
    s32 t2;
    s32 t3;
    f32 b;
    f32 c;
    f32 d;
    f32 e;

    for (i = 0; i < 256; i++) {
        lap = w->lap[i];
        t1 = i * 0x3850 + lap * 0x3586 + base;
        t2 = i * 0xA235 + lap * 0x1503;
        if (w->prog[i] < 0) {
            w->start[i] = host->src;
        }
        q = w->prog[i];
        t3 = (q * 0x6000) / 16384 + 0x2000;
        if (q >= 0 && q < 0x4000) {
            s->live[i] = 1;
        } else {
            s->live[i] = 0;
        }
        if (q <= 0) {
            q = 0;
        } else if (q >= 0x4000) {
            q = 0x4000;
        }
        if (q <= 0x2000) {
            w->alpha[i] = (w->amax * q) / 8192;
        } else {
            w->alpha[i] = w->amax;
        }
        r = 0x4000 - q;
        a = k30 * math_sin(r);
        b = a * math_sin(t2 + 0x4000);
        c = a * math_sin(t2);
        d = w->k123C * math_sin(r + 0x4000);
        e = w->k1240 * math_sin(t3);
        s->size[i] = k34 + k38 * math_sin(r) + m * math_sin(t1);
        s->pts[i].x = c * math_sin(t1);
        s->pts[i].y = b + e;
        s->pts[i].z = d + c * math_sin(t1 + 0x4000);
    }
}

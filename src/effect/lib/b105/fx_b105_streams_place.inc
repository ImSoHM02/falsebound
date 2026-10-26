/*
 * Places b105's 64 streams of 49 points. Each point lags the one before by `lag` of progress. During the flight
 * (progress below 0x4000) a point lies on the line from the stream's start to the target, pushed sideways by a wobble
 * whose radius grows and shrinks with the progress (8 + 3 sin of the stream's angle, plus a lift of 16 sin(2p));
 * after it the points coil round the target on a sphere whose radius grows to `coil` (1.5 x coil vertically) over
 * the next 0x8000, each stream turning at its own speed; the wobble fades out until 0x8000.
 */
static void fx_b105_streams_place(FxWaveCtl* ctl, B105Work* w, B105Scratch* s)
{
    Vec org;
    Vec dst;
    Vec d;
    Vec off;
    f32 amp;
    f32 amp2;
    f32 ka;
    f32 kb;
    f32 ra;
    f32 rb;
    f32 r;
    f32 y;
    f32 fa;
    f32 fb;
    f32 t;
    f32 ang;
    s32 a;
    s32 b;
    s32 c;
    s32 p;
    s32 p2;
    s32 q;
    s32 ia;
    int i;
    int k;
    Vec* pt;

    r = w->coil;
    amp = r;
    kb = 0.0f;
    amp2 = 1.5f * r;
    ka = kb;
    ang = kb;
    b = 0;
    a = 0;
    c = 0;
    for (i = 0; i < 64; i++) {
        p = w->prog[i];
        if (p < 0) {
            p = 0;
        }
        ang += 43107.0f;
        p2 = p * 2;
        if (p <= 0) {
            w->org[i] = ctl->src;
        }
        pt = s->pts[i];
        ia = (s32)ang;
        for (k = 0; k <= 0x30; k++) {
            org = w->org[i];
            dst = ctl->dst;
            PSVECSubtract(&dst, &org, &d);
            if (p < 0x4000) {
                r = 8.0f + 3.0f * math_sin(ia);
                r = math_sin(p) * r;
                y = 16.0f * math_sin(p2);
                off.x = r * math_sin(c);
                off.y = y + r * math_sin(c + 0x4000);
                off.z = 0.0f;
                pt->x = d.x * (f32)p / 16384.0f;
                pt->y = d.y * (f32)p / 16384.0f;
                pt->z = d.z * (f32)p / 16384.0f;
                PSVECAdd(&org, pt, pt);
                PSVECAdd(&off, pt, pt);
            } else {
                q = p - 0x4000;
                if (q < 0x8000) {
                    ra = amp * (f32)q / 32768.0f;
                    rb = amp2 * (f32)q / 32768.0f;
                } else {
                    ra = amp;
                    rb = amp2;
                }
                fa = (f32)a + (f32)q * ka;
                fb = (f32)b + (f32)q * kb;
                rb = rb * math_sin((s32)fa);
                t = ra * math_sin((s32)(16384.0f + fa));
                pt->x = t * math_sin((s32)fb);
                pt->y = rb;
                pt->z = t * math_sin((s32)(16384.0f + fb));
                PSVECAdd(&dst, pt, pt);
                if (p < 0x8000) {
                    r = 8.0f + 3.0f * math_sin(ia);
                    r = math_sin(p) * r;
                    off.x = r * math_sin(c);
                    off.y = r * math_sin(c + 0x4000);
                    off.z = 0.0f;
                    PSVECAdd(&off, pt, pt);
                }
            }
            p -= w->lag;
            if (p < 0) {
                p = 0;
            }
            p2 = p * 2;
            pt++;
        }
        a += 0x4654;
        b += 0xA876;
        ka = 0.5f + (1.5f + 1.5f * math_sin(a));
        kb = 1.0f + (3.0f + 3.0f * math_sin(b));
        c += 0x7635;
    }
}

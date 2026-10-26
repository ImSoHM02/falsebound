/*
 * Places the 32 wavy bolts of the spire effects (b025 family), eleven points each: bolt i has the progress prog32[i]
 * (clamped to 0..0x4000 and stepped back by step32 for each further point), three angle seeds (i times 0x5863, 0x2356, 0x5423) that its lap
 * count turns, and a swing of two sine pairs (1792 and 336, 1536 and 336 units) that odd bolts mirror; the point is
 * (swing x, 1.3 * length * progress / 16384, swing z) with a glow size of 4, and the bolt's alpha is full until
 * the progress reaches 0x3000, then fades.
 */
static void fx_spire_bolts_place(void* unused, FxSpire* w, FxSpireScratch* s)
{
    Vec cam;
    s32 v;
    s32 u;
    s32 i;
    s32 j;
    s32 lap;
    s32 m2;
    s32 m1;
    s32 m3;
    s32 base;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 t;
    s32 t2;
    s32 a1;
    s32 a2;
    s32 q;
    f32 f23;
    f32 f22;
    f32 f1;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        q = w->prog32[i];
        lap = w->lap32[i];
        m2 = i * 0x5863 + lap * 0x863;
        m1 = i * 0x2356 + lap * 0x956;
        m3 = i * 0x5423 + lap * 0x623;
        v = m2 % 0x10000;
        u = m2 + (m1 % 0x3000);
        for (j = 0; j <= 10; j++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            f23 = w->k568 * math_sin((s32)(1.5f * (f32)q));
            a1 = m3 + q * 6;
            a = (s32)(1792.0f * math_sin(a1));
            a2 = m3 + q * 32;
            b = (s32)(336.0f * math_sin(a2));
            c = (s32)(1536.0f * math_sin(a1 + 0x4000));
            d = (s32)(336.0f * math_sin(a2 + 0x4000));
            if (i % 2 != 0) {
                a = -a;
                b = -b;
                c = -c;
                d = -d;
            }
            if (v <= 0x1000) {
                base = u;
            } else if (v > 0x7000 && v < 0x9000) {
                base = u;
            } else {
                base = m2;
            }
            t = base + a + b;
            math_sin(t + 0x4000);
            f22 = f23 * math_sin(t);
            t2 = m1 + c + d;
            f23 = f22 * math_sin(t2);
            f1 = f22 * math_sin(t2 + 0x4000);
            s->bolt[i][j].x = f23;
            s->bolt[i][j].y = (1.3f * w->len45c * (f32)q) / 16384.0f;
            s->bolt[i][j].z = f1;
            s->boltsize[i][j] = 4.0f;
            q -= w->step32;
        }
        if (w->prog32[i] < 0x3000) {
            s->boltalpha[i] = w->amax32;
        } else {
            s->boltalpha[i] = (w->amax32 * (0x4000 - w->prog32[i])) / 4096;
        }
    }
}

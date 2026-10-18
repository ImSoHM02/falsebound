/*
 * Positions of the 32 streams I of a stream burst (11 points each): like fx_streams80_place for the beam's two end
 * frames. A stream's progress runs 0..0x8000: in the first half (frame 0) it grows out of the first end of the beam
 * with a radius that follows a half sine of the progress, in the second half (frame 1) it hangs on the second end
 * with the full radius; `seg_i` tells the draw which frame to use. The points are shell offsets (three sines of
 * the lap-seeded angles, negated on odd streams) with the height rising along the beam's length by 1.2 times
 * the progress; the glow size is 4 for every point and the stream alpha fades out over the last 0x1000.
 */
static void fx_streams32_place(void* unused, FxStreamsWork* w, FxStreamsScratch* s)
{
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 i;
    s32 j;
    s32 n;
    s32 q;
    s32 p0;
    s32 p1;
    s32 seg;
    s32 t22;
    s32 t23;
    s32 t24;
    s32 t27;
    s32 t28;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 ang;
    s32 a;
    f32 f;
    f32 g;
    f32 h;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        n = w->laps_i[i];
        p0 = w->prog_i[i];
        t24 = c3 + n * 0x863;
        t23 = c2 + n * 0x956;
        t22 = c1 + n * 0x623;
        p1 = p0;
        if (p0 < 0x4000) {
            seg = 0;
        } else {
            p1 = 0x4000;
            p0 -= 0x4000;
            seg = 1;
        }
        s->seg_i[i] = seg;
        q = p0;
        t28 = t24 % 0x10000;
        t27 = t24 + t23 % 0x3000;
        for (j = 0; j <= 10; j++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            if (p1 < 0x4000) {
                f = w->k_i * fn_800A99F4((s32)(1.8f * (f32)q));
            } else {
                f = w->k_i;
            }
            v1 = (s32)(2816.0f * fn_800A99F4(t22 + q * 8));
            v2 = (s32)(768.0f * fn_800A99F4(t22 + q * 0x17));
            fn_800A99F4(t23 + (q * 8 + 0x4000));
            v3 = (s32)(768.0f * fn_800A99F4(t23 + (q * 0x17 + 0x4000)));
            if (i % 2 != 0) {
                v1 = -v1;
                v2 = -v2;
                v3 = -v3;
            }
            if (t28 <= 0x1000) {
                ang = t27;
            } else if (t28 > 0x7000 && t28 < 0x9000) {
                ang = t27;
            } else {
                ang = t24;
            }
            a = ang + (v1 + v2);
            fn_800A99F4(a + 0x4000);
            g = f * fn_800A99F4(a);
            a = t23 + v1;
            h = g * fn_800A99F4(v2 + a);
            s->pts_i[i][j].x = h;
            s->pts_i[i][j].y = (1.2f * w->len[seg] * (f32)q) / 16384.0f;
            s->pts_i[i][j].z = g * fn_800A99F4(v3 + (a + 0x4000));
            s->size_i[i][j] = 4.0f;
            q -= w->lag_i;
        }
        if (p0 < 0x3000) {
            s->alpha_i[i] = w->col_i[3];
        } else {
            s->alpha_i[i] = w->col_i[3] * (0x4000 - p0) / 4096;
        }
        c3 += 0x5863;
        c2 += 0x2356;
        c1 += 0x5423;
    }
}

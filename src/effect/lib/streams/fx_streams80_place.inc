/*
 * Positions of the 80 streams S of a stream burst (7 points each): like fx_orbit64_place, with the ring's own
 * constants: the shell grows as the progress falls (k_s * (0x4000 - q) / 16384), the points are first set to the
 * beam direction scaled by the same factor and then replaced by the origin plus the shell offset, the glow size
 * (here: the lag) is 4 for every point, and the stream alpha fades in over the first 0x800, holds, and fades out
 * over the last 0x1000 of the progress.
 */
static void fx_streams80_place(void* unused, FxStreamsWork* w, FxStreamsScratch* s)
{
    f32 k = w->k_s;
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 i;
    s32 j;
    s32 n;
    s32 q;
    s32 p0;
    s32 t22;
    s32 t23;
    s32 t24;
    s32 t27;
    s32 t28;
    s32 b1;
    s32 b2;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 ang;
    s32 a;
    s32 r;
    f32 f;
    f32 g;
    Vec pt;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 80; i++) {
        n = w->laps_s[i];
        q = w->prog_s[i];
        t23 = c2 + n * 0x7956;
        t24 = c3 + n * 0x7863;
        t22 = c1 + n * 0x7623;
        p0 = q;
        if (p0 <= 0) {
            p0 = 0;
        } else if (p0 > 0x4000) {
            p0 = 0x4000;
        }
        t27 = t24 + t23 % 0x3000;
        t28 = t24 % 0x10000;
        for (j = 0; j <= 6; j++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            r = 0x4000 - q;
            f = (w->k_s * (f32)r) / 16384.0f;
            b1 = t22 + q * 6;
            b2 = t22 + (q << 5);
            v1 = (s32)(1792.0f * fn_800A99F4(b1));
            v2 = (s32)(336.0f * fn_800A99F4(b2));
            v3 = (s32)(1536.0f * fn_800A99F4(b1 + 0x4000));
            v4 = (s32)(336.0f * fn_800A99F4(b2 + 0x4000));
            if (i % 2 != 0) {
                v1 = -v1;
                v2 = -v2;
                v3 = -v3;
                v4 = -v4;
            }
            if (t28 <= 0x1000) {
                ang = t27;
            } else if (t28 > 0x7000 && t28 < 0x9000) {
                ang = t27;
            } else {
                ang = t24;
            }
            a = ang + (v1 + v2);
            g = f * fn_800A99F4(a + 0x4000);
            f = f * fn_800A99F4(a);
            a = t23 + (v3 + v4);
            pt.x = f * fn_800A99F4(a);
            pt.y = g;
            pt.z = f * fn_800A99F4(a + 0x4000);
            s->pts_s[i][j].x = (s->dir.x * (f32)r) / 16384.0f;
            s->pts_s[i][j].y = (s->dir.y * (f32)r) / 16384.0f;
            s->pts_s[i][j].z = (s->dir.z * (f32)r) / 16384.0f;
            s->lag_s[i][j] = 4.0f;
            PSVECAdd(&w->org_s, &pt, &s->pts_s[i][j]);
            q -= w->lag_s;
        }
        if (p0 < 0x800) {
            s->alpha_s[i] = w->col_s[3] * p0 / 2048;
        } else if (p0 < 0x3000) {
            s->alpha_s[i] = w->col_s[3];
        } else {
            s->alpha_s[i] = w->col_s[3] * (0x4000 - p0) / 4096;
        }
        c3 += 0x5863;
        c2 += 0x2356;
        c1 += 0x5423;
    }
}

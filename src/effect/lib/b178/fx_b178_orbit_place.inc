/*
 * The 40 orbiting streams of b178 (fx_orbit64_place with moving centres): each stream circles its own centre, which
 * lies on a circle round the target of radius 1000 + 5000 sin(c4) at the angle of the stream's lap; the shell grows to
 * `orad` over the progress. A stream turns its plane by t24 + t23 % 0x3000 except when t24 is a multiple of 0x8000.
 * The alpha fades over the last 0x1000.
 */
static void fx_b178_orbit_place(FxWaveCtl* ctl, B178Work* w, B178Scratch* s)
{
    f32 orad = w->orad;
    Vec cam;
    Vec c;
    Vec pt;
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 c4 = 0;
    s32 i;
    s32 k;
    s32 n;
    s32 q;
    s32 t22;
    s32 t23;
    s32 t24;
    s32 t27;
    s32 t28;
    s32 ca;
    s32 b1;
    s32 b2;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 ang;
    s32 a;
    f32 r;
    f32 f;
    f32 g;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 40; i++) {
        q = w->oprog[i];
        n = w->olaps[i];
        r = 1000.0f + 5000.0f * fn_800A99F4(c4);
        t23 = c2 + n * 0x7956;
        t24 = c3 + n * 0x7863;
        t22 = c1 + n * 0x7623;
        ca = t23 + n;
        c.x = w->dst.x + r * fn_800A99F4(ca);
        c.y = w->dst.y;
        c.z = w->dst.z + r * fn_800A99F4(ca + 0x4000);
        t28 = t24 % 0x8000;
        t27 = t24 + t23 % 0x3000;
        for (k = 0; k <= 6; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            b1 = t22 + q * 6;
            f = (orad * (f32)q) / 16384.0f;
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
            if (t28 != 0) {
                ang = t27;
            } else {
                ang = t24;
            }
            a = ang + (v1 + v2);
            g = f * fn_800A99F4(a);
            f = f * fn_800A99F4(a + 0x4000);
            a = t23 + (v3 + v4);
            pt.x = f * fn_800A99F4(a);
            pt.y = g;
            pt.z = f * fn_800A99F4(a + 0x4000);
            s->osize[i][k] = 4.0f;
            PSVECAdd(&c, &pt, &s->opts[i][k]);
            q -= w->olag;
        }
        if (w->oprog[i] < 0x3000) {
            s->oalpha[i] = w->ocol[3];
        } else {
            s->oalpha[i] = (w->ocol[3] * (0x4000 - w->oprog[i])) / 4096;
        }
        c4 += 0x3368;
        c3 += 0x5863;
        c2 += 0x2356;
        c1 += 0x5423;
    }
}

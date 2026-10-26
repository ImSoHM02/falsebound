/*
 * z110's strands (fx_strands40_place_slf with one beam per target): 32 strands of 11 points, stripe frequencies 8 and
 * 23 (amplitudes 2816 and 768), the height scaled by the length of the target's beam.
 */
static void fx_strands32_place_z110(FxOrb64Ctl* ctl, FxZ110StrandsWork* w, FxZ110StrandsScratch* s)
{
    s32 n;
    s32 t28;
    s32 t27;
    s32 a;
    s32 i;
    s32 k;
    s32 t24;
    s32 t23;
    s32 t22;
    s32 b1;
    s32 b2;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 ang;
    s32 q;
    s32 p0;
    s32 p;
    f32 f;
    f32 g;
    f32 z;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        q = w->prog_i[i];
        n = w->laps_i[i];
        p0 = w->prog_i[i];
        if (p0 < 0) {
            p0 = 0;
        } else if (p0 > 0x4000) {
            p0 = 0x4000;
        }
        t24 = i * 0x5863 + n * 0x863;
        t23 = i * 0x2356 + n * 0x956;
        t22 = i * 0x5423 + n * 0x623;
        t28 = t24 % 0x10000;
        t27 = t24 + t23 % 0x3000;
        for (k = 0; k <= 10; k++) {
            p = q;
            if (q <= 0) {
                p = 0;
            } else if (q > 0x4000) {
                p = 0x4000;
            }
            f = w->k74c * math_sin((s32)(1.8f * (f32)p));
            b1 = p * 8;
            v1 = (s32)(2816.0f * math_sin(t22 + b1));
            b2 = p * 0x17;
            v2 = (s32)(768.0f * math_sin(t22 + b2));
            math_sin(t23 + b1 + 0x4000);
            v3 = (s32)(768.0f * math_sin(t23 + b2 + 0x4000));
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
            a = ang + v1 + v2;
            math_sin(a + 0x4000);
            g = f * math_sin(a);
            a = t23 + v1;
            f = g * math_sin(v2 + a);
            z = g * math_sin(v3 + a + 0x4000);
            s->pts_i[i][k].x = f;
            s->pts_i[i][k].y = (1.2f * s->mag[FX_MOD(i, ctl->nb)] * (f32)p) / 16384.0f;
            s->pts_i[i][k].z = z;
            s->size_i[i][k] = 4.0f;
            q -= w->rate_i;
        }
        if (p0 < 0x3000) {
            s->alpha_i[i] = w->col_i[3];
        } else {
            s->alpha_i[i] = (w->col_i[3] * (0x4000 - p0)) / 4096;
        }
    }
}

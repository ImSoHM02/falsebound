/*
 * fx_strands40_place_slf for the 64 strands of effect z271 (11 points each): stripe frequencies 10 and
 * 20 (amplitudes 1792 and 1024), the height scaled by the length of the strand's beam (beam laps % 2, target
 * i % target count), and the alpha from the clamped progress.
 */
static void fx_strands64_place_slf271(FxOrb64Ctl* ctl, FxSlf271StrandsWork* w, FxSlf271StrandsScratch* s)
{
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 i;
    s32 k;
    s32 n;
    s32 q;
    s32 p0;
    s32 t23;
    s32 t24;
    s32 t14;
    s32 t27;
    s32 t28;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 ang;
    f32 f;
    f32 g;
    f32* mag;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 64; i++) {
        q = w->prog_i[i];
        n = w->laps_i[i];
        p0 = q;
        if (q < 0) {
            p0 = 0;
        } else if (q > 0x4000) {
            p0 = 0x4000;
        }
        t24 = c2 + n * 0x956;
        t14 = c3 + n * 0x863;
        t23 = c1 + n * 0x623;
        t28 = t14 % 0x10000;
        t27 = t14 + t24 % 0x3000;
        mag = s->mag[n % 2];
        for (k = 0; k <= 10; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            f = w->k91c * fn_800A99F4((s32)(1.8f * (f32)q));
            v1 = (s32)(1792.0f * fn_800A99F4(t23 + q * 10));
            v2 = (s32)(1024.0f * fn_800A99F4(t23 + q * 0x14));
            fn_800A99F4(t24 + (q * 10 + 0x4000));
            v3 = (s32)(1024.0f * fn_800A99F4(t24 + (q * 0x14 + 0x4000)));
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
                ang = t14;
            }
            ang = ang + (v1 + v2);
            fn_800A99F4(ang + 0x4000);
            f = f * fn_800A99F4(ang);
            g = f * fn_800A99F4(v2 + (t24 + v1));
            s->pts_i[i][k].x = g;
            s->pts_i[i][k].y = (1.2f * mag[FX_MOD(i, ctl->nb)] * (f32)q) / 16384.0f;
            s->pts_i[i][k].z = f * fn_800A99F4(v3 + (t24 + v1 + 0x4000));
            s->size_i[i][k] = 4.0f;
            q -= w->rate_i;
        }
        if (p0 < 0x3000) {
            s->alpha_i[i] = w->col_i[3];
        } else {
            s->alpha_i[i] = (w->col_i[3] * (0x4000 - p0)) / 4096;
        }
        c3 += 0x5863;
        c2 += 0x2356;
        c1 += 0x5423;
    }
}

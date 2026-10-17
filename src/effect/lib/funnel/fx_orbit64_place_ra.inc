/*
 * fx_orbit64_place of the Ra effects (z164, z182): the streams are centred on the scratch's second origin, the shell
 * scale (RA_OP_K, z164's 160 by default), the point lag (0x300) and the alpha (0x60) are constants.
 */
#ifndef RA_OP_K
#define RA_OP_K 160.0f
#endif

static void fx_orbit64_place_ra(void* unused, FxOrbit64Work_ra* w, FxOrbit64Scratch_ra* s)
{
    s32 i;
    s32 k;
    s32 t24;
    s32 t28;
    s32 t22;
    f32 k2cc = RA_OP_K;
    Vec pt;
    s32 b2;
    s32 n;
    Vec cam;
    s32 ang;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 b1;
    s32 t27;
    s32 q;
    s32 v4;
    s32 t23;
    f32 f;
    f32 g;
    s32 a;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 64; i++) {
        n = w->laps[i];
        q = w->prog[i];
        t24 = i * 0x5863 + n * 0x7863;
        t23 = i * 0x2356 + n * 0x7956;
        t22 = i * 0x5423 + n * 0x7623;
        t28 = t24 % 0x10000;
        t27 = t24 + t23 % 0x3000;
        for (k = 0; k <= 6; k++) {
            if (q <= 0) {
                q = 0;
            } else if (q > 0x4000) {
                q = 0x4000;
            }
            f = (k2cc * (f32)q) / 16384.0f;
            b1 = t22 + q * 6;
            v1 = (s32)(1792.0f * fn_800A99F4(b1));
            b2 = t22 + (q << 5);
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
            s->size[i][k] = 4.0f;
            PSVECAdd(&s->center2, &pt, &s->pts[i][k]);
            q -= 0x300;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = 0x60;
        } else {
            s->alpha[i] = (0x60 * (0x4000 - w->prog[i])) / 4096;
        }
    }
}

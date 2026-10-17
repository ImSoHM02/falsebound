/*
 * The 16 orbiting streams of z299 and z257 (fn_50_2260, the fx_orbit64b_place_r5 skeleton again): the points of a stream
 * run from the end of its progress back (q = 0x4000 - prog, growing by the rate), the second sine pair is driven by the
 * frame and a counter that runs on over all streams, the glow size is the progress times a work factor and the
 * alpha ramps down with the progress (0 at both ends of a stream).
 */
typedef struct FxOrbit16Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0x3C - 0x20];
    /* 0x03C */ s32 frame;
    /* 0x040 */ u8 pad40[0x68 - 0x40];
    /* 0x068 */ s32 prog[16];
    /* 0x0A8 */ s32 laps[16];
    /* 0x0E8 */ u8 pad0E8[4];
    /* 0x0EC */ s32 rate;
    /* 0x0F0 */ f32 ksc;
    /* 0x0F4 */ f32 ksz;
    /* 0x0F8 */ u8 pad0F8[7];
    /* 0x0FF */ u8 amax;
} FxOrbit16Work;

typedef struct FxOrbit16Scratch {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec pts[16][11];
    /* 0x850 */ f32 size[16][11];
    /* 0xB10 */ u8 alpha[16][11];
} FxOrbit16Scratch;

static void fx_orbit16_place(void* unused, FxOrbit16Work* w, FxOrbit16Scratch* s)
{
    f32 sc = w->ksc;
    s32 fr = w->frame << 9;
    s32 c4 = 0x5423;
    s32 c1 = 0;
    s32 c2 = 0;
    s32 c3 = 0;
    s32 i;
    s32 k;
    s32 n;
    s32 q;
    s32 p;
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
    f32 f;
    f32 g;
    Vec pt;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 16; i++) {
        n = w->laps[i];
        q = 0x4000 - w->prog[i];
        t23 = c2 + n * 0x7956;
        t24 = c3 + n * 0x7863;
        t22 = c1 + n * 0x7623;
        t27 = t24 + t23 % 0x3000;
        t28 = t24 % 0x10000;
        for (k = 0; k <= 10; k++) {
            p = q;
            if (q <= 0) {
                p = 0;
            } else if (q > 0x4000) {
                p = 0x4000;
            }
            b1 = t22 + p * 5;
            b2 = c4 + fr;
            f = (sc * (f32)p) / 16384.0f;
            v1 = (s32)(1280.0f * fn_800A99F4(b1));
            v2 = (s32)(512.0f * fn_800A99F4(b2));
            v3 = (s32)(1280.0f * fn_800A99F4(b1 + 0x4000));
            v4 = (s32)(512.0f * fn_800A99F4(b2 + 0x4000));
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
            s->size[i][k] = (w->ksz * (f32)p) / 16384.0f;
            PSVECAdd(&w->center, &pt, &s->pts[i][k]);
            if (p < 0x3000) {
                s->alpha[i][k] = w->amax;
            } else {
                s->alpha[i][k] = (w->amax * (0x4000 - p)) / 4096;
            }
            if (k == 0 || k == 10) {
                s->alpha[i][k] = 0;
            }
            q += w->rate;
            c4 += 0x1350;
        }
        c3 += 0x5863;
        c2 += 0x2356;
        c1 += 0x5423;
    }
}

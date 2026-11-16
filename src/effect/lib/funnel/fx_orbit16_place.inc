/*
 * The 16 orbiting streams of z299 and z257 (fn_50_2260, the fx_orbit64b_place_r5 skeleton again): the points of a stream
 * run from the end of its progress back (progress = 0x4000 - prog, growing by the rate), the second sine pair is driven by the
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
    f32 scale = w->ksc;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wobble_seed;
    s32 wobble_b_seed = 0x5423;
    s32 turn_wob_a;
    s32 turn_wob_b;
    s32 tilt_wob_a;
    s32 frame_ang = w->frame << 9;
    s32 wobble_a;
    s32 wobble_b;
    s32 tilt_wob_b;
    s32 progress;
    s32 progress_c;
    s32 lap;
    s32 turn;
    s32 angle;
    Vec pt;
    Vec cam;
    f32 radius;
    f32 height;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 16; i++) {
        lap = w->laps[i];
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        progress = 0x4000 - w->prog[i];
        wobble_seed = i * 0x5423 + lap * 0x7623;
        for (k = 0; k <= 10; k++) {
            progress_c = progress;
            if (progress <= 0) {
                progress_c = 0;
            } else if (progress > 0x4000) {
                progress_c = 0x4000;
            }
            radius = (scale * (f32)progress_c) / 16384.0f;
            wobble_a = wobble_seed + progress_c * 5;
            turn_wob_a = (s32)(1280.0f * math_sin(wobble_a));
            wobble_b = wobble_b_seed + frame_ang;
            turn_wob_b = (s32)(512.0f * math_sin(wobble_b));
            tilt_wob_a = (s32)(1280.0f * math_sin(wobble_a + 0x4000));
            tilt_wob_b = (s32)(512.0f * math_sin(wobble_b + 0x4000));
            if (i % 2 != 0) {
                turn_wob_a = -turn_wob_a;
                turn_wob_b = -turn_wob_b;
                tilt_wob_a = -tilt_wob_a;
                tilt_wob_b = -tilt_wob_b;
            }
            if ((turn_seed % 0x10000) <= 0x1000) {
                turn = (turn_seed + tilt_seed % 0x3000);
            } else if ((turn_seed % 0x10000) > 0x7000 && (turn_seed % 0x10000) < 0x9000) {
                turn = (turn_seed + tilt_seed % 0x3000);
            } else {
                turn = turn_seed;
            }
            angle = turn + turn_wob_a + turn_wob_b;
            height = radius * math_sin(angle + 0x4000);
            radius = radius * math_sin(angle);
            angle = tilt_seed + tilt_wob_a + tilt_wob_b;
            pt.x = radius * math_sin(angle);
            pt.y = height;
            pt.z = radius * math_sin(angle + 0x4000);
            s->size[i][k] = (w->ksz * (f32)progress_c) / 16384.0f;
            PSVECAdd(&w->center, &pt, &s->pts[i][k]);
            if (progress_c < 0x3000) {
                s->alpha[i][k] = w->amax;
            } else {
                s->alpha[i][k] = (w->amax * (0x4000 - progress_c)) / 4096;
            }
            if (k == 0 || k == 10) {
                s->alpha[i][k] = 0;
            }
            progress += w->rate;
            wobble_b_seed += 0x1350;
        }
    }
}

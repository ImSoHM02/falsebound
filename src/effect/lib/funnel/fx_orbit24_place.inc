/*
 * The 24 orbiting streams of fx_orbit64b_place_r5 at the layout of z299 and z257: 11 points per stream, each shifted by
 * the work area's centre (PSVECAdd), the glow size always 4 (stored before the point), the radius scale a work field.
 */
typedef struct FxOrbit24Work {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ Vec center;
    /* 0x020 */ u8 pad20[0x13C - 0x20];
    /* 0x13C */ s32 prog[24];
    /* 0x19C */ s32 laps[24];
    /* 0x1FC */ u8 pad1FC[4];
    /* 0x200 */ s32 rate;
    /* 0x204 */ f32 ksc;
    /* 0x208 */ u8 pad208[7];
    /* 0x20F */ u8 amax;
} FxOrbit24Work;

typedef struct FxOrbit24Scratch {
    /* 0x0000 */ u8 pad0[0x13E4];
    /* 0x13E4 */ Vec pts[24][11];
    /* 0x2044 */ f32 size[24][11];
    /* 0x2464 */ u8 alpha[24];
} FxOrbit24Scratch;

static void fx_orbit24_place(void* unused, FxOrbit24Work* w, FxOrbit24Scratch* s)
{
    f32 scale = w->ksc;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wobble_seed;
    s32 turn_wob_a;
    s32 turn_wob_b;
    s32 tilt_wob_a;
    s32 wobble_a;
    s32 wobble_b;
    s32 tilt_wob_b;
    s32 progress;
    s32 lap;
    s32 turn;
    s32 angle;
    Vec pt;
    Vec cam;
    f32 radius;
    f32 height;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 24; i++) {
        lap = w->laps[i];
        progress = w->prog[i];
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        wobble_seed = i * 0x5423 + lap * 0x7623;
        for (k = 0; k <= 10; k++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            radius = (scale * (f32)progress) / 16384.0f;
            wobble_a = wobble_seed + progress * 6;
            turn_wob_a = (s32)(1792.0f * math_sin(wobble_a));
            wobble_b = wobble_seed + (progress << 5);
            turn_wob_b = (s32)(336.0f * math_sin(wobble_b));
            tilt_wob_a = (s32)(1536.0f * math_sin(wobble_a + 0x4000));
            tilt_wob_b = (s32)(336.0f * math_sin(wobble_b + 0x4000));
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
            s->size[i][k] = 4.0f;
            PSVECAdd(&w->center, &pt, &s->pts[i][k]);
            progress -= w->rate;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - w->prog[i])) / 4096;
        }
    }
}

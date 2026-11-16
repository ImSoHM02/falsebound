/* Same code as fx_orbit64e_place_slf, with other field offsets and constants. */
/*
 * The 64 orbiting streams of the Slifer effects (z163, z181; fx_orbit24_place with 5 points per stream): the points
 * stay relative to the origin (no centre added).
 */
typedef struct FxOrbit64ePlaceZ110Work {
    /* 0x000 */ u8 pad0[0x1A4];
    /* 0x1A4 */ s32 prog[32];
    /* 0x224 */ s32 laps[32];
    /* 0x2A4 */ u8 pad2A4[0x4];
    /* 0x2A8 */ s32 rate;
    /* 0x2AC */ f32 radius_max;
    /* 0x2B0 */ u8 pad2B0[0x4];
    /* 0x2B4 */ u8 col[4];
} FxOrbit64ePlaceZ110Work;

typedef struct FxOrbit64ePlaceZ110Scratch {
    /* 0x000 */ u8 pad0[0x84];
    /* 0x084 */ Vec pts[32][7];
    /* 0xB04 */ f32 size[32][7];
    /* 0xE84 */ u8 alpha[32];
} FxOrbit64ePlaceZ110Scratch;

static void fx_orbit64e_place_z110(void* unused, FxOrbit64ePlaceZ110Work* w, FxOrbit64ePlaceZ110Scratch* s)
{
    s32 n;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wobble_seed;
    s32 wobble_a;
    s32 wobble_b;
    s32 turn_wob_a;
    s32 turn_wob_b;
    s32 tilt_wob_a;
    s32 tilt_wob_b;
    s32 turn;
    s32 angle;
    s32 progress;
    f32 radius;
    f32 height;
    Vec pt;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        n = w->laps[i];
        progress = w->prog[i];
        turn_seed = i * 0x5863 + n * 0x7863;
        tilt_seed = i * 0x2356 + n * 0x7956;
        wobble_seed = i * 0x5423 + n * 0x7623;
        for (k = 0; k <= 6; k++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            radius = (w->radius_max * (f32)progress) / 16384.0f;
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
            if (turn_seed % 0x10000 <= 0x1000) {
                turn = turn_seed + tilt_seed % 0x3000;
            } else if (turn_seed % 0x10000 > 0x7000 && turn_seed % 0x10000 < 0x9000) {
                turn = turn_seed + tilt_seed % 0x3000;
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
            s->pts[i][k] = pt;
            progress -= w->rate;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = w->col[3];
        } else {
            s->alpha[i] = (w->col[3] * (0x4000 - w->prog[i])) / 4096;
        }
    }
}

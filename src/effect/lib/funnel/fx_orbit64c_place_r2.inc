/* Same code as fx_orbit64c_place, with other field offsets and constants. */
/*
 * The 64 orbiting streams of fx_orbit64_place at the offsets of the b008 family: the shell scale is shell_radius, the
 * centre and the direction vector sit at the start of the scratch (the points are first set to the direction
 * scaled by the progress, then overwritten by centre plus offset), the stream alpha fades over 4096.
 */
typedef struct FxOrbit64cPlaceR2Work {
    /* 0x000 */ u8 pad0[0x3C];
    /* 0x03C */ s32 prog[100];
    /* 0x1CC */ s32 laps[100];
    /* 0x35C */ u8 pad35C[0x4];
    /* 0x360 */ s32 rate;
    /* 0x364 */ f32 shell_radius;
    /* 0x368 */ u8 pad368[0x7];
    /* 0x36F */ u8 amax;
} FxOrbit64cPlaceR2Work;

typedef struct FxOrbit64cPlaceR2Scratch {
    /* 0x000 */ u8 pad0[0xC];
    /* 0x00C */ Vec center;
    /* 0x018 */ Vec dir;
    /* 0x024 */ u8 pad24[0x10];
    /* 0x034 */ Vec pts[100][7];
    /* 0x2104 */ f32 size[100][7];
    /* 0x2BF4 */ u8 alpha[100];
} FxOrbit64cPlaceR2Scratch;

static void fx_orbit64c_place_r2(void* unused, FxOrbit64cPlaceR2Work* w, FxOrbit64cPlaceR2Scratch* s)
{
    s32 i;
    s32 lap;
    s32 turn_phase;
    s32 turn_alt;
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
    for (i = 0; i < 100; i++) {
        lap = w->laps[i];
        progress = w->prog[i];
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        wobble_seed = i * 0x5423 + lap * 0x7623;
        turn_phase = turn_seed % 0x10000;
        turn_alt = turn_seed + tilt_seed % 0x3000;
        for (k = 0; k <= 6; k++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            radius = (w->shell_radius * (f32)progress) / 16384.0f;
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
            if (turn_phase <= 0x1000) {
                turn = turn_alt;
            } else if (turn_phase > 0x7000 && turn_phase < 0x9000) {
                turn = turn_alt;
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
            s->pts[i][k].x = (s->dir.x * (f32)progress) / 16384.0f;
            s->pts[i][k].y = (s->dir.y * (f32)progress) / 16384.0f;
            s->pts[i][k].z = (s->dir.z * (f32)progress) / 16384.0f;
            s->size[i][k] = 4.0f;
            PSVECAdd(&s->center, &pt, &s->pts[i][k]);
            progress -= w->rate;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - w->prog[i])) / 4096;
        }
    }
}

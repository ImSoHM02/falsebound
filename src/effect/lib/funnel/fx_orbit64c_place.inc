/*
 * The 64 orbiting streams of fx_orbit64_place at the offsets of the b008 family: the shell scale is shell_radius, the
 * centre and the direction vector sit at the start of the scratch (the points are first set to the direction
 * scaled by the progress, then overwritten by centre plus offset), the stream alpha fades over 4096.
 */
typedef struct FxOrbit64cWork {
    /* 0x000 */ u8 pad0[0x38];
    /* 0x038 */ s32 prog[64];
    /* 0x138 */ s32 laps[64];
    /* 0x238 */ u8 pad238[4];
    /* 0x23C */ s32 rate;
    /* 0x240 */ f32 shell_radius;
    /* 0x244 */ u8 pad244[0x24B - 0x244];
    /* 0x24B */ u8 amax;
} FxOrbit64cWork;

typedef struct FxOrbit64cScratch {
    /* 0x0000 */ u8 pad0[0xC];
    /* 0x000C */ Vec center;
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ u8 pad24[0x34 - 0x24];
    /* 0x0034 */ Vec pts[64][7];
    /* 0x1534 */ f32 size[64][7];
    /* 0x1C34 */ u8 alpha[64];
} FxOrbit64cScratch;

static void fx_orbit64c_place(void* unused, FxOrbit64cWork* w, FxOrbit64cScratch* s)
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
    for (i = 0; i < 64; i++) {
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

/*
 * Places the 64 orbiting streams of the b008 family's closing shell (7 points each): like fx_orbit64_place, but
 * the shell radius shrinks with the progress (shell_radius * (0x4000 - progress) / 16384), the two stripe frequencies are
 * 7 and 29 per step with amplitudes 1024 and 336, the points are first set to the scratch direction scaled by
 * the same factor and then to the work-area centre plus the offset, and the alpha fades over 4096.
 */
typedef struct FxOrbit64dWork {
    /* 0x000 */ u8 pad0[0x24C];
    /* 0x24C */ Vec center;
    /* 0x258 */ s32 prog[64];
    /* 0x358 */ s32 laps[64];
    /* 0x458 */ u8 pad458[4];
    /* 0x45C */ s32 rate;
    /* 0x460 */ f32 shell_radius;
    /* 0x464 */ u8 pad464[0x46B - 0x464];
    /* 0x46B */ u8 amax;
} FxOrbit64dWork;

typedef struct FxOrbit64dScratch {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ Vec dir;
    /* 0x0024 */ u8 pad24[0x1C74 - 0x24];
    /* 0x1C74 */ Vec pts[64][7];
    /* 0x3174 */ f32 size[64][7];
    /* 0x3874 */ u8 alpha[64];
} FxOrbit64dScratch;

static void fx_orbit64d_place(void* unused, FxOrbit64dWork* w, FxOrbit64dScratch* s)
{
    s32 i;
    s32 lap;
    s32 turn_phase;
    s32 turn_alt;
    s32 k;
    s32 turn_seed;
    s32 turn;
    s32 tilt_seed;
    s32 wobble_seed;
    s32 wobble_a;
    s32 wobble_b;
    s32 turn_wob_a;
    s32 turn_wob_b;
    s32 tilt_wob_a;
    s32 tilt_wob_b;
    s32 progress;
    s32 remaining;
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
            remaining = 0x4000 - progress;
            radius = (w->shell_radius * (f32)remaining) / 16384.0f;
            wobble_a = wobble_seed + progress * 7;
            turn_wob_a = (s32)(1024.0f * math_sin(wobble_a));
            wobble_b = wobble_seed + progress * 0x1D;
            turn_wob_b = (s32)(336.0f * math_sin(wobble_b));
            tilt_wob_a = (s32)(1024.0f * math_sin(wobble_a + 0x4000));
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
            height = radius * math_sin(turn + turn_wob_a + turn_wob_b + 0x4000);
            radius = radius * math_sin(turn + tilt_wob_a + tilt_wob_b);
            pt.x = radius * math_sin(tilt_seed + turn_wob_a + turn_wob_b);
            pt.y = height;
            pt.z = radius * math_sin(tilt_seed + tilt_wob_a + tilt_wob_b + 0x4000);
            s->pts[i][k].x = (s->dir.x * (f32)remaining) / 16384.0f;
            s->pts[i][k].y = (s->dir.y * (f32)remaining) / 16384.0f;
            s->pts[i][k].z = (s->dir.z * (f32)remaining) / 16384.0f;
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

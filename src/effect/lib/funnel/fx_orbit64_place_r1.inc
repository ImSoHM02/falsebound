/* Same code as fx_orbit64_place, with other field offsets and constants. */
/*
 * Places the 64 orbiting streams of a funnel (7 points each): stream i has the lap count laps[i] and the
 * progress prog[i] (the points lag the progress by `rate` each); the point is on a shell whose radius and
 * height come from sines of angles built from the lap count and the progress (two stripe frequencies,
 * negated on odd streams), scaled by shell_radius * progress / 16384, and is moved to the effect centre. The glow size
 * is 4 for every point; the stream alpha is full until the progress reaches 0x3000, then fades.
 */
typedef struct FxOrbit64PlaceR1Work {
    /* 0x000 */ u8 pad0[0xEC];
    /* 0x0EC */ s32 prog[64];
    /* 0x1EC */ s32 laps[64];
    /* 0x2EC */ u8 pad2EC[0x4];
    /* 0x2F0 */ s32 rate;
    /* 0x2F4 */ f32 shell_radius;
    /* 0x2F8 */ u8 pad2F8[0x7];
    /* 0x2FF */ u8 amax;
} FxOrbit64PlaceR1Work;

static void fx_orbit64_place_r1(void* unused, FxOrbit64PlaceR1Work* w, FxOrbit64Scratch* s)
{
    f32 k2cc = w->shell_radius;
    s32 turn_phase;
    s32 turn_alt;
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
            radius = (k2cc * (f32)progress) / 16384.0f;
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

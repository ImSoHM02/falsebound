/*
 * Places the 32 strands of the b008 family's closing effect (9 points each): like fx_orbit64d_place, but the
 * point is a radius wobble around the strand axis (wobble_radius * sin(1.8 * progress) around two stripe frequencies 8
 * and 23 with amplitudes 2816 and 768), its height is k68C * 1.2 * progress / 16384, and the glow size is 4.
 * The strand alpha is full until the progress reaches 0x3000, then fades over 4096.
 */
typedef struct FxStrands32Work {
    /* 0x000 */ u8 pad0[0x68C];
    /* 0x68C */ f32 k68C;
    /* 0x690 */ s32 prog[32];
    /* 0x710 */ s32 laps[32];
    /* 0x790 */ u8 pad790[4];
    /* 0x794 */ s32 rate;
    /* 0x798 */ f32 wobble_radius;
    /* 0x79C */ u8 pad79c[0x7A3 - 0x79C];
    /* 0x7A3 */ u8 amax;
} FxStrands32Work;

typedef struct FxStrands32Scratch {
    /* 0x0000 */ u8 pad0[0x4C3C];
    /* 0x4C3C */ Vec pts[32][9];
    /* 0x59BC */ f32 size[32][9];
    /* 0x5E3C */ u8 alpha[32];
} FxStrands32Scratch;

static void fx_strands32_place(void* unused, FxStrands32Work* w, FxStrands32Scratch* s)
{
    s32 lap;
    s32 turn_phase;
    s32 turn_alt;
    s32 angle;
    s32 i;
    s32 k;
    s32 turn_seed;
    s32 tilt_seed;
    s32 wobble_seed;
    s32 wobble_a;
    s32 wobble_b;
    s32 turn_wob_a;
    s32 turn_wob_b;
    s32 tilt_wob;
    s32 turn;
    s32 progress;
    f32 radius;
    f32 ring;
    f32 z;
    Vec cam;

    cam_get_eye_angles(&cam);
    for (i = 0; i < 32; i++) {
        lap = w->laps[i];
        progress = w->prog[i];
        turn_seed = i * 0x5863 + lap * 0x863;
        tilt_seed = i * 0x2356 + lap * 0x956;
        wobble_seed = i * 0x5423 + lap * 0x623;
        turn_phase = turn_seed % 0x10000;
        turn_alt = turn_seed + tilt_seed % 0x3000;
        for (k = 0; k <= 8; k++) {
            if (progress <= 0) {
                progress = 0;
            } else if (progress > 0x4000) {
                progress = 0x4000;
            }
            radius = w->wobble_radius * math_sin((s32)(1.8f * (f32)progress));
            wobble_a = progress * 8;
            turn_wob_a = (s32)(2816.0f * math_sin(wobble_seed + wobble_a));
            wobble_b = progress * 0x17;
            turn_wob_b = (s32)(768.0f * math_sin(wobble_seed + wobble_b));
            math_sin(tilt_seed + wobble_a + 0x4000);
            tilt_wob = (s32)(768.0f * math_sin(tilt_seed + wobble_b + 0x4000));
            if (i % 2 != 0) {
                turn_wob_a = -turn_wob_a;
                turn_wob_b = -turn_wob_b;
                tilt_wob = -tilt_wob;
            }
            if (turn_phase <= 0x1000) {
                turn = turn_alt;
            } else if (turn_phase > 0x7000 && turn_phase < 0x9000) {
                turn = turn_alt;
            } else {
                turn = turn_seed;
            }
            angle = turn + turn_wob_a + turn_wob_b;
            math_sin(angle + 0x4000);
            ring = radius * math_sin(angle);
            angle = tilt_seed + turn_wob_a;
            radius = ring * math_sin(turn_wob_b + angle);
            z = ring * math_sin(tilt_wob + angle + 0x4000);
            s->pts[i][k].x = radius;
            s->pts[i][k].y = (1.2f * w->k68C * (f32)progress) / 16384.0f;
            s->pts[i][k].z = z;
            s->size[i][k] = 4.0f;
            progress -= w->rate;
        }
        if (w->prog[i] < 0x3000) {
            s->alpha[i] = w->amax;
        } else {
            s->alpha[i] = (w->amax * (0x4000 - w->prog[i])) / 4096;
        }
    }
}

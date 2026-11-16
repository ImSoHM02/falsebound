/*
 * The 40 orbiting streams of fx_orbit64b_place_r3 at the layout of the z270 family: no centre offset and no extra
 * vector (the seven points of a stream are the offsets themselves), 40 streams (the work area's tables sit at
 * +0x9FC and +0xA9C), the glow size is always 4.
 */
typedef struct FxOrbit64bPlaceR5Work {
    /* 0x000 */ u8 pad0[0x9E0];
    /* 0x9E0 */ s32 scale_num;
    /* 0x9E4 */ s32 scale_den;
    /* 0x9E8 */ u8 pad9E8[0x14];
    /* 0x9FC */ s32 prog[40];
    /* 0xA9C */ s32 laps[40];
    /* 0xB3C */ u8 padB3C[4];
    /* 0xB40 */ s32 rate;
    /* 0xB44 */ f32 shell_radius;
    /* 0xB48 */ u8 padB48[7];
    /* 0xB4F */ u8 amax;
} FxOrbit64bPlaceR5Work;

typedef struct FxOrbit64bPlaceR5Scratch {
    /* 0x000 */ u8 pad0[0x42C];
    /* 0x42C */ Vec pts[40][7];
    /* 0x114C */ f32 size[40][7];
    /* 0x15AC */ u8 alpha[40];
} FxOrbit64bPlaceR5Scratch;

static void fx_orbit64b_place_r5(void* unused, FxOrbit64bPlaceR5Work* w, FxOrbit64bPlaceR5Scratch* s)
{
    f32 scale = (w->shell_radius * (f32)w->scale_num) / (f32)w->scale_den;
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
    for (i = 0; i < 40; i++) {
        lap = w->laps[i];
        progress = w->prog[i];
        turn_seed = i * 0x5863 + lap * 0x7863;
        tilt_seed = i * 0x2356 + lap * 0x7956;
        wobble_seed = i * 0x5423 + lap * 0x7623;
        for (k = 0; k <= 6; k++) {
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
            s->pts[i][k] = pt;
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

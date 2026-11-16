/*
 * The 64 orbiting streams of fx_orbit64_place at the offsets of the b032 family: the shell scale is
 * shell_radius * scale_num / scale_den, every point is also moved by the vector drift_x / drift_y / drift_z scaled by kfc / 16384, the
 * effect centre is at +0x18 and the stream alpha fades over 4096 like the other.
 */
typedef struct FxOrbit64bWork {
    /* 0x0000 */ u8 pad0[0x18];
    /* 0x0018 */ Vec center;
    /* 0x0024 */ u8 pad24[0x30 - 0x24];
    /* 0x0030 */ f32 drift_x;
    /* 0x0034 */ f32 drift_y;
    /* 0x0038 */ f32 drift_z;
    /* 0x003C */ u8 pad3c[0xFC - 0x3C];
    /* 0x00FC */ s32 drift_prog;
    /* 0x0100 */ u8 pad100[0x2218 - 0x100];
    /* 0x2218 */ s32 scale_num;
    /* 0x221C */ u8 pad221c[8];
    /* 0x2224 */ s32 scale_den;
    /* 0x2228 */ u8 pad2228[0x224C - 0x2228];
    /* 0x224C */ s32 prog[64];
    /* 0x234C */ s32 laps[64];
    /* 0x244C */ u8 pad244c[4];
    /* 0x2450 */ s32 rate;
    /* 0x2454 */ f32 shell_radius;
    /* 0x2458 */ u8 pad2458[0x245F - 0x2458];
    /* 0x245F */ u8 amax;
} FxOrbit64bWork;

typedef struct FxOrbit64bScratch {
    /* 0x0000 */ u8 pad0[0x1560];
    /* 0x1560 */ Vec pts[64][7];
    /* 0x2A60 */ f32 size[64][7];
    /* 0x3160 */ u8 alpha[64];
} FxOrbit64bScratch;

static void fx_orbit64b_place(void* unused, FxOrbit64bWork* w, FxOrbit64bScratch* s)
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
    Vec off;
    Vec cam;
    f32 radius;
    f32 height;

    cam_get_eye_angles(&cam);
    off.x = (w->drift_x * (f32)w->drift_prog) / 16384.0f;
    off.y = (w->drift_y * (f32)w->drift_prog) / 16384.0f;
    off.z = (w->drift_z * (f32)w->drift_prog) / 16384.0f;
    for (i = 0; i < 64; i++) {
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
            PSVECAdd(&pt, &off, &pt);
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
